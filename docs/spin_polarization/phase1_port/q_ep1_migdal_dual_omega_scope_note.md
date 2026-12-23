# Phase 1 port — Q-EP1 Migdal and dual-omega scope note

**Status:** `Q_EP1_MIGDAL_DUAL_OMEGA_SCOPE`. Scope note for Migdal `K_ep=0` and the Fe ion dual-ω window after the CS-RG three-sector schema, the `K_ep=0` regression note, the Q-N1 and Q-WT1 scope notes, the Q-WT1 / Q-N1 / Q-EP1 verification spec, and the Q-EP1 design review. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Live Q-EP1 remains OPEN in [`open_questions.md`](open_questions.md). Not a Q-EP1 close. Not Migdal closure. Not SC. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md) · [`k_ep_zero_regression_verification_note.md`](k_ep_zero_regression_verification_note.md) · [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md) · [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md) · [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md) · [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md)  
**Track:** `Q-EP1`  
**Authored:** 2026-12-23  
**Baseline HEAD (parent / pre-commit):** `4ab696c0dbffb3236d45ae4c52e85dac6e7b6dac`

---

## 0. Note header

| Field | Value |
|-------|-------|
| `note_id` | `Q-EP1-MIGDAL-DUAL-OMEGA-SCOPE-001` |
| Live ticket | Q-EP1. Fe ion dual-ω window |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited by this note. Live Q-EP1 remains OPEN |
| Prior CS-RG schema | [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md). `CS_RG_THREE_SECTOR_FLOW_SCHEMA` |
| Prior `K_ep=0` note | [`k_ep_zero_regression_verification_note.md`](k_ep_zero_regression_verification_note.md). `K_EP_ZERO_REGRESSION_VERIFICATION_NOTE` |
| Prior Q-N1 scope | [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md). `Q_N1_CONTINUUM_PARQUET_SCOPE`. Live Q-N1 remains OPEN |
| Prior Q-WT1 scope | [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md) at `4ab696c0dbffb3236d45ae4c52e85dac6e7b6dac`. `Q_WT1_WARD_TAKAHASHI_SCOPE`. Live Q-WT1 remains OPEN |
| Prior Q-item spec | [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md). `Q_WT1_N1_EP1_DOC_SPEC_DRAFT` |
| Prior Q-EP1 design | [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md). `Q_EP1_DESIGN_REVIEW_OPEN` |
| `status` | `Q_EP1_MIGDAL_DUAL_OMEGA_SCOPE` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Live Q-EP1 | OPEN. This note does not rewrite the live ledger |
| Ticket rewrite | None. This note does not close Q-EP1, Q-WT1, or Q-N1 in [`open_questions.md`](open_questions.md) |
| Phase 1 default | Migdal on the electron window. `K_ep=0`. Dual-ω recorded only |

This packet records the Q-EP1 Migdal and dual-omega scope after the Q-WT1 Ward–Takahashi scope note at `4ab696c0dbffb3236d45ae4c52e85dac6e7b6dac`. Phase 1 default remains Migdal on the electron window with `K_ep=0` and `Γ_ep=g`. Dual-ω is recorded only. Electron Migdal and ion/phonon dual-ω windows stay unmixed. Live Q-EP1 text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md). [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md), [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md), [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md), [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md), and [`auth_k5_standalone_decision_note.md`](auth_k5_standalone_decision_note.md) are left intact.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard parent / pre-commit HEAD | `4ab696c0dbffb3236d45ae4c52e85dac6e7b6dac` |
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

## 2. Q-EP1 Migdal and dual-omega isolation

Q-EP1 remains the Fe ion dual-ω window. Phase 1 default stays Migdal on the electron window. Recording the ion scale does not open or close that window.

