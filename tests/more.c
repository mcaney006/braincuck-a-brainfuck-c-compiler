#include <stdio.h>
#include <stdlib.h>
/* stress: every operator and statement form the compiler claims to handle */
int fact(int n) { if (n <= 1) return 1; return n * fact(n - 1); }
int max(int a, int b) { if (a > b) return a; else return b; }
int sum8(int a, int b, int c, int d, int e, int f, int g, int h) { return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8; }
void fill(int *p, int n, int v) { int i; for (i = 0; i < n; i++) p[i] = v + i; }
int collatz(int n) { int steps = 0; while (n != 1) { if (n % 2 == 0) n /= 2; else n = 3 * n + 1; steps++; } return steps; }
int main(void) {
    int a = 7, b = 3;
    int arr[20];
    int *p = arr;
    int i, j, t = 0;
    printf("%d %d %d %d %d\n", a + b, a - b, a * b, a / b, a % b);
    printf("%d %d %d %d %d %d\n", a < b, a > b, a <= 7, a >= 8, a == 7, a != 7);
    printf("%d %d %d %d %d\n", a & b, a | b, a ^ b, a << 2, a >> 1);
    printf("%d %d %d %d\n", !a, -a, ~a, - -a);
    printf("%d %d %d\n", a && b, 0 || b, (a > 1 && b > 5) || (a == 7 && !(b - 3)));
    a += 5; b -= 1; printf("%d %d ", a, b); a *= 2; b /= 2; a %= 7; printf("%d %d\n", a, b);
    fill(arr, 20, 100);
    for (i = 0; i < 20; i++) t += arr[i];
    printf("t=%d p0=%d p5=%d\n", t, *p, p[5]);
    *p = 5; p[1] = *p * 2; arr[2] = arr[0] + arr[1];
    printf("%d %d %d\n", arr[0], arr[1], arr[2]);
    printf("fact=%d max=%d sum8=%d collatz=%d\n", fact(10), max(3, max(9, 4)), sum8(1, 2, 3, 4, 5, 6, 7, 8), collatz(27));
    i = 0; j = 10;
    while (i < j) { i++; j--; if (i == 3) continue; if (j == 6) break; }
    printf("%d %d\n", i, j);
    for (i = 0, j = 0; i < 4; i++) { for (j = 0; j < 4; j++) { if (j > i) break; putchar('a' + j); } putchar('\n'); }
    if (a) { if (b) puts("both"); else puts("only a"); } else puts("neither");
    i = 3; t = i++ + i++; j = ++i; printf("%d %d %d %d\n", i, t, j, i--);
    { int z = 1; { int z2 = z + 1; z = z2 * 3; } printf("z=%d\n", z); }
    int *m = malloc(8 * 5); for (i = 0; i < 5; i++) m[i] = i * i; printf("%d\n", m[4] + m[3]); free(m);
    printf("%c%c%c %s\n", 'B', 'F', '!', "ok \\ \"quoted\"");
    return fact(5) - 120;
}
