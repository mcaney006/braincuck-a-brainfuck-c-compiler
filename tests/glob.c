#include <stdio.h>
int counter;
int limit = 30, neg = -4;
int sieve[64];
char *msg = 0;
int memo[40];
int bump(int by) { counter += by; return counter; }
int fibm(int n) {
    int memo2 = 0;
    if (n < 2) return n;
    if (memo[n]) return memo[n];
    memo[n] = fibm(n - 1) + fibm(n - 2);
    return memo[n];
}
int shadow(int counter) { int limit = 5; return counter * limit; }
int main() {
    int i, j, n = 0;
    for (i = 2; i < limit; i++) sieve[i] = 1;
    for (i = 2; i * i < limit; i++)
        if (sieve[i])
            for (j = i * i; j < limit; j += i) sieve[j] = 0;
    for (i = 2; i < limit; i++) if (sieve[i]) { printf("%d ", i); n++; }
    printf("\nprimes=%d\n", n);
    bump(3); bump(4);
    printf("counter=%d neg=%d limit=%d shadow=%d fib=%d\n", counter, neg, limit, shadow(7), fibm(39));
    return counter - 7;
}
