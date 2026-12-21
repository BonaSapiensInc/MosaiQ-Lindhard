# Phase 1 port — Kim–Moriya comparison procedure

**Status:** `PROCEDURE_SPECIFIED`. Non-executing pre-run procedure. Not a comparison result. Not PHYSICS / SC. Not an AUTH close.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_comparison_spec.md`](kim_moriya_comparison_spec.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md) · [`../00_design_plan.md`](../00_design_plan.md)  
**Authored:** 2026-12-21

---

## 0. Procedure header

| Field | Value |
|-------|-------|
| `procedure_id` | `KM-COMPARISON-PROCEDURE-001` |
| `status` | `PROCEDURE_SPECIFIED` |
| Builds on | [`kim_moriya_comparison_spec.md`](kim_moriya_comparison_spec.md), [`input_and_residual_criteria.md`](input_and_residual_criteria.md) |
| Comparison run | Not executed by this document |
| `physics_sc_claimed` | `false` |

This file defines the pre-execution procedure for a later physical-plausibility audit against Kim–Moriya theory. It does not run that audit. It does not rewrite the Kim–Moriya verdict or Stage 0–5 Exit rules in [`../00_design_plan.md`](../00_design_plan.md). It does not close Q items.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this procedure | `42d26f64bb6ccbfe3a20aa259eca9f443107674c` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Prior local observations | `a33c7584ffd1bf0162f5ebee86f7081a70d04d45`, `c661a8c6450a693f4c5ffe38c21665b7ed9866da` |
| Keldysh dirty porcelain | **48**. Read-only. Not reverted, cleaned, or overwritten |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Kim–Moriya here is the jellium design in [`../00_design_plan.md`](../00_design_plan.md): Kim same-spin / transverse bubbles plus charge-only ion displacement, and Moriya SCR on the long-wavelength spin channel. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Stepwise comparison and plausibility audit gates

A later comparison, if separately directed, would walk these gates in order. Failure of any gate stops the audit. This document does not execute the gates.

### Gate 1 — Channel separation

| Check | Required holding |
|-------|------------------|
| Longitudinal spin | Same-spin `χ↑`, `χ↓` after per-spin `k_{Fσ}=(6π² n_σ)^{1/3}`. Do not reuse unpolarized `fermi_wavevector_from_rs` as `k_{Fσ}` |
| Transverse spin | Stage 3 / `P^{+−}` bubble with `Δ` and `f↑−f↓`. Not a wrapper of `evaluate_lindhard` |
| Charge / ion | Charge assembly `P↑+P↓`. Ion block stays charge. `M_Fe/m_e ≈ 1.0254e5` lives only in the Phase 1 context |
| Forbidden mix | Do not route transverse through charge `{ee,ii,ei}`, Zeta-RPA, Coulomb softening, `W_ζ`, or `(3/(2π))·(7/40)` |
| Stage 1 `g_s` | Applied once on charge / `Π₄` assembly. Spin blocks do not reapply `×2` |

### Gate 2 — `q=0` rejection and `q_floor`

| Check | Required holding |
|-------|------------------|
| `q=0` | Reject first. `q=0` is not a comparison sample |
| `q_floor` | Apply after rejection. Continuum WT uses a floor because the kernel divides by `q` |
| Q-WT1 | Remains OPEN. A WT residual drop is not Goldstone or current-conservation closure. WT stays diagnostic, projection off |

### Gate 3 — SCR window versus `outside SCR control`

| Check | Required holding |
|-------|------------------|
| Moriya SCR | Controlled only inside explicit `q_c`, `ω_c`, small `|ζ|` |
| Outside that window | Label `outside SCR control` |
| Smoke samples | `q_bar=0.50`, `omega_bar=0.30` are continuum engineering points. They are not an SCR mesh |
| Charge defaults | Do not integrate `q̄~50` or `ω̄~30` and call the result Moriya |
| Q-EP1 | Ion dual-ω stays recorded only. Default remains Migdal on the electron window. Do not mix electron and ion ω windows |

### Gate 4 — Unmerged residuals and `"n/a"` preservation

| Check | Required holding |
|-------|------------------|
| `r_mix_G` / `r_mix_D` | `HEDIN_SK_BASELINE`, `α=0.35`. Not a Kim–Moriya score |
| `r_schur` / `r_parquet_axb` | `SMOKE_OUTER_PARQUET`, `α=1.0`. Algebraic only |
| `"n/a"` | JSON / log string `"n/a"`. Not numeric `0` |
| Non-merging | Do not add Mix residuals to algebraic residuals. Do not merge into one Kim–Moriya residual |
| S5–S8 records | Hedin `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur=n/a`. Parquet `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G=n/a`. Engineering records only |
| `physics_sc_claimed` | Remains `false`, including when `r_schur=0` or `r_schur~1e-15` |

### Gate 5 — Q-μ pre-block versus full low-T ladder

| Check | Required holding |
|-------|------------------|
| Q-μ1–Q-μ7 | Evaluation-point `ω≈μ` pre-block with `δ_μ=0.05`. `q=0` rejected first |
| Full low-T ladder | Separate later `80→0` K precision / path audit. Not claimed by the pre-block record or by S6 CTest passage |
| Forbidden reading | Q-μ pre-block passage is not a full low-T ladder physics pass |

Input seeds `ζ=0` / `0.05` and Hodge `r_s≈2.1169` remain parameters. Q-Fe1, Q-Fe2, Q-Fe3, Q-N1, Q-WT1, and Q-EP1 stay OPEN.

---

## 3. Non-equivalence and stop rules

This procedure does **not** execute a comparison run.

Stop immediately, and do not treat a later run as authorized by this file, if any of the following would occur:

| Stop rule | Held value |
|-----------|------------|
| Comparison run executed by this document | Forbidden. This is a procedure only |
| Fill of `chi_spin_retarded` | Forbidden. AUTH-K4 remains OPEN |
| Dual-Res read / open / copy / chmod / reseal / consumption | Forbidden. `dualres_reads=0` |
| AUTH-K3 opening or Keldysh slot ingest | Forbidden. AUTH-K3 remains OPEN, unapproved, deferred |
| T2 opening (`AUTH-K4`, `AUTH-K5`, `AUTH-K7`) | Forbidden. T2 remains OPEN |
| T3 opening (`AUTH-K2`, `AUTH-K6`, `AUTH-K8`, `AUTH-K9`, `AUTH-K10`, `AUTH-K12`) | Forbidden. T3 remains `HELD` / `NON-APPROVED` |
| `lindhard_jellium_dual_used=1` | Forbidden. Held value `0`. Two-fermion jellium is not Dual-Res |
| PHYSICS / SC promotion | Forbidden. `physics_sc_claimed=false` |
| Keldysh `src/` injection or CMake Phase 1 header linking | Forbidden |
| Keldysh tree repair | Forbidden |

A passed gate is a plausibility check, not Kim–Moriya agreement, not Moriya SCR closure, and not AUTH close.

---

## 4. Fact / Inference / Proposal

**Fact.** This file specifies a non-executing Kim–Moriya comparison procedure. No comparison run was executed. Gates cover channel separation, `q=0` rejection / `q_floor`, SCR window versus `outside SCR control` labeling, unmerged residuals and `"n/a"` preservation, and Q-μ pre-block versus full low-T ladder. Stop rules forbid `chi_spin_retarded` fill, Dual-Res read, and AUTH-K3 / T2 / T3 opening. AUTH-K3 remains OPEN, unapproved, deferred. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`. `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. `dualres_reads=0`. Keldysh dirty porcelain observed **48**. Dual-Res seal held. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** A later plausibility audit can walk the same channel, `q→0`, ω-window, residual, and Q-μ separations already specified in the comparison spec and input criteria, without treating current smokes as Kim–Moriya agreement. Specifying the procedure is distinct from running it.

**Proposal.** Keep this file as a procedure. Do not run a comparison until a separate directive exists. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not open AUTH-K3, T2, or T3. Do not promote residuals or Q-μ. Do not repair Keldysh. Do not push this branch from this procedure.

---

## 5. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- No comparison run was executed by this document.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- Q-μ pre-block is not a full low-T ladder physics pass.
- `r_mix_G`, `r_mix_D`, `r_schur`, and `r_parquet_axb` stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains OPEN, unapproved, deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This procedure does not close Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
