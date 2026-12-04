#!/usr/bin/env python3
"""Independent zero-trust Python verifier for:
1. data/copy1_30mods.txt (exact 100% check over [0, lcm))
2. data/k_minus_2_SOLVED.txt (exact distinctness, deterministic 64-bit primality of 2k+1, LCM, and spot checks)
For 100% exhaustive coverage proof of k_minus_2_SOLVED.txt over all 926,269,344,000 residues, run verify/verify_k2_exact.cpp.
"""
import math
import os
import random

def is_prime64(n: int) -> bool:
    if n < 2: return False
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if n == p: return True
        if n % p == 0: return False
    d, s = n - 1, 0
    while (d & 1) == 0:
        d >>= 1
        s += 1
    for a in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37):
        if a >= n: break
        x = pow(a, d, n)
        if x == 1 or x == n - 1: continue
        for _ in range(s - 1):
            x = pow(x, 2, n)
            if x == n - 1: break
        else:
            return False
    return True

def load_congs(path: str):
    congs = []
    with open(path) as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#"): continue
            r, k = map(int, line.split())
            congs.append((r, k))
    return congs

def verify_copy1(path: str):
    congs = load_congs(path)
    ks = [k for _, k in congs]
    assert len(ks) == len(set(ks)), "Duplicate modulus in copy1!"
    assert all(0 <= r < k for r, k in congs), "Invalid residue!"
    assert all(k >= 2 and is_prime64(2 * k + 1) for k in ks), "Non-prime 2k+1 in copy1!"
    L = 1
    for k in ks: L = math.lcm(L, k)
    cov = bytearray(L)
    for r, k in congs:
        cov[r::k] = b"\x01" * ((L - 1 - r) // k + 1)
    assert all(cov), f"Uncovered residues in copy1: {L - sum(cov)}"
    print(f"[PASS] {path}: {len(congs)} congruences, lcm={L}, sum(1/k)={sum(1/k for k in ks):.6f}, 0/{L} uncovered.")

def verify_k2_metadata(path: str):
    congs = load_congs(path)
    ks = [k for _, k in congs]
    assert len(ks) == len(set(ks)), "Duplicate modulus in k_minus_2!"
    assert all(0 <= r < k for r, k in congs), "Invalid residue!"
    assert all(k >= 3 and is_prime64(2 * k + 1) for k in ks), "Non-prime 2k+1 or k < 3!"
    L = 1
    for k in ks: L = math.lcm(L, k)
    rng = random.Random(20261204)
    for x in range(10000):
        assert any(x % k == r for r, k in congs), f"Uncovered x={x}"
    for _ in range(10000):
        x = rng.randrange(L)
        assert any(x % k == r for r, k in congs), f"Uncovered random x={x}"
    print(f"[PASS] {path}: {len(congs)} congruences, min_k={min(ks)}, max_k={max(ks)}, lcm={L}, sum(1/k)={sum(1/k for k in ks):.6f} (all primes deterministic; 20,000 spot checks passed).")

if __name__ == "__main__":
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    verify_copy1(os.path.join(root, "data", "copy1_30mods.txt"))
    verify_k2_metadata(os.path.join(root, "data", "k_minus_2_SOLVED.txt"))
