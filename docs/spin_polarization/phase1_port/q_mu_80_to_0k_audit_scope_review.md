# Phase 1 port — Q-μ `80→0 K` precision / path audit scope review

**Status:** `Q_MU_80_TO_0K_SCOPE_REVIEW_HOLD`. Scope review of the unexecuted full `80→0` K low-T ladder precision / path audit after the M4 freeze. `claim: plausibility_only`. `allow_promote=0`. Q-μ remains HOLD as a full ladder. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`q_mu_full_low_t_ladder_audit_design_review.md`](q_mu_full_low_t_ladder_audit_design_review.md) · [`q_mu_full_low_t_ladder_boundary_review.md`](q_mu_full_low_t_ladder_boundary_review.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md) · [`kk_precision_ladder.md`](kk_precision_ladder.md) · [`m4_freeze_record.md`](m4_freeze_record.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md)  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `Q-MU-80-TO-0K-AUDIT-SCOPE-REVIEW-001` |
| Live item | Unexecuted `80→0` K full low-T ladder precision / path audit |
| Live owner | [`open_questions.md`](open_questions.md) §2. Left unedited |
| Prior boundary review | [`q_mu_full_low_t_ladder_boundary_review.md`](q_mu_full_low_t_ladder_boundary_review.md). `Q_MU_LADDER_REVIEW_HOLD` |
| Prior audit design review | [`q_mu_full_low_t_ladder_audit_design_review.md`](q_mu_full_low_t_ladder_audit_design_review.md). `Q_MU_LADDER_AUDIT_DESIGN_HOLD` |
| Prior freeze | [`m4_freeze_record.md`](m4_freeze_record.md) at `c3403ea567eb7e3534234a8ac0a069dd913180a2`. `M4_FREEZE_RECORDED` |
| `status` | `Q_MU_80_TO_0K_SCOPE_REVIEW_HOLD` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Q-μ full ladder | HOLD |
| Audit executed | No. This review does not run the `80→0` K audit |

This packet records the scope of a later, separately directed `80→0` K full low-T ladder precision / path audit after the M4 freeze record at `c3403ea567eb7e3534234a8ac0a069dd913180a2`. It names the mandatory pre-run controls that such an audit must hold. It does not execute that audit and does not promote Q-μ. Live Q-μ text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `c3403ea567eb7e3534234a8ac0a069dd913180a2` |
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
| T2 AUTH-K4 / K5 / K7 | Reviewed. Still OPEN. T2 remains OPEN |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Scope after the M4 freeze

[`m4_freeze_record.md`](m4_freeze_record.md) records the M4 non-promotion freeze at `c3403ea567eb7e3534234a8ac0a069dd913180a2`. That freeze confirms S5–S8 engineering holdings, Dual-Res reseal by hash / mode / mtime, and `physics_sc_claimed=false`. It leaves Q-μ HOLD as a full ladder. This scope review sits after that freeze. It does not convert M4 into a full-ladder close and does not reopen the freeze.

| In scope for a later directed audit | Out of scope for this review |
|-------------------------------------|------------------------------|
| Full `80 / 40 / 20 / 10 / 4 / 1 / 0` K precision / path audit on `electron_majority`, `electron_minority`, and `ion_fe` | Executing that audit now |
| Precision rungs, path tags, `t0_delta` baselines, and `ω≈μ` pre-block stamps on those rows | Treating pre-block rows as the completed audit |
| Re-establishment of path identity separately from pre-block passage | Repairing Stage 0 edge NaN to pass |
| Species-local windows and logged Q-μ5 overlap | Merging electron and ion windows |
| Explicit later declaration if a full-ladder pass is ever claimed | Lifting Q-μ HOLD from this packet |

[`open_questions.md`](open_questions.md) §2.4 records that Q-μ1–Q-μ7 close as a pre-block when those rules are measured and ladder-checked. That pre-block close is not a full low-T ladder physics pass. [`kk_precision_ladder.md`](kk_precision_ladder.md) §5 names the low-T order and the pre-block. A later audit, if directed, still has to follow that order without lifting the block in order to declare the ladder passed.

---

## 3. Holdings that remain outside the unexecuted audit

