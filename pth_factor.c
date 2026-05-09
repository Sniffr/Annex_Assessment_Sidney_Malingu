#include <stdio.h>
#include <stdlib.h>

// pth smallest divisor of n.
// only loop to sqrt(n) — divisors come in pairs (i, n/i).
// took me a sec to remember the perfect-square case (sqrt pairs with itself, don't double-count it).

long pthFactor(long n, long p) {
    // 10000 is plenty: we only store the small half, so this covers n up to ~1e8
    long ds[10000];
    int c = 0;

    for (long i = 1; i*i <= n; i++) {
        if (n % i == 0) ds[c++] = i;
    }
    // ds now holds the small half in order

    int sq = 0;
    if (c > 0 && ds[c-1]*ds[c-1] == n) sq = 1;   // perfect-square edge case

    long total = 2L*c - sq;
    if (p > total) return 0;       // not enough divisors, bail out

    if (p <= c) return ds[p-1];    // small half, direct hit

    // p sits in the big half — find the mirrored small divisor and flip it
    long r = p - c;
    long k;
    if (sq) k = c - 1 - r;
    else    k = c - r;

    return n / ds[k];
}


int main(void) {
    long n, p;

    printf("enter n and p (both >= 1), separated by a space: ");

    // TODO: swap to fgets+strtol if we ever care about paste-with-junk input.
    // scanf is fine for the assessment.
    if (scanf("%ld %ld", &n, &p) != 2) {
        fprintf(stderr, "bad input — need two integers, like: 12 3\n");
        return 1;
    }
    if (n < 1 || p < 1) {
        fprintf(stderr, "n and p must both be >= 1 (got n=%ld, p=%ld)\n", n, p);
        return 1;
    }

    long ans = pthFactor(n, p);
    if (!ans) {
        // 0 == "p ran past the last divisor"
        printf("no %ldth divisor — %ld doesn't have that many\n", p, n);
    } else {
        printf("%ld\n", ans);
    }
    return 0;
}
