# Phase 1 port — Q-WT1 Ward–Takahashi scope note

**Status:** `Q_WT1_WARD_TAKAHASHI_SCOPE`. Scope note for continuum Ward–Takahashi `q=0` / `q_floor` after the CS-RG three-sector schema, the Q-N1 continuum Parquet scope note, the Q-WT1 / Q-N1 / Q-EP1 verification spec, and the Q-WT1 design review. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Live Q-WT1 remains OPEN in [`open_questions.md`](open_questions.md). Not a Q-WT1 close. Not Goldstone closure. Not Ward–Takahashi closure. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md) · [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md) · [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md) · [`q_wt1_ward_takahashi_design_review.md`](q_wt1_ward_takahashi_design_review.md) · [`q_wt1_diagnostic_boundary_review.md`](q_wt1_diagnostic_boundary_review.md)  
**Track:** `Q-WT1`  
**Authored:** 2026-12-23  
**Baseline HEAD (parent / pre-commit):** `c8924709ee8440895d6d8fe492c99ca8e10e1075`

---

## 0. Note header

| Field | Value |
|-------|-------|
| `note_id` | `Q-WT1-WARD-TAKAHASHI-SCOPE-001` |
| Live ticket | Q-WT1. Continuum WT `q=0` limit and `q_floor` |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited by this note. Live Q-WT1 remains OPEN |
| Prior CS-RG schema | [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md). `CS_RG_THREE_SECTOR_FLOW_SCHEMA` |
| Prior Q-N1 scope | [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md) at `c8924709ee8440895d6d8fe492c99ca8e10e1075`. `Q_N1_CONTINUUM_PARQUET_SCOPE`. Live Q-N1 remains OPEN |
| Prior Q-item spec | [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md). `Q_WT1_N1_EP1_DOC_SPEC_DRAFT` |
| Prior Q-WT1 design | [`q_wt1_ward_takahashi_design_review.md`](q_wt1_ward_takahashi_design_review.md). `Q_WT1_DESIGN_REVIEW_OPEN` |
| `status` | `Q_WT1_WARD_TAKAHASHI_SCOPE` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Live Q-WT1 | OPEN. This note does not rewrite the live ledger |
| Ticket rewrite | None. This note does not close Q-WT1 or Q-N1 in [`open_questions.md`](open_questions.md) |
| WT projection | Off. `wt_projection=false` |

This packet records the Q-WT1 Ward–Takahashi scope after the Q-N1 continuum Parquet scope note at `c8924709ee8440895d6d8fe492c99ca8e10e1075`. Current discipline rejects `q=0` first, applies Stage 0 `q_floor=1.0e-4` after rejection, and keeps WT projection off. Those holdings are not the continuum `q→0` limit, not Goldstone closure, and not Ward–Takahashi closure. Live Q-WT1 text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md). [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md), [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md), [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md), and [`auth_k5_standalone_decision_note.md`](auth_k5_standalone_decision_note.md) are left intact.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard parent / pre-commit HEAD | `c8924709ee8440895d6d8fe492c99ca8e10e1075` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res. Dual-Res verification for this note is hash and stat only. Paths in this document are repository-relative.

---

## 2. Q-WT1 boundary and ordering

Q-WT1 remains the continuum WT `q=0` limit and `q_floor`, designed together with the Stage 0 `q=0` ban. Current reject / floor / pre-block discipline is ordered. Later items do not replace earlier ones.

