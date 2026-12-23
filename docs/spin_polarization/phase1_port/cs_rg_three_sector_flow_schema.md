# Phase 1 port — CS-RG three-sector RG flow schema

**Status:** `CS_RG_THREE_SECTOR_FLOW_SCHEMA`. Schema-level CS-RG Hedin–Parquet RG flow equations for the three vertex sectors. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Not a flow run. Not CS one-loop enablement. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`grok_port_report.md`](grok_port_report.md) · [`roadmap.md`](roadmap.md) · [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md) · [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md) · [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md) · [`q_mu_80_to_0k_pre_audit_checklist.md`](q_mu_80_to_0k_pre_audit_checklist.md) · [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md)  
**Authored:** 2026-12-23

---

## 0. Schema header

| Field | Value |
|-------|-------|
| `schema_id` | `CS-RG-THREE-SECTOR-FLOW-SCHEMA-001` |
| Live item | Schema-level CS-RG Hedin–Parquet RG flow for vertex sectors `ee`, `e_ph`, `ph_ph` |
| Live owner | This document only. Live AUTH / Q tickets stay in [`open_questions.md`](open_questions.md) and are left unedited |
| Prior port design | [`grok_port_report.md`](grok_port_report.md) §2. CS default `tree_level_stub`. One-loop / flow is a separate flag, default off |
| Prior M3 holding | [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md). `cs=tree_level_stub`. `K_ep=0`. `wt_projection=0` |
| Prior T2 standalone criteria | [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md) at `eb5f480cfe2c4088e43bb5f0c7de6f86c090d018`. `T2_STANDALONE_REVIEW_CRITERIA` |
| `status` | `CS_RG_THREE_SECTOR_FLOW_SCHEMA` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Flow executed | No. This schema does not run CS-RG flow |
| CS default | `tree_level_stub`. Fields unchanged. `β=γ=0` |

This packet records schema-level CS-RG Hedin–Parquet RG flow equations for the three vertex sectors after the T2 standalone review criteria note at `eb5f480cfe2c4088e43bb5f0c7de6f86c090d018`. The equations name drivers, opt-in cross-feedback, metadata, and integration blockers. They do not enable CS one-loop, do not mix electron and ion/phonon scales, and do not claim PHYSICS / SC. Live AUTH and Q-item text stays owned by [`open_questions.md`](open_questions.md). This schema does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this schema | `eb5f480cfe2c4088e43bb5f0c7de6f86c090d018` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res. Dual-Res verification for this schema is hash and stat only. Paths in this document are repository-relative. Keldysh CS-RG notes, if cited, are read-only context. They are not ingested into this port.

---

## 2. Current Phase 1 CS holding

| Holding | Current record | Why this schema is not a flow run |
|---------|----------------|-----------------------------------|
| CS production default | `tree_level_stub=true`. `β=γ=0`. Fields unchanged | Schema names later flow equations. Current loop does not integrate them |
| One-loop / flow flag | Separate flag. Default off | Enabling that flag is a later, separately directed implementation step |
| Migdal | `K_ep=0`. `Γ_ep=g` | Electron–phonon vertex stays frozen on the default path |
| `EP_W` / `EP_D` | Opt-in. Off the M3 default path | Opt-in embedding is not default CS-RG flow |
| WT | Diagnostic only. Projection off | A WT residual drop is not CS-RG closure |
| Parquet | Opt-in smoke. Label `SMOKE_OUTER_PARQUET` | Algebraic residuals are not Parquet SC |
| Labels | `HEDIN_SK_BASELINE` and `SMOKE_OUTER_PARQUET` stay unmerged. `PHYSICS_SC` stays false | A schema equation is not a convergence label |

Phase 1 currently leaves vertices at the CS stub. This schema does not change that holding.

---

## 3. Three vertex sectors and schema equations

The three sectors are electron–electron, electron–phonon, and phonon–phonon. Flow is written in the CS-RG parameter `ℓ` (equivalently a named cutoff `Λ`). Each sector keeps its own frequency-window tag. Cross-feedback terms are opt-in and isolated on the default path.

Drivers named by this schema:

| Driver | Role |
|--------|------|
| `W_eff` | Effective screened electron interaction on the electron Migdal window. Default Hedin charge path. Not a Dual-Res object |
| `D_ph` | Ion / phonon propagator on the ion/phonon dual-ω window. Default `K_ep=0` leaves this driver off the electron Migdal vertex |
| `G_σ` | Spin-resolved electron Green function. Majority / minority remain species-local. No `spin_degeneracy=2` reapplication onto spin blocks |