| Holding | Current record | Why this is not the `80→0` K audit |
|---------|----------------|-------------------------------------|
| Q-μ1–Q-μ7 pre-block | Measured and ladder-checked. `δ_μ=0.05`. `q=0` rejected first. Evaluation-point pre-block only | Engineering `ω≈μ` rule. Not a full precision / path audit |
| Ladder rows already recorded | `80 / 40 / 20 / 10 / 4 / 1 / 0` K on majority, minority, and `ion_fe`. Path tags and `τ` logged in [`q_mu_preblock_record.md`](q_mu_preblock_record.md) | Path-tag recording is a pre-block measurement |
| `T=0` `pole_only` | Q-μ7 uses the same `δ_μ=0.05` predicate | Same window at `T=0` is a pre-block rule |
| In-grid numeric run | `T=0`, `τ=0`, `γ=1` kernel evaluation of seven extracted coordinates | A `T=0` Lindhard evaluation is not an `80→0` K ladder audit |
| S6 CTest | `Phase1KkPrecisionLadder` checks the pre-block rules. `allow_promote=0` | CTest passage of the pre-block is not a full low-T ladder physics pass |
| Prior boundary review | `Q_MU_LADDER_REVIEW_HOLD` | Names why existing records are not a full pass. Does not execute the audit |
| Prior audit design review | `Q_MU_LADDER_AUDIT_DESIGN_HOLD` | Names remaining audit requirements. Does not execute the audit |
| M4 freeze | `M4_FREEZE_RECORDED` at `c3403ea567eb7e3534234a8ac0a069dd913180a2` | Non-promotion freeze. Not a full-ladder close |
| Gate 5 | Pre-block PASS. Full low-T ladder HOLD | Separation labeling, not a full-ladder promotion |

---

## 4. Mandatory pre-run audit controls

A later `80→0` K precision / path audit, if ever directed, must hold all of the following before any row is treated as audit evidence. Listing them here does not execute the audit and does not lift HOLD.

| Control | Must hold | Current holding |
|---------|-----------|-----------------|
| Per-species windows | Q-μ1 reduced predicate stays per species. Absolute `ω` and `μ` stay species-local. One absolute window does not cover electrons and ions. Q-μ4 keeps two absolute windows at `ζ=0.05` and one window at `ζ=0` | Held by the pre-block. A later audit must keep that split |
| Q-μ5 overlap logs | Ion `μ_i` and electron `μ_e` overlap is logged only. Per-species windows stay unmerged. Overlap log is not a merged window | Held. Default electron-to-ion map logs `q_mu_overlap_logged=0` |
| Grand-canonical vs fixed-`ζ` non-defaulting | Grand-canonical `μ_↑ = μ_↓` / exchange-field stays distinct from the fixed-`ζ` remap. The recorded numeric run used the fixed-`ζ` map `n_σ=n(1±ζ)/2`. A later audit must not default onto the grand-canonical map | Held. Q-Fe1 occupancy remains a caller input |
| No Stage 0 edge repair-to-pass | Do not repair the card edge NaN in order to pass. Do not adopt `sinc` of production Im as the real-part card. Do not widen `δ_μ` after the fact. Do not collapse edge singularity into one pass number | Held. [`open_questions.md`](open_questions.md) §2.3 |
| Separation from intersection SCR control labels | Intersection SCR labels are window membership only. Both species-local coordinates must satisfy `0 < q_bar_σ <= 0.25` and `0 <= omega_bar_σ <= 0.15`. Minority remapped exits `IG-EDGE-Q` / `IG-EDGE-W` / `IG-CORNER` remain `outside SCR control`. Intersection does not promote Q-μ | Held |
| Residual non-merging | Hedin Mix `r_mix_G` / `r_mix_D` / `r_schur` and Parquet algebraic `r_schur` / `r_parquet_axb` / `r_mix_G` stay on separate labels. `"n/a"` stays a string and is not numeric `0` | Held. This-run in-grid residuals remain `"n/a"` |

Further locks that a later audit must keep, already recorded by the prior design review:

- Reject `q=0` before `δ_μ`
- Electron tags `mixed` above `T=0` and `pole_only` at `T=0`. Ion tags `fd_only` above `T=0` and `pole_only` at `T=0`
- FP64 production match. Explicit Fp128 / Fp256 audit only. `allow_promote=0`. `fallback_flag=1` raises `PRECISION_HOLD` and is not fed into `G`
- Do not copy the electron `T0LimitTest` tolerance onto ion rows
- A full-ladder pass still requires a later directed declaration

---

## 5. Window, remap, edge, SCR, and residual holdings

