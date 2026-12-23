# Phase 1 port — `K_ep=0` regression verification note

**Status:** `K_EP_ZERO_REGRESSION_VERIFICATION_NOTE`. Documentation-only regression verification of the `K_ep=0` default against [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md). `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Not a flow run. Not a CTest run. Not Q-EP1 close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md) · [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md) · [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md) · [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md) · [`q_mu_80_to_0k_pre_audit_checklist.md`](q_mu_80_to_0k_pre_audit_checklist.md)  
**Authored:** 2026-12-23

---

## 0. Note header

| Field | Value |
|-------|-------|
| `note_id` | `K-EP-ZERO-REGRESSION-VERIFICATION-NOTE-001` |
| Live item | `K_ep=0` regression verification against the CS-RG three-sector schema |
| Live owner | This document only. Live AUTH / Q tickets stay in [`open_questions.md`](open_questions.md) and are left unedited |
| Anchor schema | [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md) at `a3915347ce111748eae49e8112bee0658b1741b3`. `CS_RG_THREE_SECTOR_FLOW_SCHEMA` |
| Prior M3 holding | [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md). `cs=tree_level_stub`. `K_ep=0`. `wt_projection=0` |
| Prior Q-EP1 design | [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md). `Q_EP1_DESIGN_REVIEW_OPEN`. `K_ep=0`. Dual-ω recorded only |
| `status` | `K_EP_ZERO_REGRESSION_VERIFICATION_NOTE` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Flow executed | No. This note does not run CS-RG flow |
| CTest executed | No. This note does not run CTest |
| `K_ep` | `0`. Default held |

This packet records a documentation-only `K_ep=0` regression verification against the CS-RG three-sector flow schema at `a3915347ce111748eae49e8112bee0658b1741b3`. It names sector baselines and fail conditions from already recorded Phase 1 holdings. It does not execute flow, CTest, or a new smoke. Live AUTH and Q-item text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md). Holding `K_ep=0` does not close Q-EP1.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this note | `a3915347ce111748eae49e8112bee0658b1741b3` |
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

## 2. Recorded holdings used by this note

This note reads existing records only. It does not re-run those holdings.

| Holding | Recorded value | Source |
|---------|----------------|--------|
| CS default | `tree_level_stub`. `β=γ=0`. One-loop / flow off | [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md), [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md), `simulator/src/lindhard/phase1/HedinLoop.cpp` throws if CS stub is left |
| Migdal | `K_ep=0`. `Γ_ep=g` | M3 stamp `K_ep=0`. M3 Hedin throws if `K_ep != 0` |
| `EP_W` / `EP_D` | Opt-in. Off the M3 default path | Schema and Q-EP1 design review |
| S7 stamp | `cs=tree_level_stub wt_projection=0 K_ep=0` | [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md) |
| Cross-feedback | `1_{xfeed,ee}=1_{xfeed,eph}=1_{xfeed,phph}=0` on the default path | Schema isolation rule |
| Dual-ω | `√(m_e/M_Fe)=0.00312286677907097~3×10^{-3}` recorded only | Q-EP1 design review |

---

## 3. Sector baselines and fail conditions

### 3.1 CS stub baseline

| Check | Required holding | Fail if |
|-------|------------------|---------|
| CS mode | `tree_level_stub` | CS stub is left, or one-loop / flow is enabled on the default path |
| `β=γ=0` | Fields unchanged | CS dressing is applied without a separately directed one-loop flag |
| Flow | Not executed | A schema equation is treated as a completed CS-RG run |

### 3.2 Sector `ee`

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `freq_window_tag` | `electron_migdal` | Electron sector is tagged as ion/phonon dual-ω |
| Default flow | `∂_ℓ Γ_ee = 0` under CS stub | A Mix residual drop or Parquet algebraic residual is treated as `∂_ℓ Γ_ee` evidence |
| Cross-feedback | `1_{xfeed,ee}=0` | Electron–phonon feedback is enabled on the default path |
| Driver | `W_eff` with `G_σ` stays on the electron Migdal window | `D_ph` is mixed into the default `ee` vertex |

### 3.3 Sector `e_ph`

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `K_ep` | `0` | Non-zero `K_ep` is enabled on the default path, or `K_ep=0` is treated as Migdal / SC / Q-EP1 closure |
| Vertex | `Γ_ep=g` | Default vertex leaves the Migdal identity |
| Default flow | `∂_ℓ Γ_e-ph = 0` | Default path integrates a non-zero electron–phonon flow |
| Cross-feedback | `1_{xfeed,eph}=0` | `ee` or `ph_ph` feedback is enabled on the default path |
| `EP_W` / `EP_D` | Off | Opt-in embedding is treated as the default electron–phonon path |
| Window | Electron Migdal and ion/phonon dual-ω stay separate | One `ℓ` is used across both scales |

### 3.4 Sector `ph_ph`

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `freq_window_tag` | `ion_phonon_dual_omega` | Phonon sector is tagged as electron Migdal |
| Cross-feedback | `1_{xfeed,phph}=0` | Electron–phonon feedback is enabled on the default path |
| Separation | `ph_ph` stays separate from electron Migdal | Mapped electron `ω` on the ion reduced axis is treated as an ion dual-ω evaluation |
| Dual-ω | Recorded only | Dual-ω scale is treated as Q-EP1 close or as an opened `ph_ph` flow |

Holding these baselines is a regression check of the default. It is not a Q-EP1 close and not a CS-RG result.

---

## 4. Boundary and input checks

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `q_zero_reject_first` | `true`. Reject `q=0` before `q_floor` and before `δ_μ` | Kernel is evaluated at `q=0`, or floor / pre-block is applied first |
| `q_floor` | `1.0e-4` after rejection | `q_floor` is treated as the continuum WT `q→0` relation or as Q-WT1 close |
| `omega_near_mu_delta` | `0.05` | Pre-block passage is treated as Q-μ full-ladder close |
| Production mass | `production_ion_mass_ratio=1836.15267343` | Production path inherits Fe mass |
| Fe mass | `55.845 × 1836.15267343` lives only in the Phase 1 context | Fe context uses hydrogen `1836` as `M_Fe`, or the two masses mix |
| Build flag | `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` default | Default is flipped as a regression precondition |
| Kernel | Four-argument `evaluate_lindhard(q, omega, tau, gamma)` unchanged | Signature widening or `g_s` added to the kernel |
| Public bridge | `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` unchanged | Direct CMake header linking or public-header rewrite |

---

## 5. Residual and guard checks

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `residuals_merged` | `false` | Hedin Mix and Parquet algebraic residuals are merged |
| `na_preserved_as_string` | `true`. `"n/a"` is not numeric `0` | `"n/a"` is rewritten as `0` |
| `allow_promote` | `0` | Auto-promote, or `allow_promote` change from this note |
| `physics_sc_claimed` | `false` | Residual passage or `K_ep=0` holding raises PHYSICS / SC |
| `dualres_reads` | `0` | Dual-Res bytes are read as a physics payload |
| `lindhard_jellium_dual_used` | `0` | Jellium is treated as Dual-Res |
| Keldysh | Read-only. Observed dirty porcelain **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` preserved | Keldysh is ingested, written, reverted, or cleaned |
| Dual-Res | Hash / stat only. sha256 `a72071c7…8f3b6`, `0o444`, `2026-11-18 23:03:58 KST` | Seal is opened or rewritten |

