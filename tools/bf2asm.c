/*
 * bf2asm: translate a Brainfuck program into NASM x86-64 assembly for Linux.
 *
 * The emitted program uses no libc: it keeps the tape pointer in r12 and talks
 * to the kernel with raw read, write and exit system calls. Runs of + - < > are
 * folded into one instruction and [-] / [+] become a single store of zero.
 *
 * usage: bf2asm program.bf [tape_cells] > program.asm
 *        nasm -f elf64 program.asm -o program.o && ld -s -n program.o -o program
 *
 * Reading at end of input stores 0 in the current cell.
 */
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define DEFAULT_TAPE 65536UL
#define MAX_TAPE (1UL << 30)
#define MAX_STEP 0x7fffffffUL /* largest immediate for add/sub r12, imm32 */

static int is_command(int c)
{
    return c == '+' || c == '-' || c == '<' || c == '>' ||
           c == '[' || c == ']' || c == '.' || c == ',';
}

/* Reads the file and keeps only the eight commands. Caller owns *out. */
static int load_program(const char *path, char **out, size_t *out_len)
{
    FILE *f = fopen(path, "rb");
    if (f == NULL) {
        perror(path);
        return -1;
    }
    char *code = NULL;
    size_t len = 0, cap = 0;
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (!is_command(c))
            continue;
        if (len == cap) {
            if (cap > SIZE_MAX / 2) {
                fprintf(stderr, "%s: program too large\n", path);
                free(code);
                fclose(f);
                return -1;
            }
            size_t new_cap = cap ? cap * 2 : 4096;
            char *grown = realloc(code, new_cap);
            if (grown == NULL) {
                perror("realloc");
                free(code);
                fclose(f);
                return -1;
            }
            code = grown;
            cap = new_cap;
        }
        code[len++] = (char)c;
    }
    if (ferror(f)) {
        perror(path);
        free(code);
        fclose(f);
        return -1;
    }
    fclose(f);
    *out = code;
    *out_len = len;
    return 0;
}

static int parse_tape_size(const char *text, unsigned long *out)
{
    char *end = NULL;
    errno = 0;
    unsigned long v = strtoul(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || v == 0 || v > MAX_TAPE)
        return -1;
    *out = v;
    return 0;
}

int main(int argc, char **argv)
{
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "usage: %s program.bf [tape_cells]\n", argv[0]);
        return 2;
    }
    unsigned long tape = DEFAULT_TAPE;
    if (argc == 3 && parse_tape_size(argv[2], &tape) != 0) {
        fprintf(stderr, "tape size must be a number from 1 to %lu\n", MAX_TAPE);
        return 2;
    }

    char *code = NULL;
    size_t len = 0;
    if (load_program(argv[1], &code, &len) != 0)
        return 1;

    /* One slot per '[' at most, so len slots always suffice. */
    size_t *open_loops = calloc(len ? len : 1, sizeof *open_loops);
    if (open_loops == NULL) {
        perror("calloc");
        free(code);
        return 1;
    }
    size_t depth = 0, next_loop = 0, next_read = 0;
    int status = 0;

    printf("BITS 64\n"
           "GLOBAL _start\n"
           "SECTION .bss\n"
           "tape: resb %lu\n"
           "SECTION .text\n"
           "_start:\n"
           "  lea r12, [rel tape]\n",
           tape);

    size_t i = 0;
    while (i < len && status == 0) {
        char op = code[i];
        switch (op) {
        case '+':
        case '-': {
            size_t n = 0;
            while (i < len && code[i] == op) {
                n++;
                i++;
            }
            unsigned k = (unsigned)(n % 256); /* cells are bytes */
            if (k != 0)
                printf("  %s byte [r12], %u\n", op == '+' ? "add" : "sub", k);
            break;
        }
        case '>':
        case '<': {
            size_t n = 0;
            while (i < len && code[i] == op) {
                n++;
                i++;
            }
            while (n > 0) {
                size_t step = n > MAX_STEP ? MAX_STEP : n;
                printf("  %s r12, %zu\n", op == '>' ? "add" : "sub", step);
                n -= step;
            }
            break;
        }
        case '[':
            if (len - i >= 3 && (code[i + 1] == '-' || code[i + 1] == '+') &&
                code[i + 2] == ']') {
                printf("  mov byte [r12], 0\n");
                i += 3;
                break;
            }
            open_loops[depth++] = next_loop;
            printf("  cmp byte [r12], 0\n"
                   "  je .end_%zu\n"
                   ".start_%zu:\n",
                   next_loop, next_loop);
            next_loop++;
            i++;
            break;
        case ']':
            if (depth == 0) {
                fprintf(stderr, "%s: unmatched ]\n", argv[1]);
                status = 1;
                break;
            }
            depth--;
            printf("  cmp byte [r12], 0\n"
                   "  jne .start_%zu\n"
                   ".end_%zu:\n",
                   open_loops[depth], open_loops[depth]);
            i++;
            break;
        case '.': /* write(1, r12, 1) */
            printf("  mov eax, 1\n"
                   "  mov edi, 1\n"
                   "  mov rsi, r12\n"
                   "  mov edx, 1\n"
                   "  syscall\n");
            i++;
            break;
        case ',': /* read(0, r12, 1); anything but one byte read stores 0 */
            printf("  xor eax, eax\n"
                   "  xor edi, edi\n"
                   "  mov rsi, r12\n"
                   "  mov edx, 1\n"
                   "  syscall\n"
                   "  cmp rax, 1\n"
                   "  je .read_%zu\n"
                   "  mov byte [r12], 0\n"
                   ".read_%zu:\n",
                   next_read, next_read);
            next_read++;
            i++;
            break;
        default: /* load_program keeps only the eight commands */
            i++;
            break;
        }
    }
    if (status == 0 && depth != 0) {
        fprintf(stderr, "%s: unmatched [\n", argv[1]);
        status = 1;
    }
    if (status == 0) {
        /* exit(0) */
        printf("  mov eax, 60\n"
               "  xor edi, edi\n"
               "  syscall\n");
        if (fflush(stdout) != 0 || ferror(stdout)) {
            perror("stdout");
            status = 1;
        }
    }
    free(open_loops);
    free(code);
    return status;
}
