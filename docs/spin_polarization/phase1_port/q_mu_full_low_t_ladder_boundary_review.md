# Phase 1 port — Q-μ full low-T ladder boundary review

**Status:** `Q_MU_LADDER_REVIEW_HOLD`. Boundary review of the Q-μ1–Q-μ7 pre-block versus a full low-T ladder pass. `claim: plausibility_only`. Q-μ remains HOLD as a full ladder. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`q_ep1_migdal_dual_omega_boundary_review.md`](q_ep1_migdal_dual_omega_boundary_review.md)  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `Q-MU-FULL-LOW-T-LADDER-BOUNDARY-REVIEW-001` |
| Live item | Q-μ1–Q-μ7 pre-block versus full low-T ladder |
| Live owner | [`open_questions.md`](open_questions.md) §2. Left unedited |
| `status` | `Q_MU_LADDER_REVIEW_HOLD` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-μ full ladder | HOLD |

This packet records why the measured Q-μ1–Q-μ7 pre-block and the `T=0` in-grid numeric run are not a full low-T ladder pass. Live Q-μ text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `ee05d1713ce4777b83c80bbeb2bd2c51307ec9a6` |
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
| AUTH-K1 / AUTH-K11 | CLOSED within approved T1 boundary / manifest scope |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K4 / K5 / K7 | OPEN |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Why the pre-block and the `T=0` numeric run are not a full ladder pass

| Holding | Current record | Why this is not a full low-T ladder pass |
|---------|----------------|------------------------------------------|
| Q-μ1–Q-μ7 | Measured and ladder-checked. `δ_μ=0.05`. `q=0` rejected first. Evaluation-point pre-block only | The pre-block is an engineering `ω≈μ` rule. It is not a full `80→0` K precision / path audit |
| Ladder rows | `80 / 40 / 20 / 10 / 4 / 1 / 0` K on majority, minority, and `ion_fe` | Recording path tags and `τ` on those rows is a pre-block measurement, not a declared full-ladder physics pass |
| `T=0` `pole_only` | Q-μ7 uses the same `δ_μ=0.05` predicate | Same window at `T=0` is a pre-block rule. It is not a full-ladder close |
| In-grid numeric run | `T=0`, `τ=0`, `γ=1` kernel evaluation of seven extracted coordinates | A `T=0` Lindhard evaluation is not an `80→0` K ladder audit |
| Default sample | `q_bar=0.50`, `omega_bar=0.30` | Out-of-grid engineering point. `outside SCR control` |
| Stage 0 edge | Pre-block does not repair the card edge NaN | A full ladder must not collapse edge singularity into one pass number |
| S6 CTest | `Phase1KkPrecisionLadder` checks the pre-block rules | CTest passage of the pre-block is not a full low-T ladder physics pass |
| Gate 5 | Pre-block PASS. Full low-T ladder HOLD | Gate 5 PASS is separation labeling, not a full-ladder promotion |

[`open_questions.md`](open_questions.md) §2.4 records that Q-μ1–Q-μ7 are closed as a pre-block when those rules are measured and ladder-checked. That pre-block close is not a full low-T ladder physics pass. This review keeps the full ladder on HOLD.

The pre-block also does not adopt `sinc` of production Im as the real-part card, does not widen `δ_μ` after the fact, and does not copy the electron `T0LimitTest` tolerance onto ion rows.

---

## 3. Separation from remaining physics tickets, remap, and SCR labels

| Item | Status | Separation from the full low-T ladder |
|------|--------|----------------------------------------|
| **Q-Fe1** | OPEN | `ζ` / `Δ` / occupancy remain parameters |
| **Q-Fe2** | OPEN | Mass-source ticket. Production mass stays `1836.15267343` |
| **Q-Fe3** | OPEN | Hodge `r_s=2.1169` is density only |
| **Q-N1** | OPEN | Continuum Parquet definition |
| **Q-WT1** | OPEN | WT diagnostic. Flooring is not Goldstone or Ward–Takahashi closure |
| **Q-EP1** | OPEN | Migdal, `K_ep=0`. Dual-ω recorded only. Electron and ion ω windows stay unmixed |
| Fixed-`ζ` remap | Held by the recorded numeric run | `μ_↑ ≠ μ_↓` at `ζ=0.05` on that map. Q-μ4 records two absolute windows |
| Grand-canonical `μ_↑ = μ_↓` / exchange-field | Distinct convention | Not the map used by the `T=0` numeric run. Q-Fe1 stays OPEN |
| Intersection SCR labels | Window membership only | Intersection does not promote Q-μ. Minority remapped exits remain `outside SCR control` |

Q-μ full-ladder HOLD stays independent of those OPEN tickets and of the intersection labels.

---

## 4. Residual, AUTH, and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| `open_questions.md` | Unedited |
| `physics_sc_claimed` | `false` |

This review does not open `src/` / `tests/` / CMake and does not edit `governance_lock.md`.

---

## 5. Fact / Inference / Proposal

**Fact.** This file records a Q-μ full low-T ladder boundary review. Status is `Q_MU_LADDER_REVIEW_HOLD`. Claim is `plausibility_only`. Q-μ1–Q-μ7 remain a recorded pre-block with `δ_μ=0.05` and `q=0` rejected first. The full low-T ladder remains HOLD. The recorded `T=0` in-grid numeric run evaluated seven extracted coordinates at `τ=0`. That run is not an `80→0` K precision / path audit. Q-Fe1–Q-Fe3, Q-N1, Q-WT1, and Q-EP1 remain OPEN. Grand-canonical `μ_↑ = μ_↓` / exchange-field remains distinct from the fixed-`ζ` remap. Intersection SCR labels do not promote Q-μ. Residuals stay unmerged. `"n/a"` strings stay strings. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. [`open_questions.md`](open_questions.md) was not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** A measured `ω≈μ` pre-block can keep the default ladder sample off the sharp `T→0` neighborhood without declaring a full low-T ladder physics pass. A `T=0` kernel evaluation of in-grid coordinates is a separate plausibility record.

**Proposal.** Keep the full low-T ladder on HOLD. Do not promote Q-μ1–Q-μ7 or the `T=0` numeric run to a full ladder pass. Do not close Q-Fe1–Q-Fe3, Q-N1, Q-WT1, or Q-EP1 from this review. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this review.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a full low-T ladder physics pass.
- Q-μ1–Q-μ7 pre-block passage is not a full `80→0` K ladder close.
- The `T=0` in-grid numeric run is not a full-ladder audit.
- Output claim remains `plausibility_only`.
- Q-Fe1–Q-Fe3, Q-N1, Q-WT1, and Q-EP1 remain OPEN.
- Grand-canonical `μ_↑ = μ_↓` / exchange-field is not closed by the fixed-`ζ` remap.
- Intersection SCR labels are not a Q-μ promotion.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
