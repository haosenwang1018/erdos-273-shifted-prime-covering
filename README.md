# Erdős Problem #273: Exact Solution to the $p \ge 7$ Shifted-Prime Covering System ($\mathcal{K} \setminus \{2\}$)

**Author:** Haosen Wang (王昊森)

This repository contains an **explicit, 100%-verified finite covering system of $\mathbb{Z}$** with distinct moduli $k_i \ge 3$ such that every $p_i = 2k_i + 1 \ge 7$ is prime, together with a 30-modulus cover of $\mathbb{Z}$ inside $\mathcal{K}$ and a quantitative audit of the remaining gap to full Erdős Problem #273.

## Problem Context & Scope

**Erdős Problem #273** asks whether there exists a finite covering system of $\mathbb{Z}$ with distinct moduli all of the form $m_i = p_i - 1$ for primes $p_i \ge 5$.

Since every $m_i = p_i - 1$ ($p_i \ge 5$) is even ($m_i = 2k_i$ with $2k_i + 1$ prime), `#273` is equivalent to finding **two disjoint** finite covering systems $\mathcal{K}_0, \mathcal{K}_1$ of $\mathbb{Z}$ inside:

$$\mathcal{K} = \{k \ge 2 : 2k + 1 \text{ is prime}\}.$$

### What Is Solved Here vs. What Remains Open
- **100% Solved & Exhaustively Verified ($\mathcal{K} \setminus \{2\}$, i.e., $p \ge 7$):**
  We construct an explicit finite covering system of $\mathbb{Z}$ inside $\mathcal{K} \setminus \{2\}$ (equivalently, covering all odd integers using distinct moduli $m_i = p_i - 1$ with primes $p_i \ge 7$, resolving the half-problem previously searched up to $\mathrm{lcm} \le 15{,}120$).
- **100% Solved & Exhaustively Verified (Copy 1, 30 moduli):**
  A compact 30-congruence covering system of $\mathbb{Z}$ inside $\mathcal{K}$ with $\mathrm{lcm} = 166{,}320$.
- **Still Open (Full `#273`):**
  Full `#273` requires two disjoint covers simultaneously (reducible to solving $\mathcal{K} \setminus \{2, 3, 6\}$). See [SUMMARY_273.md](SUMMARY_273.md) for our BBMST 2022 disproof-barrier calculation ($\eta(5000) = 1.960 > 1$) and $P \le 71$ phase-transition audit.

---

## Summary of Verified Constructions

| Construction | File | # Congruences | $\min k$ | $\max k$ | $\mathrm{lcm}$ | $\sum 1/k$ | Exact Coverage Proof |
|---|---|---:|---:|---:|---|---:|---|
| **$\mathcal{K} \setminus \{2\}$ ($p \ge 7$)** | `data/k_minus_2_SOLVED.txt` | **1,349** | 3 | 66,162,096,000 | $926{,}269{,}344{,}000 = 2^8 \cdot 3^5 \cdot 5^3 \cdot 7^2 \cdot 11 \cdot 13 \cdot 17$ | 2.060574 | `0 / 926,269,344,000` uncovered (`verify/verify_k2_exact.cpp`) |
| **Copy 1 ($\mathcal{K}$)** | `data/copy1_30mods.txt` | **30** | 2 | 504 | $166{,}320 = 2^4 \cdot 3^3 \cdot 5 \cdot 7 \cdot 11$ | 1.524483 | `0 / 166,320` uncovered (`verify/verify_all.py`) |

---

## Method: Adaptive `#new_mods / p` Implosion

Implemented in `src/adaptive_k2.cpp`:
1. **Stage 1 (High-Temperature SA with Exact Best-Residue Moves):** On $Q_{13} = 2^5 \cdot 3^3 \cdot 5^2 \cdot 7 \cdot 11 \cdot 13 = 21{,}621{,}600$, reduces uncovered points to `9,505` (`0.0440%`).
2. **Stage 2 (Adaptive Prime-Power Lifting):** At each step, selects the prime $p$ maximizing $\text{sc} = \#\{\text{new shifted-prime moduli}\} / p$.
   - Steps 0–5 (`*3, *2, *2, *3, *7, *5`) grow $\tau(Q)$ to `2,304` while keeping uncovered points at `221,324`.
   - **Step 6 (`*17`, 637 new moduli, $\text{sc} = 37.5$):** Uncovered points implode from `3,762,508` to `172` ($21{,}875\times$ drop in a single step).
   - **Step 7 (`*2`, 19 congruences applied):** `344 → 0` (exact zero).

---

## Zero-Trust Independent Verification

### 1. Exhaustive 100% Exact C++ Verifier (~1 second)
Verifies distinctness of all 1,349 moduli $k \ge 3$, deterministic 64-bit Miller–Rabin primality of every $2k + 1$, and exact `0 / 926,269,344,000` uncovered residues via stepwise CRT lifting:

```bash
clang++ -std=c++17 -O3 -Wall -Wextra -Werror verify/verify_k2_exact.cpp -o verify_k2_exact
./verify_k2_exact data/k_minus_2_SOLVED.txt
```

### 2. Standalone Python Verifier
Exhaustively verifies `data/copy1_30mods.txt` over all `166,320` residues and independently checks distinctness, deterministic primality, LCM, and 20,000 spot checks on `data/k_minus_2_SOLVED.txt`:

```bash
python3 verify/verify_all.py
```

### 3. Reproducing the Solver from Scratch
```bash
clang++ -std=c++17 -O3 -Wall -Wextra -Werror src/adaptive_k2.cpp -o adaptive_k2
./adaptive_k2
```
