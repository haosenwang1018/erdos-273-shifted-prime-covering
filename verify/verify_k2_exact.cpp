#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <numeric>
#include <string>
#include <unordered_set>
#include <vector>

using u64 = uint64_t;
using u128 = __uint128_t;

static u128 mulmod128(u128 a, u128 b, u128 m) {
    if (m <= ((u128)1 << 64)) return (a % m) * (b % m) % m;
    u128 res = 0; a %= m;
    while (b > 0) {
        if (b & 1) { res += a; if (res >= m) res -= m; }
        a <<= 1; if (a >= m) a -= m;
        b >>= 1;
    }
    return res;
}
static u128 powmod128(u128 a, u128 e, u128 m) {
    u128 r = 1; a %= m;
    while (e > 0) {
        if (e & 1) r = mulmod128(r, a, m);
        a = mulmod128(a, a, m);
        e >>= 1;
    }
    return r;
}
static bool is_prime64(u64 n) {
    if (n < 2) return false;
    if (n == 2 || n == 3 || n == 5 || n == 7) return true;
    if (n % 2 == 0 || n % 3 == 0 || n % 5 == 0 || n % 7 == 0) return false;
    u64 d = n - 1; int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    // Deterministic Miller-Rabin for all 64-bit integers
    static const u64 bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (u64 a : bases) {
        if (a >= n) break;
        u128 x = powmod128(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = mulmod128(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

int main(int argc, char** argv) {
    const char* path = (argc >= 2) ? argv[1] : "data/k_minus_2_SOLVED.txt";
    std::ifstream fin(path);
    if (!fin) { fprintf(stderr, "Cannot open %s\n", path); return 1; }
    std::vector<std::pair<u64, u64>> congs;
    std::unordered_set<u64> seen_k;
    u64 r, k;
    u64 L = 1;
    double rec_sum = 0.0;
    u64 min_k = ~0ULL, max_k = 0;
    while (fin >> r >> k) {
        if (k < 3) { fprintf(stderr, "FAIL: k=%llu < 3\n", (unsigned long long)k); return 1; }
        if (r >= k) { fprintf(stderr, "FAIL: r=%llu >= k=%llu\n", (unsigned long long)r, (unsigned long long)k); return 1; }
        if (!seen_k.insert(k).second) { fprintf(stderr, "FAIL: duplicate k=%llu\n", (unsigned long long)k); return 1; }
        if (!is_prime64(2 * k + 1)) { fprintf(stderr, "FAIL: 2*%llu+1=%llu not prime\n", (unsigned long long)k, (unsigned long long)(2*k+1)); return 1; }
        congs.push_back({r, k});
        L = std::lcm(L, k);
        rec_sum += 1.0 / (double)k;
        min_k = std::min(min_k, k);
        max_k = std::max(max_k, k);
    }
    printf("Loaded %zu congruences from %s\n", congs.size(), path);
    printf("  min_k = %llu, max_k = %llu, sum(1/k) = %.6f, lcm = %llu\n",
           (unsigned long long)min_k, (unsigned long long)max_k, rec_sum, (unsigned long long)L);
    printf("  All k >= 3 distinct; all 2k+1 deterministically prime.\n");

    // Exact coverage proof over ALL of [0, L) via stepwise CRT lifting
    u64 Q = 21621600ULL; // 2^5 * 3^3 * 5^2 * 7 * 11 * 13
    if (L % Q != 0) { fprintf(stderr, "FAIL: Q does not divide L\n"); return 1; }
    std::vector<uint8_t> cov(Q, 0);
    std::vector<bool> used(congs.size(), false);
    for (size_t i = 0; i < congs.size(); ++i) {
        if (Q % congs[i].second == 0) {
            used[i] = true;
            for (u64 x = congs[i].first; x < Q; x += congs[i].second) cov[x] = 1;
        }
    }
    std::vector<u64> pts;
    for (u64 x = 0; x < Q; ++x) if (!cov[x]) pts.push_back(x);
    std::vector<uint8_t>().swap(cov);
    printf("  At Q=%llu: exact uncovered pts = %zu\n", (unsigned long long)Q, pts.size());

    std::vector<u64> steps = {3, 2, 2, 3, 7, 5, 17, 2};
    for (u64 p : steps) {
        if (pts.empty()) break;
        u64 Q_old = Q;
        Q *= p;
        std::vector<u64> npts;
        npts.reserve(pts.size() * p);
        for (u64 x : pts) for (u64 j = 0; j < p; ++j) npts.push_back(x + j * Q_old);
        pts.swap(npts);
        size_t applied = 0;
        for (size_t i = 0; i < congs.size(); ++i) {
            if (!used[i] && Q % congs[i].second == 0) {
                used[i] = true;
                ++applied;
                u64 cr = congs[i].first, ck = congs[i].second;
                auto it = std::remove_if(pts.begin(), pts.end(), [cr, ck](u64 x) { return x % ck == cr; });
                pts.erase(it, pts.end());
            }
        }
        printf("  *p=%2llu -> Q=%13llu (applied %4zu congs): exact uncovered pts = %zu\n",
               (unsigned long long)p, (unsigned long long)Q, applied, pts.size());
    }
    if (pts.empty()) {
        printf("\n*** 100%% EXACT VERIFICATION PASSED: 0 / %llu UNCOVERED! ***\n", (unsigned long long)L);
        return 0;
    } else {
        printf("\n!!! VERIFICATION FAILED: %zu UNCOVERED POINTS !!!\n", pts.size());
        return 1;
    }
}