| Order | Holding | Required rule | Fail if |
|-------|---------|---------------|---------|
| 1 | `q_zero_reject_first` | `true`. `q=0` is rejected before `q_floor` and before `omega_near_mu_delta=0.05` | Floor or pre-block is applied before the `q=0` reject, or the kernel is evaluated at `q=0` |
| 2 | Stage 0 `q=0` ban | A value computed at `q=0` is not card state because the kernel divides by `q` | A stored `q=0` result is treated as card state |
| 3 | `q_floor` | Stage 0 `q_floor=1.0e-4`, applied after rejection. Numerical avoidance. Mesh floor `kk_q_mesh_min=0.1` sits above that sample | `q_floor` is treated as the continuum WT `q→0` relation |
| 4 | `omega_near_mu_delta` | `0.05`. Evaluation-point pre-block. Not `q_floor` | Pre-block log is treated as Q-WT1 close |
| 5 | WT projection | Off. Phase 1 Hedin default `wt_projection=false`. Recorded stamps hold `wt_projection=0` | Projection is turned on, or a diagnostic stamp is treated as a Ward identity |
| 6 | CS-RG `ee` default | `∂_ℓ Γ_ee` stays on `tree_level_stub`. `K_ep=0`. `1_{xfeed,ee}=0` | CS leaves `tree_level_stub`, or WT diagnostic is treated as CS-RG flow evidence |
| 7 | Continuum approach | Stage 0 card approaches the static value by `τ→0`, `γ=1`, `ω=0`, then `q̄→0` | Evaluation at `q=0` is substituted for that limit |
| 8 | Explicit later close | A later Q-WT1 close that names the ticket | This scope note, the verification spec, reject / floor discipline, or intersection labels are treated as Q-WT1 close |

Held CS / WT defaults that this Q-WT1 scope must not lift:

| Field | Holding |
|-------|---------|
| `q_zero_reject_first` | `true` |
| `q_floor` | `1.0e-4` |
| `omega_near_mu_delta` | `0.05` |
| `wt_projection` | `false` |
| `cs_mode` | `tree_level_stub` |
| `K_ep` | `0` |
| `1_{xfeed,ee}` | `0` on the Phase 1 default path |
| `∂_ℓ Γ_ee` | Default `0`. Vertices unchanged on the default path |

Coulomb softening `0.01` stays out of the bubble `q̄→0` limit. Floor samples `IG-FLOOR-00` / `IG-FLOOR-05` at `q_bar=1.0e-4`, `omega_bar=0` remain plausibility kernel records. They are not the Stage 0 `q→0` card.

---

## 3. Non-equivalence rules

`q=0` rejection, `q_floor`, and intersection / SCR labels are not the continuum `q→0` limit, not Goldstone closure, and not Ward–Takahashi closure. They do not close Q-WT1 or Q-N1.

| Holding | What it is | Why this is not Q-WT1 / Goldstone / WT closure |
|---------|------------|------------------------------------------------|
| `q=0` first reject | Undefined-evaluation avoidance | Rejection does not construct the continuum WT `q→0` limit |
| `q_floor=1.0e-4` | Stage 0 numerical avoidance after rejection | Flooring is not Goldstone closure and not a Ward identity |
| Intersection SCR labeling | Window membership only. Both species-local coordinates must satisfy `0 < q_bar_σ <= 0.25` and `0 <= omega_bar_σ <= 0.15` after `|ζ| <= 0.2` | Moriya-control labels are not a WT identity, not current conservation, and not Q-WT1 close. Minority remaps at `IG-EDGE-Q` / `IG-EDGE-W` / `IG-CORNER` stay `outside SCR control` |
| Gate 2 PASS | `q=0` reject and `q_floor` held | Gate 2 PASS is rejection / floor discipline |
| WT `residual_after` drop | Diagnostic residual | Not Ward-identity closure and not a current-conservation proof |
| Stage 3 Goldstone Exit | Locked static transverse test: `q→0`, `ω=0`, transverse gap `0` | Phase 1 WT diagnostic and floor labels do not reopen or close that Exit |
| Q-N1 | Continuum Parquet `s/t/u` definition remains unsettled | Q-WT1 scope does not close Q-N1. [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md) is not rewritten |

A later Q-WT1 design, if ever issued, would still have to keep the `q=0` ban, name a `q_floor` relation beyond numerical avoidance, and name a conservation mapping. This note does not issue that design.

---

