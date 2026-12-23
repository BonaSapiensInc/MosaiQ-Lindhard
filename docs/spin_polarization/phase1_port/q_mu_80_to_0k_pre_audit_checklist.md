# Phase 1 port — Q-μ `80→0 K` pre-audit checklist

**Status:** `Q_MU_80_TO_0K_PRE_AUDIT_CHECKLIST`. User-approved pre-audit checklist before any Q-μ `80→0` K audit execution. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD as a full ladder. Not audit execution. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md) · [`q_mu_full_low_t_ladder_audit_design_review.md`](q_mu_full_low_t_ladder_audit_design_review.md) · [`q_mu_full_low_t_ladder_boundary_review.md`](q_mu_full_low_t_ladder_boundary_review.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md) · [`kk_precision_ladder.md`](kk_precision_ladder.md) · [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md) · [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md) · [`kim_moriya_intersection_control_grid_convention.md`](kim_moriya_intersection_control_grid_convention.md) · [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md)  
**Authored:** 2026-12-23

---

## 0. Checklist header

| Field | Value |
|-------|-------|
| `checklist_id` | `Q-MU-80-TO-0K-PRE-AUDIT-CHECKLIST-001` |
| Live item | Unexecuted `80→0` K full low-T ladder precision / path audit |
| Live owner | [`open_questions.md`](open_questions.md) §2. Left unedited |
| Prior scope review | [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md). `Q_MU_80_TO_0K_SCOPE_REVIEW_HOLD`. `allow_promote=0` |
| Prior audit design review | [`q_mu_full_low_t_ladder_audit_design_review.md`](q_mu_full_low_t_ladder_audit_design_review.md). `Q_MU_LADDER_AUDIT_DESIGN_HOLD` |
| Prior Q-WT1 / Q-N1 / Q-EP1 spec | [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md). `Q_WT1_N1_EP1_DOC_SPEC_DRAFT` |
| `status` | `Q_MU_80_TO_0K_PRE_AUDIT_CHECKLIST` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Q-μ full ladder | HOLD |
| Audit executed | No. This checklist does not run the `80→0` K audit |

This packet records the user-approved pre-audit checklist that must hold before any later, separately directed Q-μ `80→0` K audit execution. Live Q-μ text stays owned by [`open_questions.md`](open_questions.md). This checklist does not edit that ledger or [`governance_lock.md`](governance_lock.md). Listing the required inputs, logs, and prohibitions does not execute the audit and does not lift HOLD.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this checklist | `20a99b4424a640c281fba6b671252d4e44cb0ca5` |
| Base anchor | `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Prior lock observation of Keldysh HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Local observed Keldysh `origin/main` / HEAD | `5861f7e713d7f07bd645f721f92862c835d413e7` |
| Keldysh dirty porcelain | **46** observed. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` still present. Read-only. Not reverted, cleaned, or overwritten |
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
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | OPEN. Unapproved |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None. This step does not push |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res. Dual-Res verification for this checklist is hash and stat only. Paths in this document are repository-relative.

---

## 2. Holdings that remain outside the unexecuted audit

| Holding | Current record | Why this is not a pass of the `80→0` K audit |
|---------|----------------|-----------------------------------------------|
| Q-μ1–Q-μ7 pre-block | Measured and ladder-checked. `δ_μ=0.05`. `q=0` rejected first | Engineering `ω≈μ` rule. Not a full precision / path audit |
| Ladder rows already recorded | `80 / 40 / 20 / 10 / 4 / 1 / 0` K on majority, minority, and `ion_fe` | Path-tag recording is a pre-block measurement |
| `T=0` in-grid numeric run | Seven extracted coordinates at `τ=0`, `γ=1` | A `T=0` Lindhard evaluation is not an `80→0` K ladder audit |
| S6 CTest | `Phase1KkPrecisionLadder` checks the pre-block rules. `allow_promote=0` | CTest passage of the pre-block is not a full-ladder physics pass |
| Prior Q-μ reviews | Boundary, design, and `80→0` K scope reviews remain HOLD records | Naming remaining audit requirements is not executing the audit |
| This checklist | `Q_MU_80_TO_0K_PRE_AUDIT_CHECKLIST` | Pre-audit inputs, logs, and prohibitions only |

