# Phase 1 port — Q-WT1 / Q-N1 / Q-EP1 verification spec draft

**Status:** `Q_WT1_N1_EP1_DOC_SPEC_DRAFT`. Pre-closure verification items and pass criteria for Q-WT1, Q-N1, and Q-EP1. `claim: plausibility_only`. `physics_sc_claimed=false`. Not a Q-item close. Not T3 lift. Not Q-μ HOLD lift. Not execution. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`q_wt1_ward_takahashi_design_review.md`](q_wt1_ward_takahashi_design_review.md) · [`q_n1_continuum_parquet_design_review.md`](q_n1_continuum_parquet_design_review.md) · [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md) · [`t3_physics_preconditions_hold_note.md`](t3_physics_preconditions_hold_note.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md)  
**Authored:** 2026-12-23

---

## 0. Spec header

| Field | Value |
|-------|-------|
| `spec_id` | `Q-WT1-N1-EP1-VERIFICATION-SPEC-001` |
| Live tickets | Q-WT1, Q-N1, Q-EP1 |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited |
| Prior Q-WT1 design | [`q_wt1_ward_takahashi_design_review.md`](q_wt1_ward_takahashi_design_review.md). `Q_WT1_DESIGN_REVIEW_OPEN` |
| Prior Q-N1 design | [`q_n1_continuum_parquet_design_review.md`](q_n1_continuum_parquet_design_review.md). `Q_N1_DESIGN_REVIEW_OPEN` |
| Prior Q-EP1 design | [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md). `Q_EP1_DESIGN_REVIEW_OPEN` |
| Prior T3 physics hold | [`t3_physics_preconditions_hold_note.md`](t3_physics_preconditions_hold_note.md). `T3_PHYSICS_PRECONDITIONS_UNMET_HOLD` |
| `status` | `Q_WT1_N1_EP1_DOC_SPEC_DRAFT` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Execution | None. This spec does not run verification |
| Ticket rewrite | None. This spec does not close Q-WT1, Q-N1, or Q-EP1 |

This packet drafts the pre-closure verification items and pass criteria for Q-WT1, Q-N1, and Q-EP1 after the T3 unmet physics-preconditions hold note. Live Q-item text stays owned by [`open_questions.md`](open_questions.md). This spec does not edit that ledger or [`governance_lock.md`](governance_lock.md). Listing pass criteria does not close the tickets and does not execute the checks.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this spec | `d56cd9e4de05dc2675a894ca119fcad4195868c7` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `5861f7e713d7f07bd645f721f92862c835d413e7` |
| Keldysh dirty porcelain | **46** observed. Untracked `artifacts/22_38_d5_live_work/` still present. Read-only. Not reverted, cleaned, or overwritten. Prior lock observation was **49** |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res. Dual-Res verification for this spec is hash and stat only. Paths in this document are repository-relative.

---

## 2. Current OPEN status

| ID | Live question | Current holding | Why this spec is not a close |
|----|---------------|-----------------|------------------------------|
| **Q-WT1** | Continuum WT `q=0` limit and `q_floor`, designed together with the Stage 0 `q=0` ban | OPEN. WT diagnostic. Projection off. Reject `q=0` first. `q_floor=1.0e-4` after rejection | Design review named the gap. This spec names verification items. Neither is the continuum `q→0` design |
| **Q-N1** | Jellium-bubble definition of continuum Parquet `s/t/u`. 676 channel names only. Device GE forbidden | OPEN. Smoke bubbles and algebraic residuals recorded. Definition unsettled | Algebraic smoke is not a definition. This spec names convergence criteria without defining the bubble |
| **Q-EP1** | Fe ion dual-ω window | OPEN. Phase 1 default Migdal on the electron window. `K_ep=0`. Dual-ω recorded only | Recording the scale is not a dual-ω evaluation. This spec names later transition criteria without opening `K_ep` |

Live [`open_questions.md`](open_questions.md) still lists Q-WT1, Q-N1, and Q-EP1 as OPEN. A later explicit ticket close that names the ticket remains required after any future verification.

