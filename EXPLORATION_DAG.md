# Erdős Problem #273 — Formal AND–OR Proof-Search DAG

In automated theorem proving and mathematical research, an exploration map is formalized as an **AND–OR Proof-Search DAG** (Directed Acyclic Graph):

- **OR-node (`[OR]`):** Succeeding on **any one** outgoing branch resolves the node (e.g. Constructive `YES` $\lor$ Disproof `NO`).
- **AND-node (`[AND]`):** Must succeed on **all** outgoing branches simultaneously (e.g. `#273` $\iff$ Copy 1 $\land$ Copy 0 with disjoint moduli).
- **Node Statuses (strictly typed):**
  - `SOLVED`: Machine-verified, 0-error proof or explicit construction.
  - `BLOCKED_MATH`: Blocked by a proven mathematical conservation law or quantitative analytic bound (more compute will not fix it).
  - `BLOCKED_SCALE`: No known mathematical obstruction, but exceeds available RAM/compute by orders of magnitude under this representation.
  - `OPEN`: Untried frontier requiring a new mathematical structure.

---

## 1. Visual Exploration DAG

```mermaid
flowchart TD
    R["P273 [OR]: Covering system of Z with distinct m_i = p_i - 1, p_i >= 5"]

    R -->|"Disproof path"| N0["NO_DISPROOF [OR]: Prove no finite cover exists"]
    R -->|"Constructive path"| Y0["YES_TWO_COPY [AND]: Two disjoint covers K0, K1 in K = {k>=2 : 2k+1 prime}"]

    N0 --> N1["BBMST_2022 [BLOCKED_MATH]: Second-moment method (eq:moments:one) gives eta(5000)=1.960 > 1, Pr2+Pr3 >= 0.932"]
    N0 --> N2["NEW_OBSTRUCTION [OPEN]: Non-BBMST structural disproof using two-copy coupling"]

    Y0 -->|"Half-problem benchmark"| H1["K_MINUS_2 [SOLVED]: 1,349 congs, lcm=9.26e11, sum=2.0606 (adaptive_k2.cpp, exact 0/9.26e11)"]
    Y0 -->|"Branch A: Copy 1"| C1["COPY1_30MODS [SOLVED]: {2,3,6} + 27 mods of 3*t, lcm=166320, sum=1.5245 (exact 0/166320)"]
    Y0 -->|"Branch B: Copy 0"| C0["COPY0_K236 [OR]: Cover Z using K \\ {2,3,6} (k>=5, k!=6, 2k+1 prime)"]

    C0 --> B1["FLAT_BITSET [BLOCKED_SCALE]: Q13 9.33% -> Q17 7.62% -> Q19 6.62% (462M pts); implosion needs P<=31..47 (10TB..100PB)"]
    C0 --> B2["TEMPLATE_REPAIR [BLOCKED_MATH]: Virtual mods {4,7,10,12} drained by small good mods {8,14,15,20,21,30,35,36} (sum conservation)"]
    C0 --> B3["GMP_TREE [BLOCKED_MATH]: BFS -> 100k leaves in 14.7s; DFS -> 178 bits (PNT prime density collapse + 99.9% global-hit waste)"]
    C0 --> B4["NIELSEN_FIBER [BLOCKED_MATH]: Each p in [17,41] wipes 1-2 fibers of U0, but blocks grow x(p-2) vs multipliers x2"]
    C0 --> B5["CHOI_GROUPING [BLOCKED_MATH]: Grouping p divisors d|L kills only 1/2520 and 74/21.6M across all p in [17,200]"]
    C0 --> B6["BALANCED_SPLIT [BLOCKED_MATH]: Copy1={2} vs Copy0={3,6} gives sum=1.187/copy at Q13, worse than Copy1+K\\{2,3,6}"]
    C0 --> O1["NEW_STRUCTURE [OPEN]: Compressed / algebraic / recursive construction reaching P<=47 without flat Q bitset"]
```

---

## 2. Node Ledger (Exact Quantitative Evidence)

