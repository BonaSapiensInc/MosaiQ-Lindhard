# Phase 1 port — Kim–Moriya in-grid physics interpretation

**Status:** `INTERPRETATION_RECORDED`. Physical interpretation of `KM-IN-GRID-NUMERIC-RUN-REPORT-001`. `claim: plausibility_only`. Not Kim–Moriya agreement. Not Moriya SCR closure. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_in_grid_numeric_run_report.md`](kim_moriya_in_grid_numeric_run_report.md) · [`kim_moriya_in_grid_samples.md`](kim_moriya_in_grid_samples.md) · [`../00_design_plan.md`](../00_design_plan.md)  
**Authored:** 2026-12-21

---

## 0. Interpretation header

| Field | Value |
|-------|-------|
| `interpretation_id` | `KM-IN-GRID-PHYSICS-INTERPRETATION-001` |
| Matching numeric run | `KM-IN-GRID-NUMERIC-RUN-REPORT-001` |
| `status` | `INTERPRETATION_RECORDED` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Kernel outputs | Unscaled rational-unit `evaluate_lindhard` values |
| Transverse / Hedin / Parquet | Not run |

This file interprets the recorded in-grid kernel values. It does not generate new numbers. It does not rewrite the Kim–Moriya verdict in [`../00_design_plan.md`](../00_design_plan.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this interpretation | `ad4c59ae0ea9c33eafebea8353714c4d498650e2` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Keldysh dirty porcelain | **49**. Untracked `artifacts/22_38_d5_live_work/`. Read-only. Not reverted, cleaned, or overwritten |
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime | `0o444`, `2026-11-18 23:03:58 KST` |
| `dualres_reads` | `0` |
| `lindhard_jellium_dual_used` | `0` |
| `physics_sc_claimed` | `false` |
| `direct_cmake_header_linking` | `forbidden` |
| `keldysh_src_injection` | `forbidden` |
| `dual_res_equivalence_claim` | `forbidden` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Production `ion_mass_ratio` | `1836.15267343` |
| Public bridge | `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` unchanged |
| `evaluate_lindhard` | Four-argument signature unchanged |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K4 / K5 / K7 | OPEN |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Spin splitting and minority-coordinate exit

| Observation | Recorded holding | Interpretation |
|-------------|------------------|----------------|
| `ζ=0` | `k_F↑ = k_F↓ = 0.90658901822358784`. Majority and minority `χ` coincide at `IG-FLOOR-00` and `IG-S5PROBE-00` | Unpolarized degeneracy. The two same-spin bubbles recover one Fermi surface |
| `ζ=0.05` | `k_F↑ = 0.92145377525080951`, `k_F↓ = 0.89122013361220331`. Species-local `χ` split at `IG-FLOOR-05` and `IG-S5PROBE-05` | Finite-polarization split. `k_{Fσ}` came from spin density, not `fermi_wavevector_from_rs` |
| `IG-EDGE-Q` | Majority `q_bar=0.25` in-grid. Minority `q_bar=0.25848096909460133` | Minority exits the adopted window. Label `outside SCR control` |
| `IG-EDGE-W` | Majority `omega_bar=0.15` in-grid. Minority `omega_bar=0.16034978732180219` | Minority exits the adopted window. Label `outside SCR control` |
| `IG-CORNER` | Majority corner in-grid. Minority `q_bar=0.25848096909460133`, `omega_bar=0.16034978732180219` | Minority exits the adopted window. Label `outside SCR control` |

A majority-referenced extract point can remain in-grid while the minority species-local coordinate leaves the window. Those minority edge / corner values are recorded kernel outputs labeled `outside SCR control`. They are not Moriya SCR results.

`ζ=0` / `0.05` remain engineering seeds. Q-Fe1 stays OPEN.

---

## 3. Static limit, `IG-EDGE-W` shift, and dissipative points

All values below are unscaled rational-unit kernel outputs before DOS scaling.

| Class | Points | Recorded pattern | Interpretation |
|-------|--------|------------------|----------------|
| Low-`q` static | `IG-FLOOR-00`, `IG-FLOOR-05` | `Re χ ≈ -1.0`, `Im χ = 0` | Cold reduced static Lindhard limit on each same-spin surface. Charge-sum `Re` is near `-2` because two rational-unit bubbles were added |
| Finite-`q` static | `IG-EDGE-Q` | `Re χ` still near `-1`, `Im χ = 0` | Static response remains non-dissipative in the recorded kernel. `q_bar=0.25` is the window edge, not the low-`q` floor |
| Low-`q` finite-`ω` | `IG-EDGE-W` | `Im χ = 0`. `Re χ` is positive and `O(10^{-7})`: majority `5.3319126891437918e-07`, minority `6.6138943544935324e-07` | Sign and magnitude leave the static `Re χ ≈ -1` pattern. The recorded point is nearly non-dissipative in this kernel output. It is not a Stoner or SCR closure |
| Finite `(q, ω)` dissipative | `IG-S5PROBE-00`, `IG-S5PROBE-05`, `IG-CORNER` | `Im χ` is `O(1)` and negative: majority about `-1.8849555921538637`, minority at `ζ=0.05` about `-1.9489005926408698` | Particle-hole continuum samples. Dissipation is present. These `Im χ` values are not a Moriya `⟨m²⟩` integral |

The design plan records that Stoner reads `Re` and mode-coupling integrates `Im`, and that the static-limit / sign / Hilbert relation is not locked by the current Appendix D gate. This interpretation keeps that separation. A recorded `Re χ ≈ -1` at the floor is a kernel static-limit observation. It is not `IN(0)=1` closure.

---

## 4. Residual and AUTH holds

| Field | Holding |
|-------|---------|
| Kernel outputs | Unscaled rational-unit values. Not DOS-scaled. Not a Kim–Moriya residual |
| Transverse | Not run. Transverse is not `evaluate_lindhard` |
| Hedin / Parquet | Not run |
| This-run residuals | `r_mix_G="n/a"`, `r_mix_D="n/a"`, `r_schur="n/a"`, `r_parquet_axb="n/a"` |
| S5–S8 residuals | Unmerged out-of-grid engineering records. Hedin `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Parquet `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| `q_bar=0.50` / `omega_bar=0.30` | `outside SCR control` |
| AUTH-K3 | Deferred. No ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| `claim` | `plausibility_only` |
| `physics_sc_claimed` | `false` |

---

## 5. Fact / Inference / Proposal

**Fact.** This file records a physical interpretation of `KM-IN-GRID-NUMERIC-RUN-REPORT-001`. Status is `INTERPRETATION_RECORDED`. Claim is `plausibility_only`. At `ζ=0`, majority and minority Fermi surfaces and kernel values coincided. At `ζ=0.05`, `k_{Fσ}` and species-local `χ` split. After species-local remap, minority coordinates at `IG-EDGE-Q`, `IG-EDGE-W`, and `IG-CORNER` were labeled `outside SCR control`. Low-`q` static points recorded `Re χ ≈ -1.0` and `Im χ = 0`. `IG-EDGE-W` recorded `Im χ = 0` and positive `Re χ` of order `10^{-7}`. Finite-`(q,ω)` probe and corner points recorded `O(1)` negative `Im χ`. Kernel outputs remain unscaled rational units. Transverse, Hedin, and Parquet were not run. S5–S8 residuals stayed unmerged. `"n/a"` strings stayed strings. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. `physics_sc_claimed=false`. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** The recorded values follow the expected reduced Lindhard pattern: cold static `Re χ ≈ -1`, dissipative finite-`(q,ω)` `Im χ`, and a low-`q` finite-`ω` point whose `Re χ` is no longer the static `-1`. Polarization splits the two same-spin surfaces and can push a majority-edge sample outside the minority window. Those observations remain plausibility readings of unscaled kernel outputs.

**Proposal.** Keep this file as an interpretation record. Do not treat `Re χ ≈ -1` as Stoner closure. Do not treat dissipative `Im χ` as a Moriya `⟨m²⟩` result. Do not present minority edge / corner values as Moriya SCR results. Do not merge S5–S8 residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this interpretation.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- Output claim remains `plausibility_only`.
- Kernel outputs are unscaled rational-unit values.
- No transverse / Hedin / Parquet run.
- S5–S8 residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This interpretation does not close Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
