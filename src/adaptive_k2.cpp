#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <random>
#include <string>
#include <unordered_map>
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
static bool is_prime128(u128 n) {
    if (n < 2) return false;
    if (n == 2 || n == 3 || n == 5 || n == 7) return true;
    if (n % 2 == 0 || n % 3 == 0 || n % 5 == 0 || n % 7 == 0) return false;
    u128 d = n - 1; int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    static const u64 bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for (u64 a : bases) {
        if ((u128)a >= n) break;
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

static std::string to_str(u128 x) {
    if (x == 0) return "0";
    std::string s;
    while (x > 0) { s.push_back((char)('0' + (int)(x % 10))); x /= 10; }
    std::reverse(s.begin(), s.end());
    return s;
}

struct Hash128 {
    size_t operator()(u128 x) const noexcept {
        u64 lo = (u64)x, hi = (u64)(x >> 64);
        lo ^= hi * 0x9e3779b97f4a7c15ULL + (lo << 6) + (lo >> 2);
        return (size_t)lo;
    }
};

static std::vector<u128> get_divs128(const std::vector<std::pair<u64, int>>& fac) {
    std::vector<u128> divs = {1};
    for (auto [p, e] : fac) {
        size_t sz = divs.size();
        for (size_t i = 0; i < sz; ++i) {
            u128 pk = p;
            for (int j = 0; j < e; ++j) { divs.push_back(divs[i] * pk); pk *= p; }
        }
    }
    std::sort(divs.begin(), divs.end());
    return divs;
}

int main() {
    std::vector<std::pair<u64, int>> fac = {{2,5},{3,3},{5,2},{7,1},{11,1},{13,1}};
    u64 Q64 = 1;
    for (auto [p, e] : fac) for (int i = 0; i < e; ++i) Q64 *= p;
    auto divs13 = get_divs128(fac);
    std::vector<u64> mods13;
    for (u128 d : divs13) if (d >= 3 && is_prime128(2 * d + 1)) mods13.push_back((u64)d);
    size_t M13 = mods13.size();

    std::mt19937_64 rng(987654321);
    std::vector<uint8_t> cnt(Q64);
    std::vector<uint32_t> ulist; ulist.reserve(Q64);
    std::vector<int32_t> pos(Q64);
    auto add_u = [&](uint32_t x) { pos[x] = (int32_t)ulist.size(); ulist.push_back(x); };
    auto rem_u = [&](uint32_t x) {
        int32_t p = pos[x]; uint32_t last = ulist.back();
        ulist[p] = last; pos[last] = p; ulist.pop_back(); pos[x] = -1;
    };

    u64 best_uncov = Q64;
    std::vector<u64> best_res(M13, 0);
    for (int rst = 0; rst < 3; ++rst) {
        std::fill(cnt.begin(), cnt.end(), 0);
        ulist.clear();
        for (uint32_t x = 0; x < (uint32_t)Q64; ++x) { pos[x] = (int32_t)x; ulist.push_back(x); }
        std::vector<u64> cur_r(M13, 0);
        for (size_t i = 0; i < M13; ++i) {
            u64 k = mods13[i], br = 0;
            if (i < 12 && rst > 0) br = rng() % k;
            else {
                std::vector<u64> g(k, 0);
                for (uint32_t x : ulist) g[x % k]++;
                u64 bc = 0; int ties = 0;
                for (u64 r = 0; r < k; ++r) {
                    if (g[r] > bc) { bc = g[r]; br = r; ties = 1; }
                    else if (g[r] == bc) { ++ties; if (rng() % (u64)ties == 0) br = r; }
                }
            }
            cur_r[i] = br;
            for (u64 x = br; x < Q64; x += k) { if (cnt[x] == 0) rem_u((uint32_t)x); ++cnt[x]; }
        }
        double T_start = std::max(20.0, (double)ulist.size() * 0.25), T_end = 0.2;
        for (int it = 0; it < 15000 && !ulist.empty(); ++it) {
            double temp = T_start * std::pow(T_end / T_start, (double)it / 15000.0);
            size_t idx = (rng() % 10 < 3) ? (rng() % std::min<size_t>(M13, 35)) : (rng() % M13);
            u64 k = mods13[idx], old_r = cur_r[idx], lost = 0;
            for (u64 x = old_r; x < Q64; x += k) { --cnt[x]; if (cnt[x] == 0) { add_u((uint32_t)x); ++lost; } }
            u64 new_r = old_r, gained = 0;
            if ((it & 1) == 0 && ulist.size() < 80000) {
                std::vector<u64> g(k, 0);
                for (uint32_t x : ulist) g[x % k]++;
                u64 bc = 0; int ties = 0;
                for (u64 r = 0; r < k; ++r) {
                    if (g[r] > bc) { bc = g[r]; new_r = r; ties = 1; }
                    else if (g[r] == bc) { ++ties; if (rng() % (u64)ties == 0) new_r = r; }
                }
                gained = bc;
            } else {
                new_r = ulist[rng() % ulist.size()] % k;
                for (u64 x = new_r; x < Q64; x += k) if (cnt[x] == 0) ++gained;
            }
            int64_t delta = (int64_t)lost - (int64_t)gained;
            bool acc = (delta <= 0) || (std::uniform_real_distribution<double>(0.0, 1.0)(rng) < std::exp(-(double)delta / temp));
            u64 ch = acc ? new_r : old_r; cur_r[idx] = ch;
            for (u64 x = ch; x < Q64; x += k) { if (cnt[x] == 0) rem_u((uint32_t)x); ++cnt[x]; }
            if (ulist.size() < best_uncov) { best_uncov = ulist.size(); best_res = cur_r; }
        }
    }

    std::fill(cnt.begin(), cnt.end(), 0);
    std::vector<std::pair<u128, u128>> all_congs;
    for (size_t i = 0; i < M13; ++i) {
        all_congs.push_back({best_res[i], mods13[i]});
        for (u64 x = best_res[i]; x < Q64; x += mods13[i]) cnt[x] = 1;
    }
    std::vector<u128> pts;
    for (u64 x = 0; x < Q64; ++x) if (cnt[x] == 0) pts.push_back(x);
    std::vector<uint8_t>().swap(cnt);
    std::vector<uint32_t>().swap(ulist);
    std::vector<int32_t>().swap(pos);
    u128 Q = Q64;
    printf("Stage 1 (Q=%s): #pts=%zu (dens=%.7f)\n", to_str(Q).c_str(), pts.size(), (double)pts.size() / (double)Q);
    fflush(stdout);

    // Adaptive greedy prime selector: at each step, pick p in {2,3,5,7,11,13,17,19,23,29,31}
    // that maximizes (#new_mods / p) while keeping pts.size() * p <= 6,000,000 and tau <= 40,000!
    std::vector<u64> cand_ps = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31};
    for (int step = 0; step < 12 && !pts.empty(); ++step) {
        u64 best_p = 0;
        double best_score = -1.0;
        std::vector<u128> best_mods;
        u128 best_pe = 0;

        for (u64 p : cand_ps) {
            if (pts.size() * p > 6000000) continue;
            u128 pe_new = p;
            for (auto kv : fac) if (kv.first == p) for (int j = 0; j < kv.second; ++j) pe_new *= p;
            // Check overflow
            if (Q > ((u128)1 << 115) / p) continue;
            std::vector<std::pair<u64, int>> other_fac;
            size_t tau_other = 1;
            for (auto kv : fac) if (kv.first != p) { other_fac.push_back(kv); tau_other *= (size_t)(kv.second + 1); }
            if (tau_other > 20000) continue;
            auto odivs = get_divs128(other_fac);
            std::vector<u128> new_mods;
            for (u128 d : odivs) {
                u128 k = pe_new * d;
                if (is_prime128(2 * k + 1)) new_mods.push_back(k);
            }
            // Score: #new_mods / p (approximates shrinkage!)
            double sc = (double)new_mods.size() / (double)p;
            if (sc > best_score) {
                best_score = sc;
                best_p = p;
                best_pe = pe_new;
                best_mods = std::move(new_mods);
            }
        }
        if (best_p == 0) break;

        u128 Q_old = Q;
        Q *= best_p;
        bool found = false;
        for (auto& kv : fac) if (kv.first == best_p) { kv.second++; found = true; break; }
        if (!found) fac.push_back({best_p, 1});

        std::vector<u128> npts; npts.reserve(pts.size() * best_p);
        for (u128 x : pts) for (u64 j = 0; j < best_p; ++j) npts.push_back(x + (u128)j * Q_old);
        pts.swap(npts);
        std::sort(best_mods.begin(), best_mods.end());

        size_t before = pts.size();
        for (u128 k : best_mods) {
            if (pts.empty()) break;
            u128 br = 0; u64 bc = 0;
            if (k <= 2000000) {
                std::vector<uint32_t> g((size_t)k, 0);
                for (u128 x : pts) g[(size_t)(x % k)]++;
                for (size_t r = 0; r < (size_t)k; ++r) if (g[r] > bc) { bc = g[r]; br = r; }
            } else {
                std::unordered_map<u128, uint32_t, Hash128> g;
                g.reserve(std::min<size_t>(pts.size(), 400000));
                for (u128 x : pts) g[x % k]++;
                for (auto& kv : g) if (kv.second > bc) { bc = kv.second; br = kv.first; }
            }
            if (bc > 0) {
                auto it = std::remove_if(pts.begin(), pts.end(), [k, br](u128 x) { return x % k == br; });
                pts.erase(it, pts.end());
                all_congs.push_back({br, k});
            }
        }
        printf("  Step %2d *p=%2llu (pe=%5s, #mods=%4zu, sc=%.1f): pts %7zu -> %7zu (dens=%.10f)\n",
               step, (unsigned long long)best_p, to_str(best_pe).c_str(),
               best_mods.size(), best_score, before, pts.size(), (double)pts.size() / (double)Q);
        fflush(stdout);
    }
    if (pts.empty()) {
        printf("\n*** 100%% SOLVED K\\{2}! TOTAL CONGRUENCES = %zu ***\n", all_congs.size());
        std::ofstream fout("k_minus_2_SOLVED.txt");
        for (auto [r, k] : all_congs) fout << to_str(r) << " " << to_str(k) << "\n";
    }
    return 0;
}