| Holding | Required rule | Fail if |
|---------|---------------|---------|
| `K_ep` | `0` on the default path. M3 Hedin throws if `K_ep != 0`. S7 stamp holds `K_ep=0` | Non-zero `K_ep` is enabled on the default path, or `K_ep=0` is treated as Migdal / SC / Q-EP1 closure |
| Vertex | `Γ_ep=g`. Default Migdal freezes `Γ_e-ph = g` | Default vertex leaves the Migdal identity |
| Default flow | `∂_ℓ Γ_e-ph = 0` | Default path integrates a non-zero electron–phonon flow |
| Cross-feedback | `1_{xfeed,eph}=0` on the Phase 1 default path | `ee` or `ph_ph` feedback is enabled on the default path |
| `EP_W` / `EP_D` | Opt-in and off the M3 default path | Opt-in embedding is treated as the default electron–phonon path |
| Dual-ω scale | `√(m_e/M_Fe)=0.00312286677907097 ~ 3×10^{-3}` recorded only, with `M_Fe/m_e=55.845 × 1836.15267343` | Scale note is treated as a dual-ω evaluation or as Q-EP1 close |
| Window tags | `freq_window_tag=electron_migdal` vs `ion_phonon_dual_omega` | Electron sector is tagged as ion/phonon dual-ω, or the reverse |
| Window non-mixing | Electron Migdal and ion/phonon dual-ω stay unmixed. One `ℓ` does not cover both scales | Mapped electron `ω` on the ion reduced axis is treated as an ion dual-ω evaluation, or both windows collapse onto a single `ℓ` flow |
| CS default | `tree_level_stub`. `β=γ=0` | CS leaves the stub as a Q-EP1 precondition |
| Explicit later close | A later Q-EP1 close that names the ticket | This scope note, the verification spec, `K_ep=0`, or the recorded dual-ω scale is treated as Q-EP1 close |

Held CS / EP defaults that this Q-EP1 scope must not lift:

| Field | Holding |
|-------|---------|
| `cs_mode` | `tree_level_stub` |
| `K_ep` | `0` |
| `Γ_ep` | `g` |
| `∂_ℓ Γ_e-ph` | `0` |
| `1_{xfeed,eph}` | `0` |
| `EP_W` / `EP_D` | Opt-in / off |
| Dual-ω | Recorded only |
| `freq_window_tag` | `electron_migdal` vs `ion_phonon_dual_omega`. Unmixed |

A later Q-EP1 window, if ever considered, would still need a named ion dual-ω window, window non-mixing after any later transition, and an explicit ticket close. This note does not issue that window.

---

## 3. Non-equivalence and mass separation

`K_ep=0` and recorded dual-ω do not close Q-EP1, do not establish Migdal closure or SC, and do not mix production mass with Fe mass.

| Holding | What it is | Why this is not Q-EP1 / Migdal / SC closure |
|---------|------------|-----------------------------------------------|
| `K_ep=0` | Held Phase 1 default. Electron–phonon vertex off the default Hedin path | Not Migdal closure, not SC, and not Q-EP1 close |
| Recorded dual-ω | Ion/electron frequency separation scale | A scale note is not a dual-ω evaluation |
| `EP_W` / `EP_D` | Opt-in. Off the M3 default | Default Migdal is not an electron–phonon SC path |
| SCR labels | Moriya-window holdings on the electron reduced axis | An SCR window is not the ion dual-ω window |
| Q-μ5 overlap log | Ion `μ_i` and electron `μ_e` overlap logged only | Overlap log is not a dual-ω window and not Q-EP1 close |
| Q-WT1 / Q-N1 scope notes | Diagnostic WT and unsettled Parquet `s/t/u` | Those notes do not close Q-EP1. This note does not close Q-WT1 or Q-N1 |

Mass separation:

| Mass item | Held value | Fail if |
|-----------|------------|---------|
| Production `ion_mass_ratio` | `1836.15267343` | Production path inherits Fe mass |
| Phase 1 Fe mass | `55.845 × 1836.15267343 = 102539.94604769835 ≈ 1.0253994604769835e+05` | Fe context uses production `1836.15267343` as `M_Fe` |
| Dual-ω scale source | Phase 1 Fe mass supplies `√(m_e/M_Fe)`. It does not open the ion window | Fe mass is written onto the production path, or production mass is used as the dual-ω Fe mass |
| Mixing | Forbidden. Do not mix `production_ion_mass_ratio=1836.15267343` with Fe mass `55.845 × 1836.15267343` | The two masses are treated as interchangeable |
| Q-Fe2 | Document-only confirmation. Live ledger unedited | Mass source is treated as a dual-ω window or as Q-EP1 close |

---