A later audit, if ever directed, still requires a separate execution directive. This checklist is not that directive.

---

## 3. Mandatory inputs before any `80→0` K audit execution

All of the following must be named and held before any later audit row is treated as evidence. Listing them here does not execute the audit.

### 3.1 Baseline and kernel

| Input | Required holding | Fail if |
|-------|------------------|---------|
| Branch / baseline | `feat/lindhard-phase1-port`. Base anchor `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` | Audit is run from a different baseline without a named directive |
| Build flag | `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` remains the default | Default is flipped as an audit precondition |
| Kernel signature | Four-argument `evaluate_lindhard(q, omega, tau, gamma)` unchanged | Signature widening or public-header rewrite |
| Public bridge | `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` unchanged | Direct CMake header linking or Keldysh `src/` injection |
| Promotion lock | `allow_promote=0` | Auto-promote or `allow_promote` change from this checklist |

### 3.2 Mass and window separation

| Input | Required holding | Fail if |
|-------|------------------|---------|
| Production mass | `production_ion_mass_ratio=1836.15267343` | Production path inherits Fe mass |
| Phase 1 Fe mass | `M_Fe/m_e = 55.845 × 1836.15267343` lives only in the Phase 1 context | Fe context uses hydrogen `1836` as `M_Fe`, or production uses Fe mass |
| Mass non-mixing | Production `1836.15267343` and Phase 1 Fe mass stay separate sources | Either source is copied onto the other path |
| Electron / ion windows | Electron ω and ion ω windows stay unmixed. One absolute window does not cover both species | Electron `ω` mapped onto the ion reduced axis is treated as an ion dual-ω evaluation or as a merged Q-μ window |
| Dual-ω scale | `√(m_e/M_Fe)=0.00312286677907097~3×10^{-3}` remains recorded only | Dual-ω scale is treated as Q-EP1 close or as the Q-μ audit |

### 3.3 Species, seed, and SCR inputs

| Input | Required holding | Fail if |
|-------|------------------|---------|
| Q-Fe1 `ζ` | Caller input. Not planted from a measured Fe moment | `ζ` is defaulted or invented for the audit |
| Q-Fe1 `Δ` | Caller exchange-splitting input. Distinct from grand-canonical `μ_↑ = μ_↓` | `Δ` is defaulted onto the grand-canonical map |
| Q-Fe1 occupancy | Caller input. Fixed-`ζ` remap `n_σ=n(1±ζ)/2` remains the recorded Phase 1 map | Occupancy is auto-filled or treated as AUTH-K5 `spin_polarized` / KBE `n_spin` |
| Per-species windows | Majority, minority, and `ion_fe` each use their own `E_F`. Q-μ1 reduced predicate stays per species. Q-μ4 keeps two absolute windows at `ζ=0.05` and one window at `ζ=0` | One absolute window is applied to electrons and ions |
| Intersection SCR control grid | Both species-local coordinates must satisfy `0 < q_bar_σ <= 0.25` and `0 <= omega_bar_σ <= 0.15`, after `|ζ| <= 0.2` | One-species membership, or an out-of-window exit, is labeled SCR-controlled |
| Minority remapped exits | `IG-EDGE-Q` / `IG-EDGE-W` / `IG-CORNER` remain `outside SCR control` | Those exits are relabeled as SCR-controlled or as a Q-μ promotion |

### 3.4 Precision path

| Input | Required holding | Fail if |
|-------|------------------|---------|
| Production default | FP64 = IEEE binary64 = `double` | High-precision rung is silently substituted for production |
| Audit rungs | binary128 / Fp128 and binary256 / Fp256 only on an explicit audit request | FP64 failure auto-reruns in Fp128 or Fp256 |
| `allow_promote` | `0`. Auto-promote forbidden | A later rung is promoted into production `G` |
| `fallback_flag` | `fallback_flag=1` raises `PRECISION_HOLD` and is not fed into `G` | Fallback is treated as audit pass |
| Ion tolerance | Do not copy the electron `T0LimitTest` tolerance onto ion rows | Ion rows reuse the electron tolerance |