---

## 3. Q-WT1 pre-closure verification items and pass criteria

Q-WT1 remains OPEN. WT stays diagnostic. Projection stays off. The items below are pre-closure checks. Passing a diagnostic item does not close Q-WT1.

### 3.1 Held diagnostic rules

| Item | Held rule | Fail if |
|------|-----------|---------|
| WT mode | Diagnostic only. Phase 1 Hedin default `wt_projection=false`. M3 throws if projection is requested. Recorded stamps hold `wt_projection=0` | Projection is turned on, or a diagnostic stamp is treated as a Ward identity |
| `q=0` ban | Stage 0 card: a value computed at `q=0` is not card state because the kernel divides by `q` | Kernel is evaluated at `q=0`, or a stored `q=0` result is treated as `-1` card state |
| Reject order | Reject `q=0` first. Then apply `q_floor`. Then apply `δ_μ` | Floor or pre-block is applied before the `q=0` reject |
| `q_floor` | Stage 0 `kk_q_floor_stage0=1.0e-4` after rejection. Mesh floor `kk_q_mesh_min=0.1` sits above that sample | `q_floor` is treated as the continuum WT `q→0` relation |
| `omega_near_mu_blocked` | Evaluation-point pre-block with `δ_μ=0.05`. Not `q_floor` | Pre-block log is treated as Q-WT1 close |
| Continuum approach | Stage 0 card approaches the static value by `τ→0`, `γ=1`, `ω=0`, then `q̄→0` | Evaluation at `q=0` is substituted for that limit |

### 3.2 Conservation mapping

A later Q-WT1 verification, if executed under a separate directive, would still need a named conservation mapping. Listing it here does not execute it and does not close Q-WT1.

| Mapping item | Required later statement | Current holding |
|--------------|--------------------------|-----------------|
| Density / current pair | Name which Lindhard bubble and vertex enter the continuum WT relation as `q→0` | Not named. Diagnostic WT is not that mapping |
| `q_floor` role | Name whether `q_floor` is only numerical avoidance or a named WT cutoff, and how it meets the Stage 0 ban | Currently numerical avoidance after reject |
| Coulomb softening | Softening `0.01` stays out of the bubble `q̄→0` limit | Held |
| Residual drop | A decrease of `residual_after` remains diagnostic | Held. Residual drop is not current-conservation proof |
| Goldstone / Stage 3 | Static transverse Exit (`q→0`, `ω=0`, transverse gap `0`) stays a locked Stage 3 holding | Phase 1 WT diagnostic does not reopen or close that Exit |
| Intersection SCR | Both species-local coordinates inside `0 < q_bar_σ <= 0.25` and `0 <= omega_bar_σ <= 0.15` after `|ζ| <= 0.2` | Window membership only. Not a WT identity. Minority remaps at `IG-EDGE-Q` / `IG-EDGE-W` / `IG-CORNER` stay `outside SCR control` |

### 3.3 Regression and comparison rules

| Rule | Pass criterion | Non-pass |
|------|----------------|----------|
| Existing kernel regression | Four-argument `evaluate_lindhard` unchanged. Stage 0 card values unchanged | Signature widening or card rewrite |
| Floor samples | `IG-FLOOR-00` / `IG-FLOOR-05` at `q_bar=1.0e-4`, `omega_bar=0` remain plausibility kernel records | Treating floor samples as the Stage 0 `q→0` card |
| Comparison labels | WT diagnostic numbers stay unlabeled as PHYSICS / SC | Raising `physics_sc_claimed` from a WT residual |
| Residual firewall | Hedin Mix and Parquet algebraic residuals stay unmerged. `"n/a"` stays a string | Merging residuals or rewriting `"n/a"` as `0` |
| Explicit later close | A later Q-WT1 close that names the ticket after the conservation mapping is recorded | This spec, a residual drop, Gate 2 PASS, or intersection labels |