| Item | Holding |
|------|---------|
| Per-species windows | Majority, minority, and `ion_fe` each use their own `E_F`. Reduced `γ=1` is the shared test. Absolute windows stay species-local |
| Q-μ5 overlap | Mapping the majority absolute default `ω` onto the ion reduced axis is logged. It does not merge electron and ion windows |
| Fixed-`ζ` remap | Current Phase 1 / numeric-run map. `n_σ=n(1±ζ)/2`. At `T=0`, `μ_↑ ≠ μ_↓` at `ζ=0.05` and `μ_↑ = μ_↓` at `ζ=0` |
| Grand-canonical `μ_↑ = μ_↓` / exchange-field | Distinct convention. Not the map used by the `T=0` numeric run. This review does not default the ladder onto that map |
| Stage 0 edge | Pre-block and a later full audit must not repair the card edge NaN in order to pass |
| Intersection SCR labels | Window membership only. Not a Q-μ promotion |
| Hedin Mix | Unmerged. `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"` |
| Parquet algebraic | Unmerged. `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |

---

## 6. Remaining holds

| ID / hold | Status |
|-----------|--------|
| Q-μ full ladder | HOLD. This review does not lift it |
| **Q-Fe1** | Document-only input convention. Live ledger unedited |
| **Q-Fe2** | Document-only confirmation. Live ledger unedited |
| **Q-Fe3** | Document-only confirmation. Live ledger unedited |
| **Q-WT1** | OPEN. WT diagnostic. Projection off |
| **Q-N1** | OPEN. Continuum Parquet definition |
| **Q-EP1** | OPEN. Migdal, `K_ep=0`. Dual-ω recorded only |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest. This review does not open AUTH-K3 |
| T2 | OPEN. This review does not open T2 |
| T3 | HELD / NON-APPROVED. This review does not open T3 |
| Residuals | Unmerged. `"n/a"` preserved |
| `open_questions.md` | Unedited |
| `governance_lock.md` | Unedited |
| `physics_sc_claimed` | `false`. This review does not raise it |
| `allow_promote` | `0` |
| Audit executed | No |

Live [`open_questions.md`](open_questions.md) still lists Q-Fe1–Q-Fe3, Q-N1, Q-WT1, and Q-EP1 as OPEN. Document-only Fe records do not close those live tickets.

This review does not open `src/` / `tests/` / CMake. Existing pre-block, S6, `T=0`, boundary, design-review, and M4 holdings were read only. No new ladder run was executed.

---

## 7. Fact / Inference / Proposal

**Fact.** This file records a Q-μ `80→0 K` precision / path audit scope review after the M4 freeze at `c3403ea567eb7e3534234a8ac0a069dd913180a2`. Status is `Q_MU_80_TO_0K_SCOPE_REVIEW_HOLD`. Claim is `plausibility_only`. `allow_promote=0`. Q-μ1–Q-μ7 remain a recorded pre-block with `δ_μ=0.05` and `q=0` rejected first. The full low-T ladder remains HOLD. The recorded `T=0` in-grid numeric run evaluated seven extracted coordinates at `τ=0`. S6 CTest checks the pre-block rules with `allow_promote=0`. The prior boundary review and audit design review named why those holdings are not a separate `80→0` K audit and what such an audit must still establish. The M4 freeze confirmed non-promotion and left Q-μ HOLD. This review names the unexecuted audit scope and the mandatory pre-run controls: per-species windows, Q-μ5 overlap logs, grand-canonical versus fixed-`ζ` non-defaulting, no Stage 0 edge repair-to-pass, separation from intersection SCR control labels, and residual non-merging with `"n/a"` preserved. The audit was not executed. Q-Fe1–Q-Fe3 remain document-only records with ledgers unedited. Q-WT1, Q-N1, and Q-EP1 remain OPEN. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. Residuals stay unmerged. `"n/a"` strings stay strings. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** After M4, the remaining full-ladder question is scope and pre-run control, not a missing pre-block measurement. Naming those controls keeps the freeze, the pre-block, the `T=0` numeric run, and S6 CTest from being reused as the unexecuted `80→0` K audit.

**Proposal.** Keep the full low-T ladder on HOLD. Do not execute or fabricate the `80→0` K audit from this review. Do not lift Q-μ HOLD. Do not promote Q-μ1–Q-μ7, the `T=0` numeric run, S6 CTest, the prior Q-μ reviews, or the M4 freeze to a full ladder pass. Do not default the ladder onto grand-canonical `μ_↑ = μ_↓`. Do not repair the Stage 0 edge to pass. Do not treat intersection SCR labels as a Q-μ promotion. Do not merge residuals or convert `"n/a"` to numeric `0`. Do not open AUTH-K3, T2, or T3. Do not raise `physics_sc_claimed`. Do not close Q-WT1, Q-N1, or Q-EP1 from this review. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this review.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a full low-T ladder physics pass.
- This review does not execute the `80→0` K audit.
- This review does not lift Q-μ HOLD.
- This review does not open AUTH-K3, T2, or T3.
- This review does not raise `physics_sc_claimed`.
- Q-μ1–Q-μ7 pre-block passage is not a full `80→0` K ladder close.
- The `T=0` in-grid numeric run is not a full-ladder audit.
- S6 CTest passage is not a full-ladder promotion.
- The prior Q-μ boundary review and audit design review did not execute the audit.
- The M4 freeze record is not a full-ladder close.
- Grand-canonical `μ_↑ = μ_↓` / exchange-field is not the default map.
- Stage 0 edge NaN is not repaired to pass.
- Intersection SCR labels are not a Q-μ promotion.
- Output claim remains `plausibility_only`.
- `allow_promote=0`.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Q-WT1, Q-N1, and Q-EP1 remain OPEN.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