### 3.1 Sector `ee` — `∂_ℓ Γ_ee`

Main driver: `W_eff` with `G_σ` on the electron Migdal window.

\[
\partial_\ell \Gamma_{ee}
=
\beta_{ee}[\Gamma_{ee}, W_{\mathrm{eff}}, G_\sigma]
+ \mathbf{1}_{\mathrm{xfeed},ee}
\, \chi_{ee\leftarrow e\text{-}ph}[\Gamma_{e\text{-}ph}, D_{ph}, G_\sigma]
\]

| Term | Default holding |
|------|-----------------|
| `β_ee[Γ_ee, W_eff, G_σ]` | Named electron-window driver. Current CS stub leaves `Γ_ee` unchanged, so the integrated default is `∂_ℓ Γ_ee = 0` |
| `χ_ee←e-ph` | Opt-in / isolated. `1_{xfeed,ee}=0` on the Phase 1 default path because `K_ep=0` |
| Frequency window | `freq_window_tag=electron_migdal` |
| Forbidden reuse | Do not treat a Hedin Mix residual drop, a Parquet algebraic residual, or a Kim–Moriya kernel value as `∂_ℓ Γ_ee` evidence |

### 3.2 Sector `e_ph` — `∂_ℓ Γ_e-ph`

Main drivers: `G_σ` and `D_ph`, with `W_eff` only as an opt-in electron-side dressing. Default Migdal freezes `Γ_e-ph = g`.

\[
\partial_\ell \Gamma_{e\text{-}ph}
=
\beta_{e\text{-}ph}[\Gamma_{e\text{-}ph}, G_\sigma, D_{ph}]
+ \mathbf{1}_{\mathrm{xfeed},eph}
\, \chi_{eph\leftarrow ee}[\Gamma_{ee}, W_{\mathrm{eff}}, G_\sigma]
+ \mathbf{1}_{\mathrm{xfeed},eph}
\, \chi_{eph\leftarrow phph}[\Gamma_{ph\text{-}ph}, D_{ph}]
\]

| Term | Default holding |
|------|-----------------|
| `β_e-ph` | Named only. Default `K_ep=0` keeps `Γ_e-ph = g` and `∂_ℓ Γ_e-ph = 0` on the M3 path |
| `χ_eph←ee` / `χ_eph←phph` | Opt-in / isolated. `1_{xfeed,eph}=0` on the Phase 1 default path |
| `EP_W` / `EP_D` | Explicit opt-in only. Static embedding is not default CS-RG flow and is not Q-EP1 close |
| Frequency window | Electron Migdal tag and ion/phonon dual-ω tag stay separate. One `ℓ` does not cover both scales |
| Dual-ω | `√(m_e/M_Fe)=0.00312286677907097~3×10^{-3}` remains recorded only |

### 3.3 Sector `ph_ph` — `∂_ℓ Γ_ph-ph`

Main driver: `D_ph` on the ion/phonon dual-ω window. Electron `G_σ` and `W_eff` enter only through opt-in cross-feedback.

\[
\partial_\ell \Gamma_{ph\text{-}ph}
=
\beta_{ph\text{-}ph}[\Gamma_{ph\text{-}ph}, D_{ph}]
+ \mathbf{1}_{\mathrm{xfeed},phph}
\, \chi_{phph\leftarrow eph}[\Gamma_{e\text{-}ph}, G_\sigma, D_{ph}]
\]

| Term | Default holding |
|------|-----------------|
| `β_ph-ph` | Named only on the ion/phonon window. Default electron Migdal path does not open this sector |
| `χ_phph←eph` | Opt-in / isolated. `1_{xfeed,phph}=0` on the Phase 1 default path |
| Frequency window | `freq_window_tag=ion_phonon_dual_omega` |
| Mass | Phase 1 Fe mass `55.845 × 1836.15267343` supplies the dual-ω scale. It does not replace production `ion_mass_ratio=1836.15267343` |

### 3.4 Isolation rule

\[
\mathbf{1}_{\mathrm{xfeed},ee}
=
\mathbf{1}_{\mathrm{xfeed},eph}
=
\mathbf{1}_{\mathrm{xfeed},phph}
=
0
\quad\text{on the Phase 1 default path.}
\]

A later opt-in, if ever directed, still keeps electron Migdal and ion/phonon dual-ω windows tagged separately. Cross-feedback does not create a single flow variable across those scales. Current CS `tree_level_stub` keeps all three `∂_ℓ` holdings at the unchanged-field default.