---

## 4. Q-N1 pre-closure verification items and pass criteria

Q-N1 remains OPEN. Continuum Parquet `s/t/u` still needs a jellium-bubble definition. The items below are pre-closure checks. Algebraic smoke passage does not close Q-N1.

### 4.1 Continuum Parquet definition items

| Item | Required later statement | Current holding |
|------|--------------------------|-----------------|
| Named `t` bubble | Define which Fe-jellium Lindhard bubble is the continuum transfer channel | Smoke assigns majority bubble at `(q_bar, omega_bar)`. That assignment is not the definition |
| Named `s` bubble | Define which Fe-jellium Lindhard bubble is the continuum pair channel | Smoke assigns majority bubble at `omega_bar=0`. That sample is not the definition |
| Named `u` bubble | Define which Fe-jellium bubble is the continuum exchange / transverse channel | Smoke uses the Phase 1 transverse channel. That diagnostic bubble is not the definition |
| Channel-name rule | Take 676 channel names only. Device GE forbidden | Held |
| Species-local reduction | Majority / minority / ion bubbles use species-local `τ` from species `E_F`. `k_{Fσ}` from spin density | Held on the smoke path. Occupancy remains a Q-Fe1 caller input |
| Continuum `norb` | `phase1_default_norb=1`. `norb==8` construction rejected | Held |
| No 676 Outer | `forbidden_device_outer_super=676` | Held |
| AUTH-K6 | No `Π₄` / 676 comparison or benchmark contract | AUTH-K6 remains `HELD` / `NON-APPROVED` |

### 4.2 Discretization and cutoff convergence criteria

A later Q-N1 verification, if executed under a separate directive, would still need convergence checks. Listing them here does not run them and does not close Q-N1.

| Criterion | Pass condition | Fail / non-close |
|-----------|----------------|------------------|
| Continuum vs mesh | Named bubble definition is independent of a single smoke sample `q_bar=0.50`, `omega_bar=0.30` | One out-of-grid sample treated as the definition |
| `q` cutoff | `q=0` remains rejected. `q_floor` remains numerical avoidance unless a named Q-N1 cutoff is recorded | Flooring treated as the jellium-bubble definition |
| Frequency cutoff | Electron Migdal default window stays separate from any later Parquet frequency mesh | Mixing ion dual-ω or Q-μ windows into the Parquet definition |
| Species split | Majority / minority definitions remain species-local at `ζ≠0` | Unpolarized `fermi_wavevector_from_rs` used as `k_{Fσ}` |
| Mesh refinement | A later recorded mesh sequence shows the named bubble approaching a stated continuum value | Finite smoke bubbles without a named limit |
| `norb` / Outer | Continuum `norb=1`. No 676 Device Outer | `norb==8` lock or Device Outer port |

### 4.3 Non-conflict with unmerged algebraic residuals

| Holding | Required non-conflict | Forbidden reuse |
|---------|----------------------|-----------------|
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Machine residuals. `r_schur<1e-8` is an algebraic smoke gate | Treating those numbers as Parquet SC or as the jellium-bubble definition |
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"` | Merging Mix residuals into the Parquet track |
| This-run in-grid | Residuals `"n/a"` because Mix / Schur were not executed | Rewriting `"n/a"` as numeric `0` |
| `"n/a"` | String preserved | Using `"n/a"` as a convergence pass |
| Label firewall | `SMOKE_OUTER_PARQUET` stays cross-unlabeled from `HEDIN_SK_BASELINE` | Raising `physics_sc_claimed` from algebraic residuals |

Q-N1 verification must not conflict with this residual firewall. A definition close, if later recorded, still leaves residuals unmerged unless a separate residual directive says otherwise. This spec does not issue that directive.

---

## 5. Q-EP1 pre-closure verification items and pass criteria

Q-EP1 remains OPEN. Phase 1 default remains Migdal on the electron window with `K_ep=0`. Dual-ω is recorded only. The items below are pre-closure checks. Holding `K_ep=0` does not close Q-EP1.