| Node ID | Type | Status | Exact Measured Evidence | Artifact / File |
|---|---|---|---|---|
| `K_MINUS_2` | Benchmark | `SOLVED` | 1,349 congs, $\mathrm{lcm} = 926{,}269{,}344{,}000$, $\sum 1/k = 2.060574$, `0 / 926,269,344,000` uncovered | `data/k_minus_2_SOLVED.txt`, `verify/verify_k2_exact.cpp` |
| `COPY1_30MODS` | AND-child | `SOLVED` | 30 congs, $\mathrm{lcm} = 166{,}320$, $\sum 1/k = 1.524483$, `0 / 166,320` uncovered | `data/copy1_30mods.txt`, `verify/verify_all.py` |
| `BBMST_2022` | OR-child | `BLOCKED_MATH` | $\delta_1 = 0.3165$, $M_2^{(2)} \le 0.5481$, $f_2 \ge 44.33 \gg g_2 = 1.261$, $\eta(5000) = 1.96041 > 1$ | `SUMMARY_273.md` |
| `FLAT_BITSET` | OR-child | `BLOCKED_SCALE` | $Q_{13}$: `9.33%` (2.02M) $\to$ $Q_{17}$: `7.62%` (28.0M, 3.8s) $\to$ $Q_{19}$: `6.62%` (462M, 34.5s); threshold $\sum 1/k \approx 1.90$–$2.07$ at $P \le 31$–$47$ ($10\text{ TB}$–$100\text{ PB}$) | `SUMMARY_273.md` |
| `TEMPLATE_REPAIR` | OR-child | `BLOCKED_MATH` | `template_Q2520`: 20 good + 18 bad; good mods drain `free_sum(1/t)` of `4, 7, 10` from `1.56–2.01` to `0.53–0.71` | `SUMMARY_273.md` |
| `GMP_TREE` | OR-child | `BLOCKED_MATH` | BFS: `675 → 100,000` leaves (14.7s); DFS: `753` leaves at `178` bits (prime density $\approx 3\%$) | `SUMMARY_273.md` |
| `NIELSEN_FIBER` | OR-child | `BLOCKED_MATH` | $p \in [17, 41]$ wipes `1–2` fibers of $U_0$ in `0.1s`, but surviving blocks grow $\times(p - 2)$ vs $h$-divisors $\times 2$ | `SUMMARY_273.md` |
| `CHOI_GROUPING` | OR-child | `BLOCKED_MATH` | All $p \in [17, 200]$ kill only `1` class mod `2,520` and `74` classes mod `21,621,600` | `SUMMARY_273.md` |
| `NEW_STRUCTURE` | OR-child | `OPEN` | Needs a covering representation reaching $P \le 47$ without storing $\mathbb{Z}/Q\mathbb{Z}$ | — |

---

## 3. Reusable Cross-Problem Lessons (For Future Erdős Problems)

1. **Always measure the phase-transition threshold BEFORE scaling hardware:**
   In `#273`, measuring $\sum 1/k$ vs. $P$ immediately revealed why $\mathcal{K} \setminus \{2\}$ imploded at $P = 17$ ($\sum = 2.06$) while $\mathcal{K} \setminus \{2, 3, 6\}$ requires $P = 31$–$47$ ($10\text{ TB}$–$100\text{ PB}$ as a flat bitset).
2. **Distinguish `BLOCKED_MATH` from `BLOCKED_SCALE`:**
   - Virtual-modulus repair (`TEMPLATE_REPAIR`) looked promising heuristically, but a 1-second conservation-law check proved it cannot bypass total $\sum 1/k$ conservation.
   - Single-leaf tree search (`GMP_TREE`) looked memory-free, but failed mathematically because killing 1 leaf throws away global coverage power and drives moduli into PNT prime-density collapse ($> 150$ bits).
3. **Adaptive `#new_mods / p` implosion is a reusable weapon for restricted covering problems:**
   Building $\tau(Q)$ with small prime powers before dropping a brand-new prime $p$ once $\#\text{new\_mods}/p \ge 35$ caused a $21{,}875\times$ single-step collapse (`3.76M → 172 → 0`) on $\mathcal{K} \setminus \{2\}$.
4. **Maintain this AND–OR DAG live from Step 1 on every future problem:**
   Every dead end gets tagged with its exact quantitative obstruction (`BLOCKED_MATH` vs. `BLOCKED_SCALE`) so no branch is ever re-explored blindly.
