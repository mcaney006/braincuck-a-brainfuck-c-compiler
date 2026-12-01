#include <stdio.h>
/* precedence, lvalues, comments in awkward places, nested calls, C99 loop declarations */
int g1 = 10;
int tbl[8];
int add(int a, int b) { return a + b; }
int mul3(int a, int b, int c) { return a * b * c; }
int twice(int x) { return x + x; }
void setp(int *p, int v) { *p = v; }
int *pick(int *base, int i) { return &base[i]; }
int ack(int m, int n) { if (m == 0) return n + 1; if (n == 0) return ack(m - 1, 1); return ack(m - 1, ack(m, n - 1)); }
int main() {
    int a = 5, b = 3, c = 2, d = 7;
    int x[6];
    int *p;
    int r = 0;
    printf("%d %d %d %d\n", a + b * c - d / c % 3, (a + b) * (c - d) / c, a - b - c - d, a / b * c + d % a * c);
    printf("%d %d %d %d\n", a << c + 1, a + b >> 1, a & b + c, a | b ^ c & d);
    printf("%d %d %d %d\n", a < b == c > d, a != b & c <= d, a > b && c < d || a == 0, !a + !0 * 3);
    printf("%d %d %d %d\n", - -a, -~b, !!c, ~-d);
    printf("%d %d %d\n", add(mul3(a, b, c), twice(add(1, d))), twice(twice(twice(a))), add(a, b) * add(c, d) - mul3(1, 2, 3));
    r = a = b = c + d; printf("%d %d %d\n", r, a, b);
    for (int i = 0; i < 6; i++) x[i] = i * i - 3;
    x[2] += 10; x[3] -= 1; x[4] *= 2; x[5] /= 2; x[1]++; --x[0];
    for (int i = 0; i < 6; ++i) printf("%d ", x[i]);
    printf("\n");
    p = &x[2]; *p += 1; (*p)++; *p = *p * 2; p[1] = p[0] + p[-1];
    setp(&r, 77); setp(pick(x, 5), 55); *pick(x, 4) = 44;
    printf("%d %d %d %d %d %d\n", r, x[2], x[3], x[4], x[5], *&d);
    if (a > 100) r = 1; // one line comment before else
    else if (a > 50) r = 2; /* block
       comment */ else { r = 3; }
    printf("r=%d\n", r);
    int i = 0, n = 0;
    while (i < 8 && tbl[i] == 0) { tbl[i] = g1 + i; i++; }
    for (i = 7; i >= 0; i--) { if (i % 2) continue; n += tbl[i]; }
    printf("n=%d g1=%d ack=%d\n", n, g1, ack(2, 3));
    {
        int depth = 0;
        for (i = 0; i < 3; i++) for (int j = 0; j < 3; j++) for (int k = 0; k < 3; k++) { if (k == 2) break; if ((i + j + k) % 2 == 0) depth++; else depth += 10; }
        printf("depth=%d\n", depth);
    }
    return r;
}
