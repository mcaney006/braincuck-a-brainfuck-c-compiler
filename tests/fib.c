#include <stdio.h>
/* recursion, arithmetic, printf */
int fib(int n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}
int main() {
    int i;
    for (i = 0; i < 15; i++) {
        printf("fib(%d) = %d\n", i, fib(i));
    }
    return 0;
}
