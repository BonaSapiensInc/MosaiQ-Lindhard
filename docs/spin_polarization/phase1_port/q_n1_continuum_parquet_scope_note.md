# Phase 1 port — Q-N1 continuum Parquet scope note

**Status:** `Q_N1_CONTINUUM_PARQUET_SCOPE`. Scope note for the unsettled continuum Parquet `s/t/u` definition after the CS-RG three-sector schema, the Q-WT1 / Q-N1 / Q-EP1 verification spec, and the M3 Hedin / Parquet smoke record. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Live Q-N1 remains OPEN in [`open_questions.md`](open_questions.md). Not a Q-N1 close. Not Parquet SC. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md) · [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md) · [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md) · [`q_n1_continuum_parquet_design_review.md`](q_n1_continuum_parquet_design_review.md) · [`auth_k5_standalone_decision_note.md`](auth_k5_standalone_decision_note.md)  
**Track:** `Q-N1`  
**Authored:** 2026-12-23  
**Baseline HEAD (parent / pre-commit):** `6e5f6a35ed118c7bd225bce76363f94f6dfa60c7`

---

## 0. Note header

| Field | Value |
|-------|-------|
| `note_id` | `Q-N1-CONTINUUM-PARQUET-SCOPE-001` |
| Live ticket | Q-N1. Jellium-bubble definition of continuum Parquet `s/t/u` |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited by this note. Live Q-N1 remains OPEN |
| Prior CS-RG schema | [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md). `CS_RG_THREE_SECTOR_FLOW_SCHEMA` |
| Prior Q-item spec | [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md). `Q_WT1_N1_EP1_DOC_SPEC_DRAFT` |
| Prior M3 smoke | [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md). `HEDIN_SK_BASELINE` and `SMOKE_OUTER_PARQUET` |
| Prior Q-N1 design | [`q_n1_continuum_parquet_design_review.md`](q_n1_continuum_parquet_design_review.md). `Q_N1_DESIGN_REVIEW_OPEN` |
| Prior AUTH-K5 clarification HEAD | `6e5f6a35ed118c7bd225bce76363f94f6dfa60c7` |
| `status` | `Q_N1_CONTINUUM_PARQUET_SCOPE` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Live Q-N1 | OPEN. This note does not rewrite the live ledger |
| Ticket rewrite | None. This note does not close Q-N1 in [`open_questions.md`](open_questions.md) |

This packet records the Q-N1 continuum Parquet scope after the AUTH-K5 note clarification at `6e5f6a35ed118c7bd225bce76363f94f6dfa60c7`. Continuum Parquet `s/t/u` vertex definitions remain unsettled. `∂_ℓ Γ_ee` stays on the `tree_level_stub` default. Algebraic and Hedin Mix residuals do not close Q-N1. Live Q-N1 text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md). [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md), [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md), and [`auth_k5_standalone_decision_note.md`](auth_k5_standalone_decision_note.md) are left intact.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard parent / pre-commit HEAD | `6e5f6a35ed118c7bd225bce76363f94f6dfa60c7` |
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

## 2. Q-N1 scope and blockers

Q-N1 remains the jellium-bubble definition of continuum Parquet `s/t/u`. Take 676 channel names only. Device GE is forbidden. The continuum `s/t/u` vertex definitions remain unsettled.

| Blocker | Required holding | Fail if |
|---------|------------------|---------|
| Named `t` / `s` / `u` bubbles | Each channel still needs a named Fe-jellium Lindhard bubble | Smoke assignments `t` = majority at `(q_bar, omega_bar)`, `s` = majority at `omega_bar=0`, `u` = Phase 1 transverse channel are treated as the definition |
| Channel-name rule | 676 channel names only. Device GE forbidden | Naming `s/t/u` is treated as a Device Outer port or as Q-N1 close |
| Species-local reduction | Majority / minority / ion bubbles use species-local `τ` from species `E_F`. `k_{Fσ}` from spin density | Unpolarized `fermi_wavevector_from_rs` is used as `k_{Fσ}` |
| Continuum `norb` | `phase1_default_norb=1`. `norb==8` construction rejected | `norb==8` is treated as continuum Parquet equivalence |
| No 676 Outer | `forbidden_device_outer_super=676` | A 676 Device Outer port is opened from this note |
| AUTH-K6 | No `Π₄` / 676 comparison or benchmark contract. AUTH-K6 remains `HELD` / `NON-APPROVED` | Q-N1 scope is used as AUTH-K6 |
| CS-RG `ee` default | `∂_ℓ Γ_ee` stays on `tree_level_stub`. Integrated default `∂_ℓ Γ_ee = 0`. `K_ep=0`. `1_{xfeed,ee}=0` | A Hedin Mix residual, a Parquet algebraic residual, or a Kim–Moriya kernel value is treated as `∂_ℓ Γ_ee` evidence, or CS leaves `tree_level_stub` |
| Explicit later close | A later Q-N1 close that names the ticket | This scope note, the verification spec, or the M3 smoke is treated as Q-N1 close |