## 4. Residual and guard checks

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `residuals_merged` | `false` | Hedin Mix and Parquet algebraic residuals are merged |
| `na_preserved_as_string` | `true`. `"n/a"` is not numeric `0` | `"n/a"` is rewritten as `0` |
| `allow_promote` | `0` | Auto-promote, or `allow_promote` change from this note |
| `physics_sc_claimed` | `false` | Q-WT1 scope raises PHYSICS / SC |
| `dualres_reads` | `0` | Dual-Res bytes are read as a physics payload |
| `lindhard_jellium_dual_used` | `0` | Jellium is treated as Dual-Res |
| Keldysh | Read-only. Observed dirty porcelain **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` preserved | Keldysh is ingested, written, reverted, or cleaned |
| Dual-Res | Hash / stat only. sha256 `a72071c7…8f3b6`, `0o444`, `2026-11-18 23:03:58 KST` | Seal is opened or rewritten |
| Live ledger | [`open_questions.md`](open_questions.md) unedited | Q-WT1 or Q-N1 is marked closed in the live ledger from this note |

Recorded residual holdings that this scope note must keep unmerged:

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"` |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |

---

## 5. Downstream / global isolation

This Q-WT1 scope note does not lift T2, AUTH-K3, T3, Q-μ HOLD, Q-N1, or Q-EP1.

| ID / hold | Status after this note | Isolation |
|-----------|------------------------|-----------|
| **Q-WT1** | Live ledger OPEN | This note does not edit [`open_questions.md`](open_questions.md) |
| **Q-N1** | Live ledger OPEN. Continuum Parquet `s/t/u` definitions unsettled | This note does not close Q-N1 and does not rewrite [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md) |
| T2 **AUTH-K7** | Live ledger OPEN. Unapproved | A Q-WT1 scope record does not close AUTH-K7. [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) is not rewritten |
| T2 **AUTH-K4** | Live ledger OPEN. Unapproved. `chi_spin_retarded` fill forbidden | A Q-WT1 scope record does not fill that slot. [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) is not rewritten |
| T2 **AUTH-K5** | Live ledger OPEN. Unapproved. `spin_polarized=0` | A Q-WT1 scope record does not open `spin_polarized=1` or KBE `n_spin=1`. [`auth_k5_standalone_decision_note.md`](auth_k5_standalone_decision_note.md) is not rewritten |
| T2 | OPEN. Unapproved. Not closed as a whole | Completing a Q-WT1 scope note does not lift T2 |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | Q-WT1 scope is not ingest |
| T3 | `HELD` / `NON-APPROVED` | Q-WT1 scope does not lift T3 |
| Q-μ full `80→0` K ladder | HOLD. `allow_promote=0` | `omega_near_mu_delta=0.05` is a pre-block. It is not a full ladder pass |
| **Q-EP1** | OPEN. `K_ep=0`. Dual-ω recorded only | Holding `K_ep=0` for the `ee` stub does not close Q-EP1 |
| `physics_sc_claimed` | `false` | This note does not raise it |
| `allow_promote` | `0` | This note does not change it |

Live AUTH-K7, AUTH-K4, AUTH-K5, Q-WT1, and Q-N1 remain OPEN because [`open_questions.md`](open_questions.md) was not edited.

---

## 6. Remaining holds

