# Conway's 99-Graph (`srg(99, 14, 1, 2)`): Partial Automorphism Exclusions

Machine-checkable Lean 4 theorems and dual-encoded Pure-RUP LRAT proofs ruling out specific automorphism classes of Conway's putative strongly regular graph $\mathrm{srg}(99, 14, 1, 2)$.

> **Scope and Limitations:** The global existence of Conway's 99-graph remains **open**. This repository does not rule out an asymmetric graph ($|\mathrm{Aut}(\Gamma)| = 1$) or settle the remaining irreducible `Class 6` central-involution orbits `(0, 7, 0)`. All claims here are restricted to the specific automorphism groups and structural sub-cases listed below.

---

## In Plain Language

John Conway asked in 1971 whether there is a 99-vertex graph in which every vertex has 14 neighbors, every pair of adjacent vertices shares 1 common neighbor, and every pair of non-adjacent vertices shares 2 common neighbors. Every finite symmetry of such a graph has prime-order elements (`p in {2, 3, 5, 7, 11, 13}`, with `11` and `13` already excluded in the literature).

This repository archives standalone, dependency-free certificates that rule out:
- **All order-7 automorphisms (`p = 7`):** closes the final remaining case `|Fix(g)| = 1` (`p7_fix1`, `0.82 s` in dual-encoded Pure-RUP LRAT), unconditionally proving $7 \nmid |\mathrm{Aut}(\Gamma)|$.
- **Frobenius group $\mathrm{Frob}(21) \cong \mathbb{Z}_7 \rtimes \mathbb{Z}_3$** and sample prime-order profiles (`p = 5` with 9 fixed points, `p = 3` with 33 fixed points).
- **18 of the 19 involution profiles (`p = 2`):** every involution with `|Fix(g)| >= 3` is certified `UNSAT` in dual-encoded LRAT, leaving only the single fixed-point profile `(0, 7, 0)` (`|Fix(g)| = 1`).
- **Central involution `(0, 7, 0)` reductions and partial orbit exclusions:** 42 zero-axiom Lean 4 theorems (`0 sorryAx`, [`verify-it-yourself/ChiralNullspaceAndHandshaking.lean`](verify-it-yourself/ChiralNullspaceAndHandshaking.lean)) formalizing the 6D orthoplex / `12 x 60` incidence reductions, plus certified `UNSAT` exclusions across decomposable and symmetric strata (`913 / 913` symmetric & decomposable orbits; `1,199 / 3,580` total $B_6$ orbits certified, with the irreducible `Class 6` tail still open for distributed verification).
- **Cayley non-existence across the five-graph family** ($v \in \{99, 6273, 494019\}$, documented in [`docs/FIVE_MASTER_THEOREMS_AND_5GRAPH_CLASSIFICATION.md`](docs/FIVE_MASTER_THEOREMS_AND_5GRAPH_CLASSIFICATION.md)).

---

## Quick Verification (~18 Seconds, Zero Dependencies)

Run the standard-library LRAT verifier from the repository root:

```sh
sh verify-it-yourself/run_checks.sh
```

Using only the Python 3 standard library, `verify-it-yourself/verify.py`:
1. Re-generates all **54 CNF formulas** from scratch under two independent cardinality encodings (Sinz 2005 Sequential Counter and Bailleux-Boufkhad 2003 Binary Tree Totalizer).
2. Runs the positive satisfiability control on $\mathrm{srg}(9, 4, 1, 2) \cong K_3 \square K_3$.
3. Checks exact clause membership of all 54 trimmed `*_core.cnf` files and verifies SHA-256 digests against `object/certificate.json` and `SHA256SUMS`.
4. Checks every Reverse Unit Propagation (`RUP`) step across all **92,259 steps (`0 RAT lemmas`)** of the 54 LRAT proofs down to the empty clause `0`.

Additional independent checks included in this repository:
- **Lean 4 formalization (`0 sorryAx`):** `lean verify-it-yourself/ChiralNullspaceAndHandshaking.lean`
- **Asymmetric $14 \oplus 70$ Bose-Mesner check:** `python3 asymmetric_research/verify_lens3_asymmetric.py`
- **Seed dodecagon and decomposable orbit checks:** see [`RUN_IT_YOURSELF.md`](RUN_IT_YOURSELF.md) and [`CONTRIBUTING.md`](CONTRIBUTING.md) for GPU bundle verification on the remaining `Class 6` orbits.

---

## Summary of Certified LRAT Theorems (27 Theorems = 54 Dual Proofs)

