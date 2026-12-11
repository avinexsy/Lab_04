/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int detect_block_bits(void)
{
    int cand;

    cache_flush();
    cache_load(0);

    for (cand = 3; cand <= 7; cand++) {
        if (!cache_load(UINT32_C(1) << cand)) {
            return cand;
        }
    }

    return 7;
}

static int detect_associativity(int b)
{
    static const int candidates[] = {1, 2, 3, 4, 5, 6, 8, 12, 16};
    uint32_t tag_stride = UINT32_C(1) << (10 + b);
    size_t num_cands = sizeof(candidates) / sizeof(candidates[0]);
    size_t idx;
    int e, m, misses;

    for (idx = 0; idx < num_cands; idx++) {
        e = candidates[idx];
        cache_flush();

        for (m = 0; m < e; m++) {
            cache_load((uint32_t)m * tag_stride);
        }

        cache_load((uint32_t)e * tag_stride);

        misses = 0;
        for (m = 0; m < e; m++) {
            if (!cache_load((uint32_t)m * tag_stride)) {
                misses++;
            }
        }

        if (misses == 1) {
            return e;
        }
    }

    return 1;
}

static int detect_set_bits(int b, int E)
{
    uint32_t tag_stride = UINT32_C(1) << (10 + b);
    int k, m, r;

    for (k = 1; k <= 10; k++) {
        uint32_t probe = UINT32_C(1) << (k + b);
        int evicted = 0;

        cache_flush();
        for (m = 0; m < E; m++) {
            cache_load((uint32_t)m * tag_stride);
        }

        for (r = 0; r < E + 2; r++) {
            cache_load(probe);
        }

        for (m = 0; m < E; m++) {
            if (!cache_load((uint32_t)m * tag_stride)) {
                evicted = 1;
                break;
            }
        }

        if (evicted) {
            return k - 1;
        }
    }

    return 9;
}

static int detect_write_allocate(void)
{
    cache_flush();
    cache_store(0);
    return cache_load(0) ? 1 : 0;
}

static int detect_policy(int b, int s, int E)
{
    uint32_t set_stride = UINT32_C(1) << (s + b);
    int trials = 64;
    int t, m;
    int hit0_miss1 = 0;
    int miss0_hit1 = 0;
    int h0, h1;

    if (E <= 1) {
        return POLICY_LRU;
    }

    for (t = 0; t < trials; t++) {
        cache_flush();
        for (m = 0; m < E; m++) {
            cache_load((uint32_t)m * set_stride);
        }

        cache_load(0);

        cache_load((uint32_t)E * set_stride);

        h0 = cache_load(0);
        h1 = cache_load(set_stride);

        if (h0 && !h1) {
            hit0_miss1++;
        } else if (!h0 && h1) {
            miss0_hit1++;
        }
    }

    if (hit0_miss1 == trials && miss0_hit1 == 0) {
        return POLICY_LRU;
    }
    if (miss0_hit1 == trials && hit0_miss1 == 0) {
        return POLICY_FIFO;
    }
    return POLICY_RANDOM;
}

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    report(b, 0, 0, POLICY_LRU, 1);
}
