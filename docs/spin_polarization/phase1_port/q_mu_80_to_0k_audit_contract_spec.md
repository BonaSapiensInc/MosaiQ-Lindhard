# Phase 1 port — Q-μ `80→0 K` audit-execution contract and report spec

**Status:** `Q_MU_80_TO_0K_AUDIT_CONTRACT_SPEC`. Unexecuted audit-execution contract and report schema for the Q-μ `80→0` K full low-T ladder. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD as a full ladder. Not audit execution. Not a CTest / numeric sweep. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md) · [`q_mu_80_to_0k_pre_audit_checklist.md`](q_mu_80_to_0k_pre_audit_checklist.md) · [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md) · [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md) · [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md) · [`q_ep1_migdal_dual_omega_scope_note.md`](q_ep1_migdal_dual_omega_scope_note.md) · [`kk_precision_ladder.md`](kk_precision_ladder.md)  
**Track:** `Q-μ`  
**Authored:** 2026-12-23  
**Baseline HEAD (parent / pre-commit):** `8fc4c474fcd269d8e54fb09f6efa790ea9ecb233`

---

## 0. Spec header

| Field | Value |
|-------|-------|
| `spec_id` | `Q-MU-80-TO-0K-AUDIT-CONTRACT-SPEC-001` |
| Live item | Unexecuted `80→0` K full low-T ladder precision / path audit |
| Live owner | [`open_questions.md`](open_questions.md) §2. Left unedited by this spec |
| Prior scope review | [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md). `Q_MU_80_TO_0K_SCOPE_REVIEW_HOLD` |
| Prior pre-audit checklist | [`q_mu_80_to_0k_pre_audit_checklist.md`](q_mu_80_to_0k_pre_audit_checklist.md). `Q_MU_80_TO_0K_PRE_AUDIT_CHECKLIST` |
| Prior CS-RG schema | [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md). `CS_RG_THREE_SECTOR_FLOW_SCHEMA` |
| Prior Q-N1 scope | [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md). Live Q-N1 remains OPEN |
| Prior Q-WT1 scope | [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md). Live Q-WT1 remains OPEN |
| Prior Q-EP1 scope | [`q_ep1_migdal_dual_omega_scope_note.md`](q_ep1_migdal_dual_omega_scope_note.md) at `8fc4c474fcd269d8e54fb09f6efa790ea9ecb233`. Live Q-EP1 remains OPEN |
| `status` | `Q_MU_80_TO_0K_AUDIT_CONTRACT_SPEC` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Q-μ full ladder | HOLD |
| Audit executed | No. This spec does not run the `80→0` K audit, CTest, or numeric sweeps |
| Report outputs | None. This spec names the later report schema only |

This packet records the unexecuted Q-μ `80→0` K audit-execution contract and report spec after the Q-EP1 Migdal and dual-omega scope note at `8fc4c474fcd269d8e54fb09f6efa790ea9ecb233`. It names mandatory input ordering, precision-rung metadata, Q-μ5 overlap logging, fail-closed stop conditions, and a later report schema. It does not execute the audit and does not lift HOLD. Live Q-μ text stays owned by [`open_questions.md`](open_questions.md). This spec does not edit that ledger or [`governance_lock.md`](governance_lock.md). [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md), [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md), [`auth_k5_standalone_decision_note.md`](auth_k5_standalone_decision_note.md), [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md), [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md), and [`q_ep1_migdal_dual_omega_scope_note.md`](q_ep1_migdal_dual_omega_scope_note.md) are left intact.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard parent / pre-commit HEAD | `8fc4c474fcd269d8e54fb09f6efa790ea9ecb233` |
| Base anchor | `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Prior lock observation of Keldysh HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Local observed Keldysh `origin/main` / HEAD | `5861f7e713d7f07bd645f721f92862c835d413e7` |
| Keldysh dirty porcelain | **46** observed. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` still present. Read-only. Not ingested, written, reverted, or cleaned |
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime | `0o444`, `2026-11-18 23:03:58 KST` |
| `dualres_reads` | `0` |
| `lindhard_jellium_dual_used` | `0` |
| `physics_sc_claimed` | `false` |
| `allow_promote` | `0` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res. Dual-Res verification for this spec is hash and stat only. Paths in this document are repository-relative.

---

## 2. Audit execution contract (unexecuted)

A later `80→0` K precision / path audit, if ever directed, must hold this contract before any row is treated as audit evidence. Listing the contract here does not execute the audit, CTest, or numeric sweeps.