---

## 4. Mandatory logs and evidence

A later audit, if executed under a separate directive, must record the following. This checklist names the logs. It does not produce new audit rows.

| Log / evidence | Required record | Non-pass if |
|----------------|-----------------|-------------|
| Q-μ5 overlap | Ion `μ_i` and electron `μ_e` overlap on the absolute axis is logged only. Default electron-to-ion map logs `q_mu_overlap_logged=0` unless a later directed row records otherwise | Overlap log is treated as a merged window, as dual-ω, or as Q-EP1 close |
| `q=0` reject | Reject `q=0` first, before `q_floor` and before `δ_μ` | Kernel is evaluated at `q=0`, or floor / pre-block is applied first |
| `q_floor` | Stage 0 `q_floor=1.0e-4` after rejection | `q_floor` is treated as the continuum WT `q→0` relation or as Q-WT1 close |
| `ω≈μ` pre-block | Evaluation-point pre-block with `δ_μ=0.05` | Pre-block passage is treated as the full-ladder audit |
| Boundary / rejection history | Preserve the reject order, Stage 0 `q=0` ban, and no post-hoc widening of `δ_μ` | Edge NaN is repaired to pass, or `δ_μ` is widened after the fact |
| Residual snapshot | Hedin Mix and Parquet algebraic residuals stay unmerged. This-run in-grid residuals remain `"n/a"` | Residuals are merged, or `"n/a"` is rewritten as numeric `0` |
| Ledger snapshot | Live Q-μ text remains owned by [`open_questions.md`](open_questions.md). This checklist does not edit it | Live ledger is rewritten from this checklist |
| Keldysh integrity | Read-only. Observed dirty porcelain **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` preserved | Keldysh is written, reverted, or cleaned |
| Dual-Res integrity | sha256 `a72071c7…8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. `dualres_reads=0`. `lindhard_jellium_dual_used=0` | Dual-Res bytes are read as a physics payload, or jellium is treated as Dual-Res |

Recorded residual holdings that a later audit snapshot must keep unmerged:

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"` |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |

---

## 5. Prohibitions

The following are forbidden before, during, and after any later audit that uses this checklist, unless a later explicit directive names the change.

| Prohibition | Forbidden action |
|-------------|------------------|
| Substitute pass | Do not treat pre-block passage, the `T=0` numeric run, S6 CTest, prior Q-μ reviews, the M4 freeze, or this checklist as a full `80→0` K audit pass |
| Auto-promote | Do not set `allow_promote` away from `0`. Do not auto-promote FP64 onto binary128 / binary256, or audit rungs into production |
| Occupancy defaulting | Do not default the ladder onto grand-canonical `μ_↑ = μ_↓` / exchange-field. Do not auto-default fixed-`ζ` occupancy |
| Stage 0 edge | Do not repair the Stage 0 `q=0` / card-edge NaN in order to pass. Do not adopt `sinc` of production Im as the real-part card |
| SCR relabel | Do not relabel out-of-window points or minority remapped exits as SCR-controlled. Intersection labels remain window membership only |
| Residual merge | Do not merge Hedin Mix and Parquet algebraic residuals. Do not convert `"n/a"` to numeric `0` |
| Cross-gate lift | Do not lift AUTH-K3, T2, T3, Q-WT1, Q-N1, or Q-EP1 from this checklist or from a later Q-μ audit that has not separately closed those tickets |
| External writes | Do not write, revert, or clean Keldysh. Do not read Dual-Res as a physics payload. Dual-Res remains hash / stat only |

---

## 6. Remaining holds