---

## 4. Schema metadata fields

| Field | Required value / allowed set | Current holding |
|-------|------------------------------|-----------------|
| `sector_id` | `ee` \| `e_ph` \| `ph_ph` | Named. No sector flow is executed |
| `flow_param` | `ell` / `Lambda` | Named schema parameters. Not a live integrator state |
| `claim_mode` | `plausibility_only` | Held |
| `freq_window_tag` | `electron_migdal` vs `ion_phonon_dual_omega` | Windows stay unmixed |
| `mass_ratio_policy` | `production_ion_mass_ratio=1836.15267343` non-mixing with Fe mass `55.845 × 1836.15267343` | Held |
| `q_zero_reject_first` | `true` | Held. Reject `q=0` before `q_floor` and before `δ_μ` |
| `q_floor` | `1.0e-4` | Stage 0 floor after rejection. Not a continuum WT `q→0` relation |
| `omega_near_mu_delta` | `0.05` | `ω≈μ` pre-block. Not Q-μ full-ladder close |
| `residuals_merged` | `false` | Hedin Mix and Parquet algebraic residuals stay unmerged |
| `na_preserved_as_string` | `true` | `"n/a"` stays a string. Not numeric `0` |
| `allow_promote` | `0` | Held. Auto-promote forbidden |
| `physics_sc_claimed` | `false` | Held |
| `dualres_reads` | `0` | Held. Dual-Res verification remains hash / stat only |
| `lindhard_jellium_dual_used` | `0` | Held |
| `cs_mode` | `tree_level_stub` | Held on the Phase 1 default path |
| `K_ep` | `0` | Held. M3 throws if `K_ep != 0` |
| `wt_projection` | `false` | Held. Diagnostic only |
| `cross_feedback` | `isolated` on the default path | Opt-in only |

Example schema record, not a live run:

```text
schema=cs_rg_three_sector_flow_v1
sector_id=ee
flow_param=ell
claim_mode=plausibility_only
freq_window_tag=electron_migdal
mass_ratio_policy=production_ion_mass_ratio=1836.15267343_non_mixing_with_fe_mass
q_zero_reject_first=true
q_floor=1.0e-4
omega_near_mu_delta=0.05
residuals_merged=false
na_preserved_as_string=true
allow_promote=0
physics_sc_claimed=false
dualres_reads=0
lindhard_jellium_dual_used=0
cs_mode=tree_level_stub
K_ep=0
wt_projection=false
cross_feedback=isolated
```

A matching `e_ph` or `ph_ph` record would change only `sector_id` and the matching `freq_window_tag`. It would still keep `claim_mode=plausibility_only`, `allow_promote=0`, `physics_sc_claimed=false`, and `dualres_reads=0`.

---

## 5. Integration blockers

The following blockers remain in force. Listing the schema equations does not clear them.