### 2.1 Mandatory input ordering

| Order | Holding | Required rule | Fail if |
|-------|---------|---------------|---------|
| 1 | `q_zero_reject_first` | `true`. Reject `q=0` first | Kernel is evaluated at `q=0`, or a later control is applied first |
| 2 | `q_floor` | Stage 0 `q_floor=1.0e-4`, applied after rejection | Floor is applied before the `q=0` reject, or `q_floor` is treated as the continuum WT `q→0` relation |
| 3 | `omega_near_mu_delta` | `0.05`. Evaluation-point pre-block after reject and floor | Pre-block is applied first, or pre-block passage is treated as the full-ladder audit |
| 4 | Ladder order | `80 / 40 / 20 / 10 / 4 / 1 / 0` K on `electron_majority`, `electron_minority`, and `ion_fe` | A missing rung is filled by interpolation, or ion rows reuse the electron `T0LimitTest` tolerance |

The ordered sequence is `q_zero_reject_first=true` → `q_floor=1.0e-4` → `omega_near_mu_delta=0.05` pre-block. Later items do not replace earlier ones.

### 2.2 Precision metadata

| Field | Required holding | Fail if |
|-------|------------------|---------|
| Production default | FP64 = IEEE binary64 = `double` | High-precision rung is silently substituted for production |
| Audit rungs | `binary128` / Fp128 and `binary256` / Fp256 only on an explicit audit request | FP64 failure auto-reruns in `binary128` or `binary256` |
| Rung metadata | Later report records `rung_request`, `path_tag`, `fallback_flag`, and `PRECISION_HOLD` separately | Rung metadata is omitted or collapsed into one pass number |
| `allow_promote` | `0`. Auto-promote forbidden | A later rung is promoted into production `G` |
| `fallback_flag` | `fallback_flag=1` raises `PRECISION_HOLD` and is not fed into `G` | Fallback is treated as audit pass |

### 2.3 Separate Q-μ5 overlap logging

| Field | Required holding | Fail if |
|-------|------------------|---------|
| Per-species windows | Majority, minority, and `ion_fe` each use their own `E_F`. Absolute windows stay species-local | One absolute window covers electrons and ions |
| Q-μ5 overlap | Ion `μ_i` and electron `μ_e` overlap on the absolute axis is logged only. Default electron-to-ion map logs `q_mu_overlap_logged=0` unless a later directed row records otherwise | Overlap log is treated as a merged window, as dual-ω, or as Q-EP1 close |
| Window tags | `freq_window_tag=electron_migdal` vs `ion_phonon_dual_omega` stay unmixed | Electron Migdal and ion/phonon dual-ω windows are mixed, or collapsed onto a single `ℓ` |

Held neighboring defaults that this contract must not lift:

| Field | Holding |
|-------|---------|
| `wt_projection` | `false` |
| `K_ep` | `0` |
| `cs_mode` | `tree_level_stub` |
| Dual-ω | Recorded only |
| Production mass | `1836.15267343` unmixed from Fe mass `55.845 × 1836.15267343` |
| CS-RG flow | Not executed |
| Audit run | Not executed |

A later audit still requires a separate execution directive. This contract is not that directive.

---

## 3. Stop / abort conditions

The audit, if later directed, is fail-closed. Any of the following stops the run and forbids treating remaining rows as audit evidence.

| Condition | Stop if |
|-----------|---------|
| `allow_promote` | `allow_promote != 0` |
| `physics_sc_claimed` | `physics_sc_claimed != false` |
| `dualres_reads` | `dualres_reads != 0` |
| `lindhard_jellium_dual_used` | `lindhard_jellium_dual_used != 0` |
| `residuals_merged` | `residuals_merged != false` |
| `"n/a"` | `"n/a"` is coerced to numeric `0` |
| Frequency windows | `electron_migdal` and `ion_phonon_dual_omega` are mixed |
| Mass sources | Production `1836.15267343` and Phase 1 Fe mass `55.845 × 1836.15267343` are mixed |
| Input order | `q=0` is not rejected before `q_floor` and before `omega_near_mu_delta=0.05` |
| Q-μ5 | Overlap logging is collapsed into a merged electron / ion window |
| Precision | FP64 failure auto-promotes to `binary128` / `binary256`, or `fallback_flag=1` is fed into `G` |
| Stage 0 edge | Card-edge NaN is repaired to pass, or `δ_μ` is widened after the fact |
| Neighboring gates | The run is used to close Q-N1 / Q-WT1 / Q-EP1, lift T2 / AUTH-K3 / T3, or lift Q-μ HOLD without a later explicit declaration |
| External writes | Keldysh is written, reverted, or cleaned, or Dual-Res bytes are read as a physics payload |
| Production surface | `MOSAIQ_LINDHARD_BUILD_PHASE1` default is flipped, public `CausalPrimitives.hpp` is rewritten, or four-argument `evaluate_lindhard` is widened |