Recorded residual holdings that this regression check must keep unmerged:

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"` |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |

---

## 6. Remaining holds

| ID / hold | Status |
|-----------|--------|
| `K_ep=0` regression note | Recorded. Flow not executed. CTest not executed |
| CS default | `tree_level_stub` |
| Q-μ full `80→0` K ladder | HOLD. This note does not lift it |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN. `K_ep=0` does not close Q-EP1 |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN. Unapproved |
| T3 | `HELD` / `NON-APPROVED` |
| Residuals | Unmerged. `"n/a"` preserved |
| `physics_sc_claimed` | `false` |
| `allow_promote` | `0` |
| `open_questions.md` / `governance_lock.md` | Unedited |
| `src/` / `tests/` / CMake | Not opened by this note |

---

## 7. Fact / Inference / Proposal

**Fact.** This file records a `K_ep=0` regression verification note. Status is `K_EP_ZERO_REGRESSION_VERIFICATION_NOTE`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The note is anchored to the CS-RG three-sector flow schema at `a3915347ce111748eae49e8112bee0658b1741b3`. Sector baselines remain CS `tree_level_stub` with `β=γ=0` and one-loop / flow off; `ee` on `electron_migdal` with default `∂_ℓ Γ_ee = 0` and `1_{xfeed,ee}=0`; `e_ph` with `K_ep=0`, `Γ_ep=g`, `∂_ℓ Γ_e-ph = 0`, `1_{xfeed,eph}=0`, and `EP_W` / `EP_D` off; and `ph_ph` on `ion_phonon_dual_omega` with `1_{xfeed,phph}=0`, separate from electron Migdal. Boundary checks keep `q_zero_reject_first=true`, `q_floor=1.0e-4`, `omega_near_mu_delta=0.05`, production mass `1836.15267343` non-mixing with Fe mass `55.845 × 1836.15267343`, `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF`, unchanged four-argument `evaluate_lindhard`, and unchanged `CausalPrimitives.hpp`. Guard checks keep residuals unmerged, `"n/a"` as a string, `dualres_reads=0`, `lindhard_jellium_dual_used=0`, Keldysh read-only dirty porcelain **46** with prior lock observation **49**, and Dual-Res hash / stat only. Flow and CTest were not executed. Q-μ remains HOLD. Q-WT1, Q-N1, and Q-EP1 remain OPEN. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. This note does not open `src/` / `tests/` / CMake. No push.

**Inference.** A documentation-only `K_ep=0` regression note keeps the recorded Migdal freeze and CS stub from being reused as a completed CS-RG run or as Q-EP1 closure. Isolated sector baselines keep electron Migdal and ion/phonon dual-ω windows from collapsing onto one default path.

**Proposal.** Keep `K_ep=0`. Do not execute CS-RG flow from this note. Do not run CTest from this note. Do not enable `EP_W` / `EP_D` on the default path. Do not mix electron and ion/phonon windows. Do not lift Q-μ HOLD. Do not close Q-WT1, Q-N1, or Q-EP1. Do not lift AUTH-K3, T2, or T3. Do not merge residuals or convert `"n/a"` to numeric `0`. Do not raise `physics_sc_claimed`. Do not ingest or write Keldysh. Do not read Dual-Res. Do not edit `open_questions.md` or `governance_lock.md`. Do not push this branch from this note.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not execute CS-RG flow.
- Does not execute CTest runs.
- Does not lift Q-μ HOLD.
- Does not close Q-WT1, Q-N1, or Q-EP1.
- Does not lift AUTH-K3, T2, or T3.
- Does not raise `physics_sc_claimed`.
- Does not push this branch.
- `K_ep=0` and recorded dual-ω are not Migdal closure.
- CS remains `tree_level_stub`. One-loop / flow stays off.
- `EP_W` / `EP_D` stay off the default path.
- Electron Migdal and ion/phonon dual-ω windows stay unmixed.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Output claim remains `plausibility_only`.
- `allow_promote=0`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, ingest, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
