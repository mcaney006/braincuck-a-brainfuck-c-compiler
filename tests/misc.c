#include <stdio.h>
int gcd(int a, int b) { while (b != 0) { int t = a % b; a = b; b = t; } return a; }
void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
int isprime(int n) {
    int i = 2;
    if (n < 2) return 0;
    while (i * i <= n) { if (n % i == 0) return 0; i = i + 1; }
    return 1;
}
int main() {
    int a[10]; int i; int j; int n = 10; int count = 0;
    // fill, bubble sort
    for (i = 0; i < n; i++) a[i] = (i * 7 + 3) % 11;
    for (i = 0; i < n; i++)
        for (j = 0; j + 1 < n - i; j++)
            if (a[j] > a[j + 1]) swap(&a[j], &a[j + 1]);
    for (i = 0; i < n; ++i) printf("%d ", a[i]);
    printf("\n");
    printf("gcd=%d\n", gcd(1071, 462));
    for (i = 0; i < 50; i += 1) { if (!isprime(i)) continue; count++; if (count > 12) break; printf("%d,", i); }
    printf("\n%d %d %d\n", -3 + 2 * 5 - 8 / 2, (1 < 2) && (3 >= 4) || !0, 7 & 3 | 8 ^ 1 << 2);
    i = 5; j = i-- - --i; printf("%d %d %c%c\n", i, j, 'o', 'k');
    int x = 0; if (x) printf("no\n"); else if (x == 0 && n == 10) printf("yes\n"); else printf("no\n");
    while (1) { x += 3; if (x >= 10) break; }
    printf("x=%d %s\n", x, "done");
    return x - 12;
}