| ID / hold | Status |
|-----------|--------|
| Q-WT1 Ward–Takahashi scope | Recorded. Live Q-WT1 remains OPEN in [`open_questions.md`](open_questions.md) |
| Continuum WT `q→0` design | Unsettled |
| `q_zero_reject_first` | `true` |
| `q_floor` | `1.0e-4`. Numerical avoidance after rejection |
| `wt_projection` | `false` |
| `∂_ℓ Γ_ee` | `tree_level_stub`. `K_ep=0`. `1_{xfeed,ee}=0` |
| Q-N1 | OPEN. Scope note left intact |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | OPEN. Unapproved. Standalone decision notes left intact |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE` |
| T3 | `HELD` / `NON-APPROVED` |
| Q-μ full `80→0` K ladder | HOLD |
| Q-EP1 | OPEN |
| Residuals | Unmerged. `"n/a"` preserved |
| `physics_sc_claimed` | `false` |
| `allow_promote` | `0` |
| `open_questions.md` / `governance_lock.md` | Unedited |
| `src/` / `tests/` / CMake | Not opened by this note |

---

## 7. Fact / Inference / Proposal

**Fact.** This file records a Q-WT1 Ward–Takahashi scope note. Status is `Q_WT1_WARD_TAKAHASHI_SCOPE`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The note is anchored to [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md), [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md), [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md), and [`q_wt1_ward_takahashi_design_review.md`](q_wt1_ward_takahashi_design_review.md), after the Q-N1 continuum Parquet scope note at `c8924709ee8440895d6d8fe492c99ca8e10e1075`. `q_zero_reject_first=true`: `q=0` is rejected before `q_floor` and before `omega_near_mu_delta=0.05`. `q_floor=1.0e-4` remains the Stage 0 floor after rejection. WT projection stays off (`wt_projection=false`). `∂_ℓ Γ_ee` remains on `tree_level_stub` with `K_ep=0` and `1_{xfeed,ee}=0`. `q=0` rejection, `q_floor`, and intersection / SCR labels are not the continuum `q→0` limit, not Goldstone closure, and not Ward–Takahashi closure. This note does not close Q-WT1 or Q-N1. Residuals stay unmerged with `"n/a"` preserved. `allow_promote=0`. `physics_sc_claimed=false`. `dualres_reads=0`. `lindhard_jellium_dual_used=0`. Keldysh dirty porcelain observed **46**, prior lock observation **49**. Dual-Res hash / stat only. This note does not lift T2 AUTH-K7 / AUTH-K4 / AUTH-K5, AUTH-K3, T3, Q-μ HOLD, Q-N1, or Q-EP1. Live Q-WT1 remains OPEN because [`open_questions.md`](open_questions.md) was not edited. The Q-N1 scope note and the AUTH-K7 / AUTH-K4 / AUTH-K5 standalone decision notes were left intact. This note does not open `src/` / `tests/` / CMake. No push.

**Inference.** Recording the ordered reject / floor / diagnostic-WT holdings keeps Stage 0 avoidance rules from being reused as the continuum `q→0` limit, as Goldstone closure, or as Ward–Takahashi closure. Holding `wt_projection=false` keeps diagnostic WT from becoming a Ward-identity claim.

**Proposal.** Keep live Q-WT1 OPEN until a later explicit ticket close names it. Do not evaluate the kernel at `q=0`. Do not treat `q_floor`, intersection / SCR labels, Gate 2 PASS, floor samples, or a WT residual drop as Goldstone or Ward–Takahashi closure. Do not turn WT projection on. Do not close Q-N1 or Q-EP1. Do not lift T2, AUTH-K3, T3, or Q-μ HOLD. Do not merge residuals or convert `"n/a"` to numeric `0`. Do not raise `physics_sc_claimed`. Do not ingest or write Keldysh. Do not read Dual-Res. Do not edit `open_questions.md` or `governance_lock.md` from this note. Do not rewrite the Q-N1 scope note or the AUTH-K7 / AUTH-K4 / AUTH-K5 standalone decision notes. Do not push this branch from this note.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not close Q-WT1 in the live ledger. [`open_questions.md`](open_questions.md) remains unedited. Live Q-WT1 remains OPEN.
- Does not close Q-N1. Live Q-N1 remains OPEN.
- Not Goldstone closure. Not Ward–Takahashi closure.
- `q=0` rejection, `q_floor=1.0e-4`, and intersection / SCR labels are not the continuum `q→0` limit.
- WT projection stays off. Diagnostic WT is not a Ward identity.
- Does not lift T2. Live AUTH-K7, AUTH-K4, and AUTH-K5 remain OPEN.
- Does not lift AUTH-K3.
- Does not lift T3.
- Does not lift Q-μ HOLD.
- Does not close Q-EP1.
- Does not execute CS-RG flow. `∂_ℓ Γ_ee` stays on `tree_level_stub`.
- Does not raise `physics_sc_claimed`.
- Does not push this branch.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Output claim remains `plausibility_only`.
- `allow_promote=0`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, ingest, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
