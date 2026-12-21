# Phase 1 port — Kim–Moriya in-grid evaluation plan

**Status:** `EVAL_PLAN_SPECIFIED`. Next-step evaluation plan for `KM-IN-GRID-SAMPLE-REVIEW-001`. No in-grid numbers executed or fabricated. Not a comparison result. Not Kim–Moriya agreement. Not Moriya SCR closure. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_in_grid_sample_review.md`](kim_moriya_in_grid_sample_review.md) · [`kim_moriya_scr_control_grid_spec.md`](kim_moriya_scr_control_grid_spec.md) · [`kim_moriya_comparison_run_report.md`](kim_moriya_comparison_run_report.md) · [`kim_moriya_comparison_run_protocol.md`](kim_moriya_comparison_run_protocol.md)  
**Authored:** 2026-12-21

---

## 0. Plan header

| Field | Value |
|-------|-------|
| `plan_id` | `KM-IN-GRID-EVALUATION-PLAN-001` |
| Matching review | `KM-IN-GRID-SAMPLE-REVIEW-001` |
| `status` | `EVAL_PLAN_SPECIFIED` |
| In-grid numbers | None executed. None fabricated |
| Authorization | A later separate directive is required before any in-grid evaluation |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |

This file specifies pre-run verification steps for a later separately authorized in-grid evaluation. It does not execute that evaluation. It does not invent sample values or residuals.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this plan | `7828a8c8703f45163ee68c2414c75316e809ecfc` |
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

## 2. Pre-run verification steps

A later separately authorized in-grid evaluation must apply these steps in order before any sample is evaluated. This plan does not perform the evaluation.

| Step | Required holding |
|------|------------------|
| 1. `q=0` first reject | Reject `q=0` before any kernel or ladder evaluation. `q=0` is not a sample |
| 2. `q_floor` | After rejection, apply `q_floor=1.0e-4` |
| 3. Momentum | Require `0 < q_bar <= 0.25` |
| 4. Frequency | Require `0 <= omega_bar <= 0.15` |
| 5. Magnetization | Require `|ζ| <= 0.2` |
| 6. `q_bar_max` | Keep `q_bar_max=1.0`. `q_bar_c=0.25` stays at or below this bound |
| 7. `omega_bar_max` | Keep `omega_bar_max=1.0`. `omega_bar_c=0.15` stays at or below this bound |
| 8. Label | A sample that passes steps 1–7 may be reviewed as in-grid. A sample that fails any step is labeled `outside SCR control` |

Channel isolation from `KM-COMPARISON-RUN-PROTOCOL-001` remains required: longitudinal `k_{Fσ}` from spin density, transverse Stage 3 bubble, charge / ion on the charge path, no `g_s` double-count, and no charge constants on spin. Q-Fe1, Q-WT1, and Q-EP1 stay OPEN. Q-μ pre-block is not a full low-T ladder pass.

---

## 3. Out-of-grid holdings

| Sample / record | Required holding |
|-----------------|------------------|
| `q_bar=0.50`, `omega_bar=0.30` | Keep labeled `outside SCR control`. Not an in-grid sample |
| S5–S8 records | Keep labeled `outside SCR control`. Existing engineering records only |
| Charge defaults `q̄~50` / `ω̄~30` | Excluded. Not Moriya. Not this grid |
| Remaining in-grid samples | Unrun. This plan names verification steps only |

Specifying these holdings does not relabel existing records as in-grid.

---

## 4. Residual, claim, and AUTH holds

A later authorized in-grid evaluation, if directed, must keep these holdings:

| Field | Holding |
|-------|---------|
| `r_mix_G` | `HEDIN_SK_BASELINE`, `α=0.35`. Unmerged. Not a Kim–Moriya score |
| `r_mix_D` | `HEDIN_SK_BASELINE`, `α=0.35`. Unmerged. Not merged with `r_mix_G` |
| `r_schur` | `SMOKE_OUTER_PARQUET`, `α=1.0`. Algebraic. Hedin track records `"n/a"` |
| `r_parquet_axb` | `SMOKE_OUTER_PARQUET`, `α=1.0`. Algebraic. Parquet Mix field records `"n/a"` |
| `"n/a"` | Preserve the JSON / log string `"n/a"`. Not numeric `0` |
| `claim` | `plausibility_only` |
| `physics_sc_claimed` | Always `false`, including when `r_schur=0` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No ingest |
| T2 | AUTH-K4 / AUTH-K5 / AUTH-K7 remain OPEN |
| T3 | AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 remain `HELD` / `NON-APPROVED` |

Existing S5–S8 residuals remain out-of-grid engineering records: Hedin `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`; Parquet `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. This plan does not replace those values with in-grid numbers.

---

## 5. Hard stops

| Guard | Held value |
|-------|------------|
| In-grid evaluation executed by this plan | Forbidden. This is a plan only |
| Fabricated in-grid numbers | Forbidden |
| Relabel smoke seeds or S5–S8 as in-grid | Forbidden. Keep `outside SCR control` |
| Mix charge defaults into the in-grid evaluation | Forbidden |
| AUTH-K3 ingest | Forbidden. Remains deferred |
| Open T2 or T3 | Forbidden |
| `chi_spin_retarded` fill | Forbidden |
| Dual-Res read / open / copy / chmod / reseal / consumption | Forbidden. `dualres_reads=0` |
| Keldysh repair / revert / clean / overwrite | Forbidden |
| PHYSICS / SC promotion | Forbidden. `physics_sc_claimed=false` |
| Evaluation without a separate directive | Forbidden. This plan does not authorize execution |

AUTH-K1 and AUTH-K11 remain closed within T1 boundary / manifest scope. That close does not authorize in-grid evaluation or ingest.

---

## 6. Fact / Inference / Proposal

**Fact.** This file specifies a next-step in-grid evaluation plan for `KM-IN-GRID-SAMPLE-REVIEW-001`. Status is `EVAL_PLAN_SPECIFIED`. No in-grid numbers were executed or fabricated. Pre-run verification steps require `q=0` first reject, `q_floor=1.0e-4`, `0 < q_bar <= 0.25`, `0 <= omega_bar <= 0.15`, `|ζ| <= 0.2`, `q_bar_max=1.0`, and `omega_bar_max=1.0`. `q_bar=0.50` / `omega_bar=0.30` and S5–S8 records stay labeled `outside SCR control`. Charge defaults `q̄~50` / `ω̄~30` stay excluded. Residuals stay unmerged. `"n/a"` strings stay strings. Output claim remains `plausibility_only`. `physics_sc_claimed=false`. AUTH-K3 remains `DEFERRED_OUT_OF_SCOPE`. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** A pre-run plan can lock the in-grid verification order before any remaining sample is evaluated. Specifying those steps is distinct from executing or fabricating in-grid numbers. Existing smoke records can stay `outside SCR control` while the in-grid window remains unevaluated.

**Proposal.** Keep this file as an evaluation plan. Do not execute in-grid samples until a separate directive exists. Do not fabricate in-grid numbers. Do not relabel `q_bar=0.50` / `omega_bar=0.30` or S5–S8 records as in-grid. Do not mix charge defaults into this plan. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this plan.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- No in-grid numbers were executed or fabricated.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- `"n/a"` is not numeric `0`. Residuals stay unmerged.
- AUTH-K1 / AUTH-K11 close does not authorize in-grid evaluation or ingest.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This plan does not close Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