Held CS / EP defaults that this Q-N1 scope must not lift:

| Field | Holding |
|-------|---------|
| `cs_mode` | `tree_level_stub`. `β=γ=0` |
| `K_ep` | `0` |
| `1_{xfeed,ee}` | `0` on the Phase 1 default path |
| `∂_ℓ Γ_ee` | Default `0`. Vertices unchanged on the default path |
| Dual-ω | Recorded only. Not a Parquet definition input |

A finite smoke bubble, a named CS-RG equation, or a pre-closure checklist does not settle the continuum Parquet `s/t/u` definition.

---

## 3. Non-equivalence rules

`SMOKE_OUTER_PARQUET` algebraic checks and Hedin Mix residuals do not close Q-N1. The two residual tracks stay unmerged. `"n/a"` stays a string.

| Track | Recorded holdings | Why this is not Q-N1 close |
|-------|-------------------|----------------------------|
| `SMOKE_OUTER_PARQUET` algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` | Machine residuals. `r_schur < 1e-8` is an algebraic smoke gate. Not Parquet SC. Not the jellium-bubble definition |
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"` | Mix residuals on the `HEDIN_SK_BASELINE` track. Unmerged from the Parquet track |
| This-run in-grid residuals | `"n/a"` | Mix / Schur were not executed on that track |
| `"n/a"` | String preserved. Not numeric `0` | Rewriting `"n/a"` as `0` is a residual-firewall failure |
| Label firewall | `SMOKE_OUTER_PARQUET` stays cross-unlabeled from `HEDIN_SK_BASELINE` | Merging labels or raising `physics_sc_claimed` from algebraic residuals |

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `residuals_merged` | `false` | Hedin Mix and Parquet algebraic residuals are merged |
| `na_preserved_as_string` | `true`. `"n/a"` is not numeric `0` | `"n/a"` is rewritten as `0` |
| Q-N1 close from residuals | Forbidden | `r_schur=0` or `r_parquet_axb=5.5511151231257827e-17` is treated as a definition close |
| CS-RG reuse | Forbidden | Mix or Parquet residuals are treated as `∂_ℓ Γ_ee` evidence |

Finite continuum bubbles and small algebraic residuals do not create 676 Outer equivalence, `norb==8` equivalence, or a Q-N1 definition.

---

## 4. Downstream / T2 isolation

This Q-N1 scope note does not lift T2, AUTH-K3, T3, Q-μ HOLD, Q-WT1, or Q-EP1.

| ID / hold | Status after this note | Isolation |
|-----------|------------------------|-----------|
| **Q-N1** | Live ledger OPEN | This note does not edit [`open_questions.md`](open_questions.md) |
| T2 **AUTH-K7** | Live ledger OPEN. Unapproved | A Q-N1 scope record does not close AUTH-K7. [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) is not rewritten |
| T2 **AUTH-K4** | Live ledger OPEN. Unapproved. `chi_spin_retarded` fill forbidden | A Q-N1 scope record does not fill that slot. [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) is not rewritten |
| T2 **AUTH-K5** | Live ledger OPEN. Unapproved. `spin_polarized=0` | A Q-N1 scope record does not open `spin_polarized=1` or KBE `n_spin=1`. [`auth_k5_standalone_decision_note.md`](auth_k5_standalone_decision_note.md) is not rewritten |
| T2 | OPEN. Unapproved. Not closed as a whole | Completing a Q-N1 scope note does not lift T2 |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | Q-N1 scope is not ingest |
| T3 | `HELD` / `NON-APPROVED` | Q-N1 scope does not lift T3 |
| Q-μ full `80→0` K ladder | HOLD. `allow_promote=0` | Q-N1 scope is not a full ladder pass |
| **Q-WT1** | OPEN | Continuum Parquet scope is not WT closure. Projection stays off |
| **Q-EP1** | OPEN. `K_ep=0`. Dual-ω recorded only | Holding `K_ep=0` for the `ee` stub does not close Q-EP1 |
| Residuals | Unmerged. `"n/a"` preserved | This note does not issue a residual-merge directive |
| `physics_sc_claimed` | `false` | This note does not raise it |
| `allow_promote` | `0` | This note does not change it |

Live AUTH-K7, AUTH-K4, and AUTH-K5 remain OPEN because [`open_questions.md`](open_questions.md) was not edited.

---

## 5. Remaining holds