| ID / hold | Status |
|-----------|--------|
| Q-μ full `80→0` K ladder | HOLD. This checklist does not lift it |
| `allow_promote` | `0`. This checklist does not change it |
| **Q-Fe1–Q-Fe3** | Document-only records. Live ledger unedited |
| **Q-WT1** | OPEN. WT diagnostic. Projection off |
| **Q-N1** | OPEN. Continuum Parquet definition unsettled |
| **Q-EP1** | OPEN. `K_ep=0`. Dual-ω recorded only |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | OPEN. Unapproved |
| T3 | `HELD` / `NON-APPROVED` / OPEN |
| Residuals | Unmerged. `"n/a"` preserved |
| `open_questions.md` | Unedited |
| `governance_lock.md` | Unedited |
| `physics_sc_claimed` | `false`. This checklist does not raise it |
| Audit executed | No |

This checklist does not open `src/` / `tests/` / CMake.

---

## 7. Fact / Inference / Proposal

**Fact.** This file records a Q-μ `80→0 K` pre-audit checklist. Status is `Q_MU_80_TO_0K_PRE_AUDIT_CHECKLIST`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The checklist sits after the Q-WT1 / Q-N1 / Q-EP1 verification spec draft at `20a99b4424a640c281fba6b671252d4e44cb0ca5`. Mandatory inputs name the branch and base anchor, `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF`, unchanged four-argument `evaluate_lindhard`, production / Fe mass and electron / ion window non-mixing, Q-Fe1 caller `ζ` / `Δ` / occupancy, per-species windows, the intersection SCR control grid, FP64 default versus explicit binary128 / binary256 audit rungs, and `allow_promote=0`. Mandatory logs name Q-μ5 overlap as logged only, `q=0` reject first, `q_floor=1.0e-4`, `ω≈μ` pre-block `δ_μ=0.05`, unmerged residuals with `"n/a"` preserved, Keldysh read-only dirty porcelain **46** with prior lock observation **49**, and Dual-Res sealed `0o444` with `dualres_reads=0` and `lindhard_jellium_dual_used=0`. The `80→0` K audit was not executed. Q-μ remains HOLD. AUTH-K3 remains deferred. T2 remains OPEN and unapproved. T3 remains `HELD` / `NON-APPROVED`. Q-WT1, Q-N1, and Q-EP1 remain OPEN. Q-Fe1–Q-Fe3 remain document-only records. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. This checklist does not open `src/` / `tests/` / CMake. No push.

**Inference.** A user-approved pre-audit checklist keeps the later audit from starting on defaulted inputs, from reusing the pre-block as a pass, and from lifting neighboring gates. Recording dirty **46** alongside prior **49** keeps Keldysh integrity tied to the observed read-only tree rather than a cleaned tree.

**Proposal.** Keep the full low-T ladder on HOLD. Do not execute or fabricate the `80→0` K audit from this checklist. Do not change `allow_promote=0`. Do not promote the pre-block, `T=0` numeric run, S6 CTest, or prior Q-μ reviews to a full ladder pass. Do not default occupancy onto grand-canonical `μ_↑ = μ_↓`. Do not repair the Stage 0 edge to pass. Do not relabel out-of-window SCR points. Do not merge residuals or convert `"n/a"` to numeric `0`. Do not lift AUTH-K3, T2, T3, Q-WT1, Q-N1, or Q-EP1. Do not raise `physics_sc_claimed`. Do not read Dual-Res. Do not repair Keldysh. Do not edit `open_questions.md` or `governance_lock.md`. Do not push this branch from this checklist.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not execute the `80→0` K audit.
- Does not lift Q-μ HOLD.
- Does not change `allow_promote=0`.
- Does not lift T2 or T3.
- Does not lift AUTH-K3.
- Does not raise `physics_sc_claimed`.
- Pre-block passage, the `T=0` numeric run, S6 CTest, and prior Q-μ reviews are not a full-ladder close.
- Q-μ5 overlap is logged only. It is not dual-ω and not Q-EP1 close.
- Grand-canonical `μ_↑ = μ_↓` is not the default map.
- Stage 0 `q=0` edge is not repaired to pass.
- Out-of-window SCR points are not relabeled as SCR-controlled.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Q-WT1, Q-N1, and Q-EP1 remain OPEN.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
- This checklist does not push this branch.
