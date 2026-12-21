# Phase 1 port — Kim–Moriya Gate 1–5 audit record

**Status:** `AUDIT_RECORDED`. Non-running sequential Gate 1→5 plausibility audit against existing specs and records. Not a comparison result. Not PHYSICS / SC. Not an AUTH close.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_comparison_procedure.md`](kim_moriya_comparison_procedure.md) · [`kim_moriya_comparison_spec.md`](kim_moriya_comparison_spec.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md) · [`s5_s8_regression_smoke_note.md`](s5_s8_regression_smoke_note.md)  
**Authored:** 2026-12-21

---

## 0. Audit header

| Field | Value |
|-------|-------|
| `record_id` | `KM-GATE-AUDIT-RECORD-001` |
| Matching procedure | `KM-COMPARISON-PROCEDURE-001` |
| `status` | `AUDIT_RECORDED` |
| Comparison run | None. This audit reads existing specs, records, and already-landed Phase 1 guards / tests. It does not execute a new comparison |
| Sequential order | Gate 1 → Gate 2 → Gate 3 → Gate 4 → Gate 5 |
| `physics_sc_claimed` | `false` |

A passed gate is a plausibility check. It is not Kim–Moriya agreement, not Moriya SCR closure, and not AUTH close.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this audit | `210b473b774e2131bfc413c87942553b8dc6d9ce` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Prior local observations | `a33c7584ffd1bf0162f5ebee86f7081a70d04d45`, `c661a8c6450a693f4c5ffe38c21665b7ed9866da` |
| Previously recorded Keldysh dirty porcelain | **48** |
| Current observed Keldysh dirty porcelain | **49**. Read-only. Not reverted, cleaned, or overwritten |
| New untracked Keldysh path observed | `artifacts/22_38_d5_live_work/` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. This Lindhard track did not write, revert, clean, or repair Keldysh. Dual-Res was checked by `stat` / `shasum` only.

---

## 2. Sequential Gate 1 → Gate 5

No new comparison numbers were generated. Evidence is existing records and already-landed Phase 1 source / test guards, read only.

### Gate 1 — Channel separation

| Check | Evidence | Status |
|-------|----------|--------|
| Longitudinal `k_{Fσ}` from spin density | `FeJelliumState::fermi_wavevector_from_spin_density`. Channel-isolation CTest asserts polarized `k_{Fσ}` is not `fermi_wavevector_from_rs` | **PASS** |
| Transverse path | `evaluate_phase1_transverse_channel` uses Stage 3 `evaluate_transverse_bare_static`. `transverse_path_invokes_charge_rpa()` returns `false`. Channel-isolation CTest matches Stage 3 | **PASS** |
| Charge / ion mass | Production mass `1836.15267343`. Phase 1 Fe mass `55.845 × 1836.15267343`. S5 record: Fe mass is not hydrogen `1836` | **PASS** |
| Charge constants off the spin path | Spec and criteria keep `W_ζ`, Coulomb softening, and `(3/(2π))·(7/40)` out of spin comparison | **PASS** |
| Q-Fe1 occupancy | Smoke `ζ=0` / `0.05` remain parameters | **HOLD** |

Stop / non-equivalence: Gate 1 PASS is channel isolation, not Kim–Moriya agreement. Q-Fe1 stays OPEN. Transverse is not `evaluate_lindhard`.

### Gate 2 — `q=0` rejection and `q_floor`

| Check | Evidence | Status |
|-------|----------|--------|
| `q=0` rejected first | KK ladder throws on `q_bar=0`. Q-μ3: reject `q=0` first | **PASS** |
| `q_floor` after rejection | Stage 0 `kk_q_floor_stage0=1.0e-4`. Default `q_bar=0.50` sits above the floor | **PASS** |
| Q-WT1 | WT remains diagnostic, projection off. A WT residual drop is not Goldstone closure | **HOLD** |

Stop / non-equivalence: `q=0` is not a comparison sample. Gate 2 PASS does not close Q-WT1.

### Gate 3 — SCR window versus `outside SCR control`

| Check | Evidence | Status |
|-------|----------|--------|
| Smoke samples are not an SCR mesh | M3 / criteria: `q_bar=0.50`, `omega_bar=0.30` are continuum engineering points | **PASS** as labeling |
| Outside-window label | Spec requires `outside SCR control` outside explicit `q_c`, `ω_c`, small `|ζ|`. No Moriya `q_c` / `ω_c` mesh is recorded | **PASS** as labeling |
| Charge defaults `q̄~50` / `ω̄~30` | Not integrated as Moriya in existing records | **PASS** |
| Moriya SCR control window | No explicit `q_c` / `ω_c` comparison mesh was executed | **HOLD** |
| Q-EP1 | Migdal, `K_ep=0` default. Dual-ω recorded only | **HOLD** |

Stop / non-equivalence: current smoke samples remain `outside SCR control`. Gate 3 PASS is labeling discipline, not Moriya SCR closure.

### Gate 4 — Unmerged residuals and `"n/a"` preservation

| Check | Evidence | Status |
|-------|----------|--------|
| Hedin Mix | S7 / S5–S8: `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur=n/a` | **PASS** |
| Parquet algebraic | S8: `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G=n/a` | **PASS** |
| `"n/a"` not numeric `0` | Hedin log keeps `r_schur=n/a`. Parquet log keeps `r_mix_G=n/a`. T1 jsonl validation preserved four `"n/a"` strings | **PASS** |
| Non-merging | Mix and algebraic residuals stay on separate labels. No Kim–Moriya score is formed | **PASS** |
| `physics_sc_claimed` | Remains `false`, including `r_schur=0` | **PASS** |

Stop / non-equivalence: `r_schur=0` is a machine residual. Gate 4 PASS is residual hygiene, not SC and not Kim–Moriya agreement.

### Gate 5 — Q-μ pre-block versus full low-T ladder

| Check | Evidence | Status |
|-------|----------|--------|
| Q-μ1–Q-μ7 pre-block | Recorded and ladder-checked. `δ_μ=0.05`. `q=0` rejected first | **PASS** |
| Full low-T ladder | Pre-block record states it is not a full low-T ladder physics pass. S6 CTest passage is not that pass | **HOLD** |
| Forbidden reading | Q-μ pre-block is not promoted to a full ladder pass | **PASS** as labeling |

Stop / non-equivalence: Gate 5 PASS is the pre-block / full-ladder separation. The full `80→0` K ladder remains HOLD / not passed.

---

## 3. AUTH and stop-rule confirmation

| Item | Status after this audit |
|------|-------------------------|
| AUTH-K1 | CLOSED within T1 boundary scope. Untouched |
| AUTH-K11 | CLOSED within T1 manifest / schema scope. Untouched |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE`. OPEN. Unapproved. No ingest |
| T2 AUTH-K4 / AUTH-K5 / AUTH-K7 | OPEN |
| T3 AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 | `HELD` / `NON-APPROVED` |
| `chi_spin_retarded` fill | Not performed |
| Dual-Res read | Not performed. `dualres_reads=0` |
| Comparison run | Not executed |