| Group | Theorem ID | Structural Case | Encoding A (Sinz 2005) | Encoding B (Totalizer) | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| Local | `p2_1_inner_matching_k14` | $\Gamma_1(x) \not\cong 7 K_2$ ($\lambda=1$) | `55` cls / `9` RUP | `55` cls / `9` RUP | Certified UNSAT |
| Local | `p2_2_outer_pair_uniqueness` | $\Gamma_2(x)$ pair bijection ($\mu=2$) | `29` cls / `2` RUP | `30` cls / `2` RUP | Certified UNSAT |
| Local | `p2_3_triangle_forbiddance` | Triangle-free outer neighborhood | `7` cls / `2` RUP | `7` cls / `2` RUP | Certified UNSAT |
| Local | `p2_4_outer_degree_balance` | Outer degree balance ($k_2 = 12$) | `45` cls / `4` RUP | `48` cls / `5` RUP | Certified UNSAT |
| Local | `p2_5_srg9_uniqueness` | Unique local $\mathrm{srg}(9,4,1,2) \cong K_3 \square K_3$ | `348` cls / `241` RUP | `348` cls / `241` RUP | Certified UNSAT + SAT witness |
| **$p=7$** | **`p7_fix1`** | **$p=7$, $\|\mathrm{Fix}(g)\|=1$ ($14 \times 7$-cycles)** | **`36,342` cls / `10,590` RUP** | **`17,392` cls / `5,209` RUP** | **Certified UNSAT (`0.82 s`)** |
| $p=5$ | `p5_t1_fix9` | $p=5$, $\|\mathrm{Fix}(g)\|=9$ ($18 \times 5$-cycles) | `91` cls / `1` RUP | `11` cls / `1` RUP | Certified UNSAT |
| $p=3$ | `p3_t1_fix33` | $p=3$, $\|\mathrm{Fix}(g)\|=33$ ($22 \times 3$-cycles) | `12` cls / `1` RUP | `12` cls / `1` RUP | Certified UNSAT |
| Group | `frob21_z7_z3` | $\mathrm{Frob}(21) \cong \mathbb{Z}_7 \rtimes \mathbb{Z}_3$ | `36,214` cls / `10,331` RUP | `17,843` cls / `5,293` RUP | Certified UNSAT |
| $p=2$ | `p2_a0_b1_c6_fix29` .. `p2_a2_b1_c2_fix13` | 14 Involution profiles (`|Fix(g)| >= 13`) | `120,034` cls / `34,321` RUP | `72,000` cls / `25,872` RUP | Certified UNSAT |
| $p=2$ | `p2_a2_b2_c1_fix7` | $p=2$, profile `(2,2,1)`, $\|\mathrm{Fix}(g)\|=7$ | `743` cls / `17` RUP | `91` cls / `8` RUP | Certified UNSAT (`0.12 s`) |
| $p=2$ | `p2_a2_b3_c0_fix5` | $p=2$, profile `(2,3,0)`, $\|\mathrm{Fix}(g)\|=5$ | `906` cls / `14` RUP | `91` cls / `8` RUP | Certified UNSAT (`0.13 s`) |
| $p=2$ | `p2_a3_b0_c1_fix9` | $p=2$, profile `(3,0,1)`, $\|\mathrm{Fix}(g)\|=9$ | `1,583` cls / `1` RUP | `74` cls / `1` RUP | Certified UNSAT (`0.12 s`) |
| $p=2$ | `p2_a3_b1_c0_fix7` | $p=2$, profile `(3,1,0)`, $\|\mathrm{Fix}(g)\|=7$ | `1,024` cls / `55` RUP | `180` cls / `18` RUP | Certified UNSAT (`0.14 s`) |

---

## Repository Map and Extended Documentation