## 4. Residual and guard checks

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `residuals_merged` | `false` | Hedin Mix and Parquet algebraic residuals are merged |
| `na_preserved_as_string` | `true`. `"n/a"` is not numeric `0` | `"n/a"` is rewritten as `0` |
| `allow_promote` | `0` | Auto-promote, or `allow_promote` change from this note |
| `physics_sc_claimed` | `false` | Q-EP1 scope raises PHYSICS / SC |
| `dualres_reads` | `0` | Dual-Res bytes are read as a physics payload |
| `lindhard_jellium_dual_used` | `0` | Jellium is treated as Dual-Res |
| Keldysh | Read-only. Observed dirty porcelain **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` preserved | Keldysh is ingested, written, reverted, or cleaned |
| Dual-Res | Hash / stat only. sha256 `a72071c7…8f3b6`, `0o444`, `2026-11-18 23:03:58 KST` | Seal is opened or rewritten |
| Live ledger | [`open_questions.md`](open_questions.md) unedited | Q-EP1, Q-WT1, or Q-N1 is marked closed in the live ledger from this note |

Recorded residual holdings that this scope note must keep unmerged:

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"` |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |

---

## 5. Downstream / global isolation

This Q-EP1 scope note does not lift T2, AUTH-K3, T3, Q-μ HOLD, Q-N1, or Q-WT1.

| ID / hold | Status after this note | Isolation |
|-----------|------------------------|-----------|
| **Q-EP1** | Live ledger OPEN | This note does not edit [`open_questions.md`](open_questions.md) |
| **Q-N1** | Live ledger OPEN | This note does not close Q-N1 and does not rewrite [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md) |
| **Q-WT1** | Live ledger OPEN | This note does not close Q-WT1 and does not rewrite [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md) |
| T2 **AUTH-K7** | Live ledger OPEN. Unapproved | A Q-EP1 scope record does not close AUTH-K7. [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) is not rewritten |
| T2 **AUTH-K4** | Live ledger OPEN. Unapproved. `chi_spin_retarded` fill forbidden | A Q-EP1 scope record does not fill that slot. [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) is not rewritten |
| T2 **AUTH-K5** | Live ledger OPEN. Unapproved. `spin_polarized=0` | A Q-EP1 scope record does not open `spin_polarized=1` or KBE `n_spin=1`. [`auth_k5_standalone_decision_note.md`](auth_k5_standalone_decision_note.md) is not rewritten |
| T2 | OPEN. Unapproved. Not closed as a whole | Completing a Q-EP1 scope note does not lift T2 |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | Q-EP1 scope is not ingest |
| T3 | `HELD` / `NON-APPROVED` | Q-EP1 scope does not lift T3 |
| Q-μ full `80→0` K ladder | HOLD. `allow_promote=0` | Q-μ5 overlap logs and Q-EP1 scope are not a full ladder pass |
| `physics_sc_claimed` | `false` | This note does not raise it |
| `allow_promote` | `0` | This note does not change it |

Live AUTH-K7, AUTH-K4, AUTH-K5, Q-EP1, Q-WT1, and Q-N1 remain OPEN because [`open_questions.md`](open_questions.md) was not edited.

---

## 6. Remaining holds