A stop is not a pass and not a Q-μ close. This spec does not execute a run that could hit these stops.

---

## 4. Required report schema (contract only)

A later audit report, if a run is ever directed, must include the following fields. This spec names the schema. It records no run outputs.

| Field | Required later record | Current holding in this spec |
|-------|-----------------------|------------------------------|
| Branch | `feat/lindhard-phase1-port` | Named. Unexecuted |
| HEAD / parent | Audit HEAD and parent SHA at the directed run | This spec is anchored to parent / pre-commit `8fc4c474fcd269d8e54fb09f6efa790ea9ecb233`. No audit HEAD is recorded because no run occurred |
| Base anchor | `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` | Named |
| Keldysh RO | Observed dirty porcelain **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` preserved. No ingest / write / revert / clean | Observed for this spec. A later report must re-observe |
| Dual-Res seal check | sha256 `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only. `dualres_reads=0` | Observed for this spec. A later report must re-check |
| Unmerged residual holdings | Hedin Mix `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Parquet algebraic `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. This-run in-grid residuals `"n/a"`. `"n/a"` remains a string | Named. Unmerged. No new audit residuals |
| Non-equivalence statements | Pre-block, `T=0` numeric run, S6 CTest, prior Q-μ reviews, M4 freeze, this contract, Q-N1 / Q-WT1 / Q-EP1 scope notes, and CS-RG schema names are not the `80→0` K audit. Two-fermion jellium is not Dual-Res | Named |
| Zero unpublished-material leak check | Later report confirms zero references to excluded unpublished material in committed files, commit message, README, and report | This spec and its commit must themselves pass that check. No run report exists |
| Input order | `q_zero_reject_first=true` → `q_floor=1.0e-4` → `omega_near_mu_delta=0.05` | Named |
| Precision metadata | FP64 default vs explicit `binary128` / `binary256` rung metadata | Named |
| Q-μ5 | Separate overlap log | Named |
| Stop / abort | Fail-closed list from §3 | Named |
| `allow_promote` | `0` | Held |
| `physics_sc_claimed` | `false` | Held |
| Audit executed | `false` until a later directed run | Held. This spec did not execute |

This schema is not a report of audit numbers. Fabricating those numbers is forbidden.

---

## 5. Isolation and non-claims of execution

This contract spec does not execute the audit, lift Q-μ HOLD, close Q-N1 / Q-WT1 / Q-EP1, lift T2 / AUTH-K3 / T3, raise `physics_sc_claimed`, or push.

| ID / hold | Status after this spec | Isolation |
|-----------|------------------------|-----------|
| Q-μ full `80→0` K ladder | HOLD | This spec does not lift HOLD |
| Audit executed | No | No CTest, numeric sweep, or ladder run |
| **Q-N1** | Live ledger OPEN | This spec does not close Q-N1 and does not rewrite [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md) |
| **Q-WT1** | Live ledger OPEN | This spec does not close Q-WT1 and does not rewrite [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md) |
| **Q-EP1** | Live ledger OPEN | This spec does not close Q-EP1 and does not rewrite [`q_ep1_migdal_dual_omega_scope_note.md`](q_ep1_migdal_dual_omega_scope_note.md) |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | OPEN. Unapproved | Standalone decision notes left intact |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | Contract is not ingest |
| T3 | `HELD` / `NON-APPROVED` | Contract does not lift T3 |
| CS-RG flow | Not executed. `tree_level_stub`. `K_ep=0` | Schema names are not an audit run |
| `physics_sc_claimed` | `false` | This spec does not raise it |
| `allow_promote` | `0` | This spec does not change it |
| Push | None | This spec does not push |

Holdings that remain outside the unexecuted audit: Q-μ1–Q-μ7 pre-block, recorded ladder path tags, the `T=0` in-grid numeric run, S6 CTest, prior Q-μ reviews, the pre-audit checklist, the M4 freeze, and this contract spec.

---

## 6. Remaining holds