### 5.1 Held Migdal / dual-ω rules

| Item | Held rule | Fail if |
|------|-----------|---------|
| `K_ep` | Default `K_ep=0`. M3 Hedin throws if `K_ep != 0`. S7 stamp holds `K_ep=0` | Non-zero `K_ep` is enabled on the default path, or `K_ep=0` is treated as Migdal / SC closure |
| `EP_W` / `EP_D` | Opt-in. Off the M3 default path | Opt-in paths treated as the default electron-phonon SC path |
| Dual-ω scale | `√(m_e/M_Fe)=0.00312286677907097~3×10^{-3}` with `M_Fe/m_e=55.845 × 1836.15267343` | Scale note treated as a dual-ω evaluation or as Q-EP1 close |
| Window non-mixing | Electron ω and ion ω windows stay unmixed. Static `EP_D` must not mix those windows | Mapped electron `ω` on the ion reduced axis treated as an ion dual-ω evaluation |
| Q-μ5 overlap | Ion `μ_i` and electron `μ_e` overlap on the absolute axis is logged only | Overlap log treated as a dual-ω window or as Q-EP1 close |
| SCR labels | Intersection / smoke SCR labels remain Moriya-window holdings on the electron reduced axis | SCR window treated as the ion dual-ω window |

### 5.2 Non-zero transition, causality, and sum-rule criteria

A later Q-EP1 verification, if a non-zero transition is ever authorized, would still need the following. Listing them here does not authorize `K_ep != 0` and does not close Q-EP1.

| Criterion | Required later statement | Current holding |
|-----------|--------------------------|-----------------|
| Named ion dual-ω window | Name the ion reduced `(q_bar_i, omega_bar_i)` window, including how ion `E_F` and `M_Fe` enter that reduction | No ion dual-ω window is opened |
| Non-zero transition | If `K_ep` is later allowed to leave `0`, name the authorized path, the window, and the stamp that records the transition | Default remains `K_ep=0`. This spec does not open the transition |
| Causality | Retarded electron-phonon objects remain causal. `DX=C` contract retained. No `(I−K)^{-1}` / `log-det` / SDet claims | Held Phase 1 contract. Not an EP causality proof |
| Sum rule | Name the electron and ion spectral / density sum-rule checks that a non-zero EP path must hold | Not recorded. Dual-ω scale is not a sum-rule check |
| Window non-mixing after transition | Electron and ion ω windows remain unmixed even if a later ion window opens | Held |
| Explicit later close | A later Q-EP1 close that names the ticket | Not recorded. Live ledger unedited |

### 5.3 `production_ion_mass_ratio=1836.15267343` consistency

| Mass item | Held value | Consistency rule |
|-----------|------------|------------------|
| Production `ion_mass_ratio` | `1836.15267343` | Unchanged. Hydrogen / production path stays on this value |
| Phase 1 Fe mass | `55.845 × 1836.15267343 = 102539.94604769835 ≈ 1.0253994604769835e+05` | Lives only in the Phase 1 context. Supplies the dual-ω scale. Does not open the ion window |
| Fail if production mass is the Fe value | Production path must not inherit `M_Fe` | Mixing production `1836.15267343` with Phase 1 Fe mass fails the mass-source rule |
| Fail if Fe mass is the hydrogen value | Phase 1 Fe context must not use production `1836.15267343` as `M_Fe` | S5 gate already fails if the Fe mass is the hydrogen value `1836` |
| Q-Fe2 | Document-only confirmation. Live ledger unedited | Mass source is not a dual-ω window and does not close Q-EP1 |

---

## 6. Shared guardrails

