#include <stdio.h>
int classify(int n) {
    if (n < 0) return -1;
    else if (n == 0) return 0;
    else if (n < 10) { return 1; }
    else return 2;
}
int main() {
    int i; int e = 0; int total = 0;
    for (i = -1; i < 12; i += 4) printf("%d:%d ", i, classify(i));
    printf("\n");
    i = 0;
    while (i < 6) {
        if (i % 2) if (i == 3) e = e + 100; else e = e + 1;
        i++;
    }

    for (i = 0; i < 5; i++) { if (i == 1) continue; else if (i == 3) { total = total + 10; } else total += i; }
    printf("e=%d total=%d\n", e, total); /* 102, 16 */
    char *s = "tab\there \"q\" 'x' // not a comment";
    printf("%s %c%c\n", s, 'a', '\'');
    return 0;
}