| ID / hold | Status |
|-----------|--------|
| Q-N1 continuum Parquet scope | Recorded. Live Q-N1 remains OPEN in [`open_questions.md`](open_questions.md) |
| Continuum Parquet `s/t/u` definitions | Unsettled |
| `∂_ℓ Γ_ee` | `tree_level_stub`. `K_ep=0`. `1_{xfeed,ee}=0` |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | OPEN. Unapproved. Standalone decision notes left intact |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE` |
| T3 | `HELD` / `NON-APPROVED` |
| Q-μ full `80→0` K ladder | HOLD |
| Q-WT1 / Q-EP1 | OPEN |
| Residuals | Unmerged. `"n/a"` preserved |
| `physics_sc_claimed` | `false` |
| `allow_promote` | `0` |
| `open_questions.md` / `governance_lock.md` | Unedited |
| `src/` / `tests/` / CMake | Not opened by this note |

---

## 6. Fact / Inference / Proposal

**Fact.** This file records a Q-N1 continuum Parquet scope note. Status is `Q_N1_CONTINUUM_PARQUET_SCOPE`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The note is anchored to [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md), [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md), and [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md), after the AUTH-K5 note clarification at `6e5f6a35ed118c7bd225bce76363f94f6dfa60c7`. Continuum Parquet `s/t/u` vertex definitions remain unsettled. `∂_ℓ Γ_ee` default stays at `tree_level_stub` with `K_ep=0` and `1_{xfeed,ee}=0`. `SMOKE_OUTER_PARQUET` algebraic checks recorded `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, and `r_mix_G="n/a"`. Hedin Mix residuals remain `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, and `r_schur="n/a"`. Those tracks do not close Q-N1 and stay unmerged with `"n/a"` preserved as a string. This note does not lift T2 AUTH-K7 / AUTH-K4 / AUTH-K5, AUTH-K3, T3, Q-μ HOLD, Q-WT1, or Q-EP1. Keldysh dirty porcelain observed **46**, prior lock observation **49**. Dual-Res hash / stat only. `dualres_reads=0`. `lindhard_jellium_dual_used=0`. Live Q-N1 remains OPEN because [`open_questions.md`](open_questions.md) was not edited. AUTH-K7, AUTH-K4, and AUTH-K5 standalone decision notes were left intact. This note does not open `src/` / `tests/` / CMake. No push.

**Inference.** Recording the unsettled continuum Parquet `s/t/u` scope keeps algebraic smoke passage and Hedin Mix residuals from being reused as a Q-N1 definition close. Holding `∂_ℓ Γ_ee` on `tree_level_stub` keeps CS-RG schema names from becoming a Parquet vertex definition.

**Proposal.** Keep live Q-N1 OPEN until a later explicit ticket close names it. Do not treat `SMOKE_OUTER_PARQUET` residuals or Hedin Mix residuals as Q-N1 close. Do not merge those residual tracks. Do not convert `"n/a"` to numeric `0`. Do not leave `tree_level_stub` or raise `K_ep` from `0`. Do not lift T2, AUTH-K3, T3, or Q-μ HOLD. Do not close Q-WT1 or Q-EP1. Do not raise `physics_sc_claimed`. Do not ingest or write Keldysh. Do not read Dual-Res. Do not edit `open_questions.md` or `governance_lock.md` from this note. Do not rewrite the AUTH-K7, AUTH-K4, or AUTH-K5 standalone decision notes. Do not push this branch from this note.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not close Q-N1 in the live ledger. [`open_questions.md`](open_questions.md) remains unedited. Live Q-N1 remains OPEN.
- Continuum Parquet `s/t/u` vertex definitions remain unsettled.
- `SMOKE_OUTER_PARQUET` passage is not the jellium-bubble definition of continuum Parquet `s/t/u`.
- `r_schur=0` and `r_parquet_axb=5.5511151231257827e-17` are algebraic machine residuals.
- Hedin Mix residuals do not close Q-N1 and stay unmerged from the Parquet track.
- `"n/a"` is not numeric `0`. Residuals stay unmerged.
- Does not lift T2. Live AUTH-K7, AUTH-K4, and AUTH-K5 remain OPEN.
- Does not lift AUTH-K3.
- Does not lift T3.
- Does not lift Q-μ HOLD.
- Does not close Q-WT1 or Q-EP1.
- Does not execute CS-RG flow. `∂_ℓ Γ_ee` stays on `tree_level_stub`.
- Does not raise `physics_sc_claimed`.
- Does not push this branch.
- Output claim remains `plausibility_only`.
- `allow_promote=0`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, ingest, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
- Continuum `s/t/u` are not a 676 Outer port and not `norb==8` equivalence.