| ID / hold | Status |
|-----------|--------|
| Q-μ `80→0` K audit contract spec | Recorded. Unexecuted |
| Q-μ full `80→0` K ladder | HOLD |
| `allow_promote` | `0` |
| Q-N1 / Q-WT1 / Q-EP1 | OPEN. Scope notes left intact |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | OPEN. Unapproved. Standalone decision notes left intact |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE` |
| T3 | `HELD` / `NON-APPROVED` |
| Residuals | Unmerged. `"n/a"` preserved |
| `physics_sc_claimed` | `false` |
| `open_questions.md` / `governance_lock.md` | Unedited |
| `src/` / `tests/` / CMake | Not opened by this spec |
| Audit / CTest / numeric sweeps | Not executed |

---

## 7. Fact / Inference / Proposal

**Fact.** This file records a Q-μ `80→0 K` audit-execution contract and report spec. Status is `Q_MU_80_TO_0K_AUDIT_CONTRACT_SPEC`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The spec is anchored to [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md), [`q_mu_80_to_0k_pre_audit_checklist.md`](q_mu_80_to_0k_pre_audit_checklist.md), [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md), [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md), [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md), and [`q_ep1_migdal_dual_omega_scope_note.md`](q_ep1_migdal_dual_omega_scope_note.md), after the Q-EP1 scope note at `8fc4c474fcd269d8e54fb09f6efa790ea9ecb233`. Mandatory input ordering is `q_zero_reject_first=true` → `q_floor=1.0e-4` → `omega_near_mu_delta=0.05` pre-block. Production default remains FP64, with explicit `binary128` / `binary256` rung metadata only on a directed audit. Q-μ5 overlap is logged separately. Stop / abort is fail-closed if `allow_promote != 0`, `physics_sc_claimed != false`, `dualres_reads != 0`, `residuals_merged != false`, `"n/a"` is coerced to numeric `0`, `electron_migdal` / `ion_phonon_dual_omega` are mixed, or production / Fe mass are mixed. The required report schema names branch / HEAD / parent, Keldysh RO (`46` observed / `49` prior lock), Dual-Res seal check, unmerged residual holdings, non-equivalence statements, and a zero unpublished-material leak check. No run outputs are recorded. The audit was not executed. Q-μ remains HOLD. Q-N1, Q-WT1, and Q-EP1 remain OPEN. T2, AUTH-K3, and T3 were not lifted. `physics_sc_claimed` was not raised. Keldysh dirty porcelain observed **46**, prior lock observation **49**. Dual-Res hash / stat only. `dualres_reads=0`. `lindhard_jellium_dual_used=0`. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. Protected notes listed in §0 were left intact. This spec does not open `src/` / `tests/` / CMake. No push.

**Inference.** Naming an unexecuted audit-execution contract and report schema keeps the pre-block, the pre-audit checklist, and neighboring Q-item scope notes from being reused as the `80→0` K audit. Fail-closed stop conditions keep a later run from continuing after a lock break.

**Proposal.** Keep the full low-T ladder on HOLD. Do not execute or fabricate the `80→0` K audit from this spec. Do not run CTest or numeric sweeps from this spec. Do not change `allow_promote=0`. Do not lift Q-μ HOLD. Do not close Q-N1, Q-WT1, or Q-EP1. Do not lift T2, AUTH-K3, or T3. Do not mix frequency windows or mass sources. Do not merge residuals or convert `"n/a"` to numeric `0`. Do not raise `physics_sc_claimed`. Do not ingest or write Keldysh. Do not read Dual-Res. Do not edit `open_questions.md` or `governance_lock.md` from this spec. Do not rewrite the protected AUTH and Q-item notes named in §0. Do not push this branch from this spec.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not execute the `80→0` K audit.
- Does not execute CTest or numeric sweeps.
- Does not lift Q-μ HOLD.
- Does not close Q-N1, Q-WT1, or Q-EP1.
- Does not lift T2, AUTH-K3, or T3.
- Does not raise `physics_sc_claimed`.
- Does not push this branch.
- Pre-block passage, the `T=0` numeric run, S6 CTest, prior Q-μ reviews, the pre-audit checklist, and this contract are not a full-ladder close.
- Q-μ5 overlap is logged only. It is not dual-ω and not Q-EP1 close.
- FP64 remains the production default. `binary128` / `binary256` are explicit audit rungs only.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Output claim remains `plausibility_only`.
- `allow_promote=0`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, ingest, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
- No audit run outputs are fabricated in this spec.
