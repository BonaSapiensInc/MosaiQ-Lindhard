# Phase 1 port — Kim–Moriya execution profile

**Status:** `PROFILE_SPECIFIED`. No-new-smoke execution profile for `KM-COMPARISON-RUN-PROTOCOL-001` and `KM-SCR-CONTROL-GRID-SPEC-001`. No comparison run executed by this document. Not a comparison result. Not PHYSICS / SC. Not an AUTH close.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_comparison_run_protocol.md`](kim_moriya_comparison_run_protocol.md) · [`kim_moriya_scr_control_grid_spec.md`](kim_moriya_scr_control_grid_spec.md) · [`kim_moriya_gate_audit_record.md`](kim_moriya_gate_audit_record.md) · [`s5_s8_regression_smoke_note.md`](s5_s8_regression_smoke_note.md)  
**Authored:** 2026-12-21

---

## 0. Profile header

| Field | Value |
|-------|-------|
| `profile_id` | `KM-EXECUTION-PROFILE-001` |
| Matching protocol | `KM-COMPARISON-RUN-PROTOCOL-001` |
| Matching grid spec | `KM-SCR-CONTROL-GRID-SPEC-001` |
| `status` | `PROFILE_SPECIFIED` |
| Comparison run | Not executed by this document |
| Smoke policy | `no_new_smoke`. Existing S5–S8 records only |
| Authorization | A later separate directive is required before any run |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |

This file specifies how a later separately authorized comparison would adopt the draft SCR grid, reuse existing smoke records, and keep labels. It does not execute that comparison. It does not generate new smoke samples.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this profile | `9e559d393d3068782e83114a1e920d1077367eee` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Keldysh dirty porcelain | **49**. Untracked `artifacts/22_38_d5_live_work/`. Read-only. Not reverted, cleaned, or overwritten |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Adopted draft SCR grid

This profile adopts `KM-SCR-CONTROL-GRID-SPEC-001` as the candidate window for a later separately authorized run:

| Field | Adopted draft value |
|-------|---------------------|
| `q_c` | `q_bar_c=0.25` |
| `ω_c` | `omega_bar_c=0.15` |
| `q_bar_max` | `1.0` |
| `omega_bar_max` | `1.0` |
| `|ζ|` bound | `|ζ| <= 0.2` |
| `q=0` | Reject first. Not a sample |
| `q_floor` | Stage 0 `1.0e-4`, applied after `q=0` rejection |

A sample may carry an SCR-window label only if it is inside that named window after `q=0` rejection and `q_floor`. Charge defaults `q̄~50` / `ω̄~30` stay off this grid.

Adopting the draft grid does not execute a comparison and does not close Moriya SCR.

---

## 3. No-new-smoke policy note

The user preference recorded here is **no new smoke**. It is a non-executing policy note for a later separately authorized run. It is not a waiver.

| Rule | Holding |
|------|---------|
| New smoke generation | Forbidden by this profile. This document generates none |
| Existing smoke seeds | Keep `q_bar=0.50` / `omega_bar=0.30` |
| Existing S5–S8 records | Reuse as engineering records only |
| SCR label | Keep `q_bar=0.50` / `omega_bar=0.30` and S5–S8 records labeled `outside SCR control` |
| Gate 1–5 checks | Remain required. No-new-smoke does not waive Gate 1–5 |
| Comparison-run outputs | Existing S5–S8 values are not comparison-run outputs |

Because `0.50 > 0.25` and `0.30 > 0.15`, the existing smoke point stays outside the adopted draft window even if `|ζ|=0.05` is below the ceiling.

---

## 4. Residual, claim, and AUTH holds

A later authorized run, if it reuses S5–S8 records, must keep these holdings:

| Field | Holding |
|-------|---------|
| `r_mix_G` | `HEDIN_SK_BASELINE`, `α=0.35`. Unmerged. Recorded S7 / S5–S8 value `1.544911e-01` |
| `r_mix_D` | `HEDIN_SK_BASELINE`, `α=0.35`. Unmerged. Recorded S7 / S5–S8 value `3.301112e-01` |
| `r_schur` | Hedin track records `"n/a"`. Parquet track records algebraic `0` or machine residual. Not merged with Mix |
| `r_parquet_axb` | `SMOKE_OUTER_PARQUET`, `α=1.0`. Unmerged. Recorded S8 value `5.5511151231257827e-17` |
| `"n/a"` | Preserve the JSON / log string `"n/a"`. Not numeric `0` |
| `claim` | `plausibility_only` |
| `physics_sc_claimed` | Always `false`, including when `r_schur=0` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No ingest |
| T2 | AUTH-K4 / AUTH-K5 / AUTH-K7 remain OPEN |
| T3 | AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 remain `HELD` / `NON-APPROVED` |

Non-merging rules from the run protocol remain in force. Mix residuals stay separate from algebraic residuals. `HEDIN_SK_BASELINE` and `SMOKE_OUTER_PARQUET` stay cross-unlabeled.

---

## 5. Hard stops

Stop immediately if a later run would do any of the following:

| Guard | Held value |
|-------|------------|
| New smoke under this profile | Forbidden |
| Relabel smoke seeds as SCR-controlled | Forbidden. Keep `outside SCR control` |
| Waive Gate 1–5 | Forbidden |
| AUTH-K3 ingest | Forbidden. Remains deferred |
| Open T2 or T3 | Forbidden |
| `chi_spin_retarded` fill | Forbidden |
| Dual-Res read / open / copy / chmod / reseal / consumption | Forbidden. `dualres_reads=0` |
| Keldysh repair / revert / clean / overwrite | Forbidden |
| PHYSICS / SC promotion | Forbidden. `physics_sc_claimed=false` |
| Run without a separate directive | Forbidden. This profile does not authorize execution |

AUTH-K1 and AUTH-K11 remain closed within T1 boundary / manifest scope. That close does not authorize a comparison run or ingest.

---

## 6. Fact / Inference / Proposal

**Fact.** This file specifies a no-new-smoke execution profile for `KM-COMPARISON-RUN-PROTOCOL-001` and `KM-SCR-CONTROL-GRID-SPEC-001`. Status is `PROFILE_SPECIFIED`. No comparison run was executed. The adopted draft grid is `q_bar_c=0.25`, `omega_bar_c=0.15`, `q_bar_max=1.0`, `omega_bar_max=1.0`, `|ζ| <= 0.2`, with `q_floor=1.0e-4` after `q=0` rejection. The recorded user preference is no new smoke. Existing seeds `q_bar=0.50` / `omega_bar=0.30` and S5–S8 records remain labeled `outside SCR control`. Gate 1–5 checks are not waived. Residuals stay unmerged. `"n/a"` strings stay strings. Output claim remains `plausibility_only`. `physics_sc_claimed=false`. AUTH-K3 remains `DEFERRED_OUT_OF_SCOPE`. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** A no-new-smoke preference can lock reuse of existing S5–S8 engineering records without generating a comparison mesh and without moving those records inside the adopted SCR window. Specifying the profile is distinct from authorizing or executing a run.

**Proposal.** Keep this file as an execution profile. Do not generate new smoke. Do not execute a comparison until a separate directive exists. Do not relabel `q_bar=0.50` / `omega_bar=0.30` or S5–S8 records as SCR-controlled. Do not waive Gate 1–5. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this profile.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- No comparison run was executed.
- No new smoke was generated.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- `"n/a"` is not numeric `0`. Residuals stay unmerged.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This profile does not close Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
