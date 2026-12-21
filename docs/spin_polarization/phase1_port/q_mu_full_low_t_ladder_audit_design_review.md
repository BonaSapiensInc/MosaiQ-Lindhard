# Phase 1 port — Q-μ full `80→0 K` low-T ladder audit and design review

**Status:** `Q_MU_LADDER_AUDIT_DESIGN_HOLD`. Audit and design review of a separate `80→0` K precision / path ladder versus the Q-μ1–Q-μ7 pre-block. `claim: plausibility_only`. Q-μ remains HOLD as a full ladder. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`q_mu_full_low_t_ladder_boundary_review.md`](q_mu_full_low_t_ladder_boundary_review.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md) · [`kk_precision_ladder.md`](kk_precision_ladder.md) · [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md)  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `Q-MU-FULL-LOW-T-LADDER-AUDIT-DESIGN-REVIEW-001` |
| Live item | Q-μ full `80→0` K low-T ladder versus pre-block |
| Live owner | [`open_questions.md`](open_questions.md) §2. Left unedited |
| Prior boundary review | [`q_mu_full_low_t_ladder_boundary_review.md`](q_mu_full_low_t_ladder_boundary_review.md). `Q_MU_LADDER_REVIEW_HOLD` |
| `status` | `Q_MU_LADDER_AUDIT_DESIGN_HOLD` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-μ full ladder | HOLD |
| Audit executed | No. This review does not run the `80→0` K audit |

This packet records what a separate `80→0` K precision / path audit must establish beyond the Q-μ1–Q-μ7 pre-block, the `T=0` in-grid numeric run, and S6 CTest. It does not execute that audit and does not promote Q-μ. Live Q-μ text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `13eeea5f2c9d6cb8028859ea4d430e7866e4a4b7` |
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

## 2. What already exists and why it is not the full audit

| Holding | Current record | Why this is not a full `80→0` K audit |
|---------|----------------|----------------------------------------|
| Q-μ1–Q-μ7 pre-block | Measured and ladder-checked. `δ_μ=0.05`. `q=0` rejected first. Evaluation-point pre-block only | The pre-block is an engineering `ω≈μ` rule. It is not a full precision / path audit |
| Ladder rows already recorded | `80 / 40 / 20 / 10 / 4 / 1 / 0` K on majority, minority, and `ion_fe`. Path tags and `τ` logged | Recording path tags is a pre-block measurement, not a declared full-ladder physics pass |
| `T=0` `pole_only` | Q-μ7 uses the same `δ_μ=0.05` predicate | Same window at `T=0` is a pre-block rule |
| In-grid numeric run | `T=0`, `τ=0`, `γ=1` kernel evaluation of seven extracted coordinates | A `T=0` Lindhard evaluation is not an `80→0` K ladder audit |
| S6 CTest | `Phase1KkPrecisionLadder` checks the pre-block rules. `allow_promote=0` | CTest passage of the pre-block is not a full low-T ladder physics pass |
| `fp_slope_128_256` | Historical M2 ratio. Grok log-of-ratio recorded separately | A slope baseline is not a full-ladder close. Ion `t0_delta` tolerance is not planted from the electron `T0LimitTest` |
| Stage 0 edge | Pre-block does not repair the card edge NaN | A full audit must not collapse edge singularity into one pass number |
| Gate 5 | Pre-block PASS. Full low-T ladder HOLD | Gate 5 PASS is separation labeling, not a full-ladder promotion |

[`open_questions.md`](open_questions.md) §2.4 records that Q-μ1–Q-μ7 are closed as a pre-block when those rules are measured and ladder-checked. That pre-block close is not a full low-T ladder physics pass. This review keeps the full ladder on HOLD.

---

## 3. What a separate `80→0 K` precision / path audit must establish

A later full-ladder audit, if ever directed, would still have to establish all of the following. Listing them here does not execute the audit and does not lift HOLD.

| Requirement | Must establish | Current holding |
|-------------|----------------|-----------------|
| Separate audit, not pre-block reuse | A directed `80 / 40 / 20 / 10 / 4 / 1 / 0` K precision / path audit on majority, minority, and `ion_fe` | Pre-block rows exist. They are not that audit |
| Per-species windows | Q-μ1 reduced predicate stays per species. Absolute `ω` and `μ` stay species-local. One absolute window does not cover electrons and ions | Held by the pre-block. A full audit must keep that split |
| Q-μ4 windows | Two absolute windows at `ζ=0.05`. One window at `ζ=0` | Held. Occupancy remains a Q-Fe1 caller input |
| Q-μ5 overlap logs | Ion `μ_i` and electron `μ_e` overlap is logged only. Per-species windows stay unmerged | Held. Overlap log is not a merged window |
| `q=0` first | Reject `q=0` before `δ_μ` | Held |
| Path tags | Electron `mixed` above `T=0` and `pole_only` at `T=0`. Ion `fd_only` above `T=0` and `pole_only` at `T=0`. Stage 0 does not treat excised and legacy paths as identical | Recorded on the pre-block ladder. A full audit must re-establish path identity separately from pre-block passage |
| Precision rungs | FP64 production match. Explicit Fp128 / Fp256 audit only. `allow_promote=0`. `fallback_flag=1` raises `PRECISION_HOLD` and is not fed into `G` | S6 holds these locks. A full audit must not auto-promote |
| Ion tolerance | Do not copy the electron `T0LimitTest` tolerance onto ion rows | Held |
| Stage 0 edge | Do not repair the card edge NaN to pass. Do not adopt `sinc` of production Im as the real-part card. Do not widen `δ_μ` after the fact | Held |
| Grand-canonical non-defaulting | Grand-canonical `μ_↑ = μ_↓` / exchange-field stays distinct from the fixed-`ζ` remap. The recorded numeric run used the fixed-`ζ` map | Held. A full audit must not default onto the grand-canonical map |
| SCR separation | Intersection SCR labels are window membership only. Minority remapped exits stay `outside SCR control` | Held. Intersection does not promote Q-μ |
| Explicit later declaration | A full-ladder pass requires a later directed declaration. Pre-block, `T=0` numeric run, and S6 CTest do not meet that condition | Not recorded. Full ladder remains HOLD |