| ID / hold | Status |
|-----------|--------|
| Q-EP1 Migdal / dual-ω scope | Recorded. Live Q-EP1 remains OPEN in [`open_questions.md`](open_questions.md) |
| Ion dual-ω window | Unopened. Dual-ω recorded only |
| `K_ep` | `0`. `Γ_ep=g` |
| `∂_ℓ Γ_e-ph` | `0`. `1_{xfeed,eph}=0` |
| `EP_W` / `EP_D` | Opt-in / off |
| Window tags | `electron_migdal` vs `ion_phonon_dual_omega`. Unmixed. Not collapsed onto a single `ℓ` |
| Production mass | `1836.15267343`. Unmixed from Fe mass `55.845 × 1836.15267343` |
| Q-N1 / Q-WT1 | OPEN. Scope notes left intact |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | OPEN. Unapproved. Standalone decision notes left intact |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE` |
| T3 | `HELD` / `NON-APPROVED` |
| Q-μ full `80→0` K ladder | HOLD |
| Residuals | Unmerged. `"n/a"` preserved |
| `physics_sc_claimed` | `false` |
| `allow_promote` | `0` |
| `open_questions.md` / `governance_lock.md` | Unedited |
| `src/` / `tests/` / CMake | Not opened by this note |

---

## 7. Fact / Inference / Proposal

**Fact.** This file records a Q-EP1 Migdal and dual-omega scope note. Status is `Q_EP1_MIGDAL_DUAL_OMEGA_SCOPE`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The note is anchored to [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md), [`k_ep_zero_regression_verification_note.md`](k_ep_zero_regression_verification_note.md), [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md), [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md), [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md), and [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md), after the Q-WT1 Ward–Takahashi scope note at `4ab696c0dbffb3236d45ae4c52e85dac6e7b6dac`. `K_ep=0` and `Γ_ep=g` are held on the default path. `∂_ℓ Γ_e-ph = 0` and `1_{xfeed,eph}=0`. `EP_W` and `EP_D` remain opt-in / off. The ion/phonon dual-ω scale `√(m_e/M_Fe) ~ 3×10^{-3}` is recorded only and is not mixed with electron Migdal windows (`freq_window_tag=electron_migdal` vs `ion_phonon_dual_omega`) or collapsed onto a single `ℓ` flow. `K_ep=0` and recorded dual-ω do not close Q-EP1, do not establish Migdal closure or SC, and do not mix `production_ion_mass_ratio=1836.15267343` with Fe mass `55.845 × 1836.15267343`. Residuals stay unmerged with `"n/a"` preserved. `allow_promote=0`. `physics_sc_claimed=false`. `dualres_reads=0`. `lindhard_jellium_dual_used=0`. Keldysh dirty porcelain observed **46**, prior lock observation **49**. Dual-Res hash / stat only. This note does not lift T2 AUTH-K7 / AUTH-K4 / AUTH-K5, AUTH-K3, T3, Q-μ HOLD, Q-N1, or Q-WT1. Live Q-EP1 remains OPEN because [`open_questions.md`](open_questions.md) was not edited. The Q-N1 / Q-WT1 scope notes and the AUTH-K7 / AUTH-K4 / AUTH-K5 standalone decision notes were left intact. This note does not open `src/` / `tests/` / CMake. No push.

**Inference.** Recording Migdal `K_ep=0` and the dual-ω scale as isolated holdings keeps the electron default path from being reused as an ion dual-ω evaluation, as Migdal closure, or as SC. Keeping production mass `1836.15267343` separate from Fe mass `55.845 × 1836.15267343` keeps the dual-ω Fe context from rewriting the production path.

**Proposal.** Keep live Q-EP1 OPEN until a later explicit ticket close names it. Keep `K_ep=0`. Keep `EP_W` / `EP_D` opt-in. Do not mix electron Migdal and ion/phonon dual-ω windows. Do not collapse those windows onto a single `ℓ`. Do not treat the recorded dual-ω scale as Q-EP1 close. Do not mix production mass with Fe mass. Do not close Q-N1 or Q-WT1. Do not lift T2, AUTH-K3, T3, or Q-μ HOLD. Do not merge residuals or convert `"n/a"` to numeric `0`. Do not raise `physics_sc_claimed`. Do not ingest or write Keldysh. Do not read Dual-Res. Do not edit `open_questions.md` or `governance_lock.md` from this note. Do not rewrite the Q-N1 / Q-WT1 scope notes or the AUTH-K7 / AUTH-K4 / AUTH-K5 standalone decision notes. Do not push this branch from this note.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not close Q-EP1 in the live ledger. [`open_questions.md`](open_questions.md) remains unedited. Live Q-EP1 remains OPEN.
- Does not close Q-N1 or Q-WT1. Those tickets remain OPEN.
- Not Migdal closure. Not SC.
- `K_ep=0` is the held Phase 1 default, not an electron–phonon SC path.
- `EP_W` / `EP_D` remain opt-in. They are not the M3 default path.
- Dual-ω scale is recorded only. Electron Migdal and ion/phonon dual-ω windows stay unmixed and are not collapsed onto a single `ℓ`.
- Production mass `1836.15267343` is not mixed with Fe mass `55.845 × 1836.15267343`.
- Does not lift T2. Live AUTH-K7, AUTH-K4, and AUTH-K5 remain OPEN.
- Does not lift AUTH-K3.
- Does not lift T3.
- Does not lift Q-μ HOLD.
- Does not execute CS-RG flow.
- Does not raise `physics_sc_claimed`.
- Does not push this branch.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Output claim remains `plausibility_only`.
- `allow_promote=0`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, ingest, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