- [`verify-it-yourself/`](verify-it-yourself/): Standalone pure-Python LRAT RUP checker (`verify.py`, `run_checks.sh`), Lean 4 formalization (`ChiralNullspaceAndHandshaking.lean`), and CPU/CUDA orbit checkers.
- [`object/`](object/): `certificate.json`, all 54 trimmed CNF cores (`*_core.cnf`), and Pure-RUP LRAT proof files (`*.lrat`).
- [`how-we-built-it/`](how-we-built-it/): Proof generation scripts (`verify_lens1_p2.py`, `verify_lens2_p1.py`).
- [`asymmetric_research/`](asymmetric_research/): Algebraic-spectral verification of the $14 \oplus 70$ decomposition and $B_7$ Bose-Mesner algebra (`verify_lens3_asymmetric.py`).
- [`docs/CLASSICAL_PROOFS_FROM_SRG_AXIOMS.md`](docs/CLASSICAL_PROOFS_FROM_SRG_AXIOMS.md): Classical derivations of the `12 x 60` incidence equations from the $\mathrm{SRG}(99,14,1,2)$ axioms.
- [`docs/FIVE_MASTER_THEOREMS_AND_5GRAPH_CLASSIFICATION.md`](docs/FIVE_MASTER_THEOREMS_AND_5GRAPH_CLASSIFICATION.md): Proofs across the five-graph family $v \in \{9, 99, 243, 6273, 494019\}$.
- [`docs/SYMMETRIC_POLYGONAL_GENERALIZATION_AND_SEED_C12.md`](docs/SYMMETRIC_POLYGONAL_GENERALIZATION_AND_SEED_C12.md) and [`docs/CLASS6_BUNDLE_INDEX_AND_LEDGER.md`](docs/CLASS6_BUNDLE_INDEX_AND_LEDGER.md): Seed dodecagon $C_{12}$ reduction (`913 / 913` orbits) and `Class 6` distributed ledger.
- [`docs/META_DIRECTIONS_6D_ORTHOPLEX_AND_7SLICE_COUPLING.md`](docs/META_DIRECTIONS_6D_ORTHOPLEX_AND_7SLICE_COUPLING.md) and [`docs/DISCOVERY_PATH_AND_WESTAR_ARCHITECTURE.md`](docs/DISCOVERY_PATH_AND_WESTAR_ARCHITECTURE.md): Extended notes and discovery log.
- [`CONTRIBUTING.md`](CONTRIBUTING.md): Instructions for contributing independent replays on the remaining `Class 6` bundles.

---

## Acknowledgments and References

- **Independent Peer Review (`@ibenarb`):** [Ralph (`@ibenarb`)](https://github.com/ibenarb) ([`ibenarb/conway99-research`](https://github.com/ibenarb/conway99-research), [Issue #1](https://github.com/mizopl/conway-99-graph/issues/1)) independently reproduced the 3,580 $B_6$-orbit decomposition, the $k_{\text{type1}} \ge 3$ parity obstruction, the 7-anchor root-selection reduction, and the 8-domain surjectivity filter, and identified the diagonal vs. independent $B_5$-quotient and 4-row vs. 8-row stabilizer distinctions.
- **Benchmark Catalyst:** [Pliny (`@elder-plinius`)](https://github.com/elder-plinius) and [`elder-plinius/V3R1T4S`](https://github.com/elder-plinius/V3R1T4S) ([PR #774](https://github.com/elder-plinius/V3R1T4S/pull/774), [PR #840](https://github.com/elder-plinius/V3R1T4S/pull/840)).
- **Prior Literature:** P. G. Cesarz and A. J. Woldar, *"On symmetries of Conway's 99-graph"*, `arXiv:2308.02978` (2023); A. Thakkar and S. Severini, `arXiv:2608.11211v2` (2026); A. A. Makhnev and I. M. Minakova (2004); H. A. Wilbrink (1983); M. Behbahani and C. Lam (2011).

<sub>Maintained in <a href="https://github.com/mizopl/we-star">mizopl/we-star</a> · <b>we*</b> = <a href="https://github.com/mizopl">@mizopl</a> + agentic systems (powered by Gemini, PROOFER v25) + deterministic verifiers.</sub>

<table>
  <tr>
    <td align="center" width="38%">
      <a href="./assets/we_star_constellation_dark.svg">
        <picture>
          <source media="(prefers-color-scheme: dark)" srcset="./assets/we_star_constellation_dark.svg">
          <source media="(prefers-color-scheme: light)" srcset="./assets/we_star_constellation_light.svg">
          <img alt="Obsidian vault constellation" src="./assets/we_star_constellation_light.svg" width="200">
        </picture>
      </a>
    </td>
    <td align="center" width="62%">
      <a href="./assets/we_star_tree_teaser_dark.svg">
        <picture>
          <source media="(prefers-color-scheme: dark)" srcset="./assets/we_star_tree_teaser_dark.svg">
          <source media="(prefers-color-scheme: light)" srcset="./assets/we_star_tree_teaser_light.svg">
          <img alt="we-star reasoning-tree excerpt" src="./assets/we_star_tree_teaser_light.svg" width="380">
        </picture>
      </a>
    </td>
  </tr>
</table>