The pre-block, the `T=0` numeric run, and S6 CTest do not satisfy these requirements.

---

## 4. Per-species windows, remap, Stage 0 edge, and SCR labels

| Item | Holding |
|------|---------|
| Per-species windows | Majority, minority, and `ion_fe` each use their own `E_F`. Reduced `γ=1` is the shared test. Absolute windows stay species-local |
| Q-μ5 overlap | Mapping the majority absolute default `ω` onto the ion reduced axis is logged. It does not merge electron and ion windows |
| Fixed-`ζ` remap | Current Phase 1 / numeric-run map. `n_σ=n(1±ζ)/2`. At `T=0`, `μ_↑ ≠ μ_↓` at `ζ=0.05` and `μ_↑ = μ_↓` at `ζ=0` |
| Grand-canonical `μ_↑ = μ_↓` / exchange-field | Distinct convention. Not the map used by the `T=0` numeric run. This review does not default the ladder onto that map |
| Stage 0 edge | Pre-block and a later full audit must not repair the card edge NaN in order to pass |
| Intersection SCR labels | Both species-local coordinates must satisfy `0 < q_bar_σ <= 0.25` and `0 <= omega_bar_σ <= 0.15`. That label is Moriya-window membership, not a Q-μ promotion |

---

## 5. Remaining holds

| ID / hold | Status |
|-----------|--------|
| Q-μ full ladder | HOLD. This review does not lift it |
| **Q-Fe1** | Document-only input convention. Live ledger unedited |
| **Q-Fe2** | Document-only confirmation. Live ledger unedited |
| **Q-Fe3** | Document-only confirmation. Live ledger unedited |
| **Q-WT1** | OPEN. WT diagnostic. Projection off |
| **Q-N1** | OPEN. Continuum Parquet definition |
| **Q-EP1** | OPEN. Migdal, `K_ep=0`. Dual-ω recorded only |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| Residuals | Unmerged. Hedin `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Parquet `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. This-run in-grid residuals remain `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| `open_questions.md` | Unedited |
| `governance_lock.md` | Unedited |
| `physics_sc_claimed` | `false` |

Live [`open_questions.md`](open_questions.md) still lists Q-Fe1–Q-Fe3, Q-N1, Q-WT1, and Q-EP1 as OPEN. Document-only Fe records do not close those live tickets.

This review does not open `src/` / `tests/` / CMake. Existing pre-block, S6, and `T=0` holdings were read only. No new ladder run was executed.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records a Q-μ full `80→0 K` low-T ladder audit and design review. Status is `Q_MU_LADDER_AUDIT_DESIGN_HOLD`. Claim is `plausibility_only`. Q-μ1–Q-μ7 remain a recorded pre-block with `δ_μ=0.05` and `q=0` rejected first. The full low-T ladder remains HOLD. The recorded `T=0` in-grid numeric run evaluated seven extracted coordinates at `τ=0`. S6 CTest checks the pre-block rules with `allow_promote=0`. Those holdings are not a separate `80→0` K precision / path audit. This review names what such an audit must still establish: per-species windows, Q-μ4 / Q-μ5 holdings, path tags, explicit-rung precision with no auto-promote, no ion tolerance copy, no Stage 0 edge repair-to-pass, grand-canonical non-defaulting, and separation from intersection SCR labels. The audit was not executed. Q-Fe1–Q-Fe3 remain document-only records with ledgers unedited. Q-WT1, Q-N1, and Q-EP1 remain OPEN. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. Residuals stay unmerged. `"n/a"` strings stay strings. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** A measured `ω≈μ` pre-block, a `T=0` kernel evaluation, and S6 CTest can keep the default sample off the sharp `T→0` neighborhood without declaring a full low-T ladder physics pass. Naming the remaining audit requirements keeps those engineering records from being reused as the `80→0` K audit.

**Proposal.** Keep the full low-T ladder on HOLD. Do not execute or fabricate the `80→0` K audit from this review. Do not promote Q-μ1–Q-μ7, the `T=0` numeric run, or S6 CTest to a full ladder pass. Do not default the ladder onto grand-canonical `μ_↑ = μ_↓`. Do not repair the Stage 0 edge to pass. Do not close Q-WT1, Q-N1, or Q-EP1 from this review. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this review.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a full low-T ladder physics pass.
- Q-μ1–Q-μ7 pre-block passage is not a full `80→0` K ladder close.
- The `T=0` in-grid numeric run is not a full-ladder audit.
- S6 CTest passage is not a full-ladder promotion.
- This review did not execute the `80→0` K audit.
- Grand-canonical `μ_↑ = μ_↓` / exchange-field is not the default map.
- Stage 0 edge NaN is not repaired to pass.
- Intersection SCR labels are not a Q-μ promotion.
- Output claim remains `plausibility_only`.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Q-WT1, Q-N1, and Q-EP1 remain OPEN.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