| Guardrail | Holding |
|-----------|---------|
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest. This spec is decoupled from AUTH-K3 |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | OPEN. Unapproved. No `spin_degeneracy=2` reapplication. No `chi_spin_retarded` fill. No `spin_polarized=1` or KBE `n_spin=1` |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN. This spec does not lift T3 |
| Q-μ `80→0 K` | HOLD. Pre-block, `T=0` numeric run, and S6 CTest are not a full ladder pass. `allow_promote=0` |
| Q-Fe1–Q-Fe3 | Document-only records. Live ledger unedited |
| Q-WT1 / Q-N1 / Q-EP1 | Remain OPEN after this spec |
| Residuals | Unmerged. `"n/a"` preserved as a string |
| Keldysh | Read-only. Observed dirty porcelain **46**. Untracked `artifacts/22_38_d5_live_work/` preserved. Prior lock observation **49**. Not reverted, cleaned, or overwritten |
| Dual-Res | Sealed. sha256 `a72071c7…8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. `dualres_reads=0` |
| `lindhard_jellium_dual_used` | `0` |
| `physics_sc_claimed` | `false` |
| `src/` / `tests/` / CMake | Not opened by this spec |
| `open_questions.md` / `governance_lock.md` | Unedited |
| Push | None |

---

## 7. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| Q-μ full ladder | HOLD |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN. Unapproved |
| T3 | `HELD` / `NON-APPROVED` |
| `physics_sc_claimed` | `false` |

---

## 8. Fact / Inference / Proposal

**Fact.** This file records a Q-WT1 / Q-N1 / Q-EP1 verification spec draft. Status is `Q_WT1_N1_EP1_DOC_SPEC_DRAFT`. Claim is `plausibility_only`. `physics_sc_claimed=false`. Q-WT1 remains OPEN with WT diagnostics only and projection off. Q-N1 remains OPEN with the continuum Parquet definition unsettled. Q-EP1 remains OPEN with `K_ep=0` and dual-ω recorded only. Pre-closure verification items and pass criteria are named for WT conservation mapping and regression / comparison rules, Parquet definition plus discretization / cutoff convergence, residual non-conflict with `"n/a"` preserved, and EP non-zero transition / causality / sum-rule checks plus production ion-mass consistency. This spec does not execute those checks and does not close the tickets. AUTH-K3 remains `DEFERRED_OUT_OF_SCOPE`. T2 AUTH-K7 / AUTH-K4 / AUTH-K5 remain OPEN and unapproved. T3 remains `HELD` / `NON-APPROVED`. Q-μ `80→0 K` remains HOLD. Q-Fe1–Q-Fe3 remain document-only records. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. This spec does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **46**, with untracked `artifacts/22_38_d5_live_work/` preserved. Dual-Res seal held. `dualres_reads=0`. No execution. No push.

**Inference.** Naming pre-closure pass criteria keeps WT diagnostics, algebraic Parquet residuals, and `K_ep=0` from being reused as ticket closes. The three tickets remain independent: a WT diagnostic drop is not a Parquet definition, and a recorded dual-ω scale is not an ion-window evaluation.

**Proposal.** Keep Q-WT1, Q-N1, and Q-EP1 OPEN. Do not execute the named verification checks from this spec. Do not turn WT projection on. Do not treat algebraic residuals as Parquet SC. Do not raise `K_ep` from `0`. Do not lift T3 or Q-μ HOLD. Do not authorize `physics_sc_claimed=true`. Do not ingest into Keldysh. Do not read Dual-Res. Do not repair Keldysh. Do not edit `open_questions.md` or `governance_lock.md`. Do not push this branch from this spec.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not close Q-WT1, Q-N1, or Q-EP1.
- Does not lift T3.
- Does not lift Q-μ `80→0 K` HOLD.
- Does not authorize `physics_sc_claimed=true`.
- Does not trigger execution of the named verification checks.
- Does not push this branch.
- WT projection stays off. Diagnostic WT is not a Ward identity.
- Algebraic Parquet residuals are not a jellium-bubble definition.
- `K_ep=0` and recorded dual-ω are not Migdal closure.
- Production `ion_mass_ratio=1836.15267343` stays separate from Phase 1 Fe mass.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN and unapproved. T3 remains HELD / NON-APPROVED.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