Stop rules from the procedure held: no `chi_spin_retarded` fill, no Dual-Res read, no AUTH-K3 / T2 / T3 opening, no Keldysh tree repair.

---

## 4. Fact / Inference / Proposal

**Fact.** This record walks Gate 1 → Gate 5 against existing specs and records. No new comparison run was executed. Gate 1 channel separation PASS, with Q-Fe1 HOLD. Gate 2 `q=0` / `q_floor` PASS, with Q-WT1 HOLD. Gate 3 labels smoke samples `outside SCR control`; Moriya SCR window and Q-EP1 remain HOLD. Gate 4 residual non-merging and `"n/a"` preservation PASS. Gate 5 Q-μ pre-block separation PASS; full low-T ladder remains HOLD. AUTH-K1 / AUTH-K11 remain closed within T1 boundary scope. AUTH-K3 remains `DEFERRED_OUT_OF_SCOPE`. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`. `physics_sc_claimed=false`. `dualres_reads=0`. Previously recorded Keldysh dirty porcelain **48**. Current observed count **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** Existing Phase 1 guards and records can support a sequential plausibility audit without generating new comparison numbers. A count change from 48 to 49 is an external Keldysh observation, not a Lindhard repair target. Gate PASS is not Kim–Moriya agreement.

**Proposal.** Keep this as an audit record. Do not run a comparison until a separate directive exists. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this audit.

---

## 5. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- No comparison run was executed.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- Q-μ pre-block is not a full low-T ladder physics pass.
- `r_schur=0` is not SC. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This audit does not close Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