| Blocker | Required holding |
|---------|------------------|
| No single flow variable across scales | Electron Migdal `ℓ` / `Λ` and ion/phonon dual-ω `ℓ` / `Λ` stay separate. One cutoff does not cover both windows |
| AUTH-K7 | No `spin_degeneracy=2` reapplication onto spin blocks. No `g_s` added to `evaluate_lindhard`. `G_σ` stays per spin |
| AUTH-K5 | Do not conflate Q-Fe1 caller inputs `ζ`, `Δ`, and occupancy with `spin_polarized=1` or KBE `n_spin=1` enablement |
| AUTH-K4 | Do not fill `chi_spin_retarded` with jellium SCR / Hedin or Q-Fe1 smoke seeds as a CS-RG payload |
| Q-μ | Do not lift Q-μ `HOLD`. Do not treat the pre-block, `T=0` run, S6 CTest, or pre-audit checklist as full-ladder closure |
| Q-WT1 | Do not close Q-WT1. WT stays diagnostic. Projection stays off |
| Q-N1 | Do not close Q-N1. Continuum Parquet `s/t/u` definition remains unsettled |
| Q-EP1 | Do not close Q-EP1. `K_ep=0`. Dual-ω remains recorded only |
| AUTH-K3 | Remains `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | AUTH-K7 / AUTH-K4 / AUTH-K5 remain OPEN and unapproved |
| T3 | Remains `HELD` / `NON-APPROVED` |
| Residuals | Unmerged. `"n/a"` preserved as a string |
| External writes | No Keldysh writes / ingest / reverts / cleans. No Dual-Res physics reads. `dualres_reads=0` |
| Kernel / production | Four-argument `evaluate_lindhard` unchanged. Production mass `1836.15267343` unchanged. `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` default |

---

## 6. Remaining holds

| ID / hold | Status |
|-----------|--------|
| CS-RG three-sector schema | Recorded. Not executed |
| CS default | `tree_level_stub` |
| Q-μ full `80→0` K ladder | HOLD. `allow_promote=0` |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN. Unapproved |
| T3 | `HELD` / `NON-APPROVED` |
| Residuals | Unmerged. `"n/a"` preserved |
| `physics_sc_claimed` | `false` |
| `open_questions.md` / `governance_lock.md` | Unedited |
| `src/` / `tests/` / CMake | Not opened by this schema |

---

## 7. Fact / Inference / Proposal

**Fact.** This file records a CS-RG three-sector RG flow schema. Status is `CS_RG_THREE_SECTOR_FLOW_SCHEMA`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The schema sits after the T2 standalone review criteria note at `eb5f480cfe2c4088e43bb5f0c7de6f86c090d018`. It names `∂_ℓ Γ_ee`, `∂_ℓ Γ_e-ph`, and `∂_ℓ Γ_ph-ph` with main drivers `W_eff`, `D_ph`, and `G_σ`, and with opt-in / isolated cross-feedback. Metadata fields include `sector_id`, `flow_param`, `claim_mode=plausibility_only`, `freq_window_tag`, `mass_ratio_policy`, `q_zero_reject_first=true`, `q_floor=1.0e-4`, `omega_near_mu_delta=0.05`, `residuals_merged=false`, `na_preserved_as_string=true`, `allow_promote=0`, `physics_sc_claimed=false`, and `dualres_reads=0`. Phase 1 CS remains `tree_level_stub`. `K_ep=0`. The flow was not executed. Integration blockers keep electron and ion/phonon scales on separate flow variables, forbid `spin_degeneracy=2` reapplication on spin blocks, forbid conflating Q-Fe1 `ζ` / `Δ` / occupancy with AUTH-K5 enablement, and leave Q-μ HOLD, Q-WT1 / Q-N1 / Q-EP1 OPEN, AUTH-K3 deferred, T2 OPEN, and T3 HELD. Keldysh dirty porcelain observed **46**, prior lock observation **49**. Dual-Res seal held. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. This schema does not open `src/` / `tests/` / CMake. No push.

**Inference.** Naming three-sector CS-RG equations at schema level keeps the current CS stub, Migdal freeze, and unmixed frequency windows from being reused as a dressed Hedin–Parquet RG result. Isolated cross-feedback keeps `Γ_ee`, `Γ_e-ph`, and `Γ_ph-ph` from collapsing onto one flow variable.

**Proposal.** Keep CS as `tree_level_stub`. Do not execute the named flow. Do not enable CS one-loop from this schema. Do not mix electron Migdal and ion/phonon dual-ω windows. Do not raise `K_ep` from `0`. Do not reapply `spin_degeneracy=2` onto spin blocks. Do not conflate Q-Fe1 inputs with AUTH-K5. Do not lift Q-μ HOLD, Q-WT1, Q-N1, Q-EP1, AUTH-K3, T2, or T3. Do not merge residuals or convert `"n/a"` to numeric `0`. Do not raise `physics_sc_claimed`. Do not ingest or write Keldysh. Do not read Dual-Res. Do not edit `open_questions.md` or `governance_lock.md`. Do not push this branch from this schema.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a CS-RG flow run. Not CS one-loop enablement.
- Current Phase 1 CS remains `tree_level_stub`. Vertices stay unchanged on the default path.
- `K_ep=0` and recorded dual-ω are not Migdal closure and not Q-EP1 close.
- Electron Migdal and ion/phonon dual-ω windows stay unmixed. No single flow variable covers both scales.
- Cross-feedback stays opt-in / isolated on the default path.
- Does not lift Q-μ HOLD.
- Does not close Q-WT1, Q-N1, or Q-EP1.
- Does not lift AUTH-K3, T2, or T3.
- Does not authorize `physics_sc_claimed=true`.
- Does not change `allow_promote=0`.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Q-Fe1 `ζ` / `Δ` / occupancy are not AUTH-K5 enablement flags.
- Spin blocks do not reapply `spin_degeneracy=2`.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, ingest, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
- This schema does not push this branch.
