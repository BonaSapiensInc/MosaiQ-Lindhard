# Phase 1 port — Kim–Moriya in-grid sample coordinates

**Status:** `IN_GRID_SAMPLES_EXTRACTED_COORDINATES_ONLY`. Non-mutating coordinate-only dry-run under `KM-IN-GRID-EVALUATION-PLAN-001`. Substitutes a separate dry-run document for coordinate bounds only. No fabricated physics outputs. No new smoke. No CTest. Not a comparison result. Not Kim–Moriya agreement. Not Moriya SCR closure. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_in_grid_evaluation_plan.md`](kim_moriya_in_grid_evaluation_plan.md) · [`kim_moriya_in_grid_sample_review.md`](kim_moriya_in_grid_sample_review.md) · [`kim_moriya_scr_control_grid_spec.md`](kim_moriya_scr_control_grid_spec.md)  
**Authored:** 2026-12-21

---

## 0. Sample header

| Field | Value |
|-------|-------|
| `sample_id` | `KM-IN-GRID-SAMPLES-001` |
| Matching plan | `KM-IN-GRID-EVALUATION-PLAN-001` |
| `status` | `IN_GRID_SAMPLES_EXTRACTED_COORDINATES_ONLY` |
| Evaluation mode | Coordinate filter only. No kernel, residual, or CTest execution |
| Physics outputs | None |
| Residuals | None fabricated |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |

This document records deterministic in-grid coordinates that pass the locked bounds. It substitutes a separate dry-run document for coordinate checks only. Passing the coordinate filter is not a physics evaluation.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this extract | `369c68f914eb8bada8a6131165f3feedfe6927b9` |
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

## 2. Coordinate filter

| Rule | Bound |
|------|-------|
| `q=0` | Reject first. Not a sample |
| `q_floor` | `1.0e-4` after rejection |
| Momentum | `0 < q_bar <= 0.25` |
| Frequency | `0 <= omega_bar <= 0.15` |
| Magnetization | `|ζ| <= 0.2` |
| `q_bar_max` | `1.0` |
| `omega_bar_max` | `1.0` |

Deterministic coordinates are taken from locked bounds and the Stage 5 probe fraction `0.05 * q_c` / `0.05 * ω_c`, reduced to `q_bar=0.0125` and `omega_bar=0.0075`. Held smoke `|ζ|` seeds `0` and `0.05` remain parameters. Q-Fe1 stays OPEN.

---

## 3. Read-only Python check

Command: a Lindhard-local Python coordinate filter. No physics kernel. No CTest. No residual fabrication.

Observed stdout:

```text
FILTER q=0_reject_first=True q_floor=1.0e-4 0<q_bar<=0.25 0<=omega_bar<=0.15 |zeta|<=0.2 q_bar_max=1.0 omega_bar_max=1.0
IG-Q0 q_bar=0 omega_bar=0 zeta=0.05 pass=False reason=REJECT_Q0 label=REJECT_Q0 note=q=0 first-reject probe
IG-FLOOR-00 q_bar=0.0001 omega_bar=0 zeta=0 pass=True reason=IN_GRID label=in-grid coordinate note=q_floor lower bound, omega_bar=0, zeta=0
IG-FLOOR-05 q_bar=0.0001 omega_bar=0 zeta=0.05 pass=True reason=IN_GRID label=in-grid coordinate note=q_floor lower bound, omega_bar=0, zeta=0.05
IG-S5PROBE-00 q_bar=0.0125 omega_bar=0.0075 zeta=0 pass=True reason=IN_GRID label=in-grid coordinate note=Stage 5 probe fraction 0.05*qc / 0.05*omega_c
IG-S5PROBE-05 q_bar=0.0125 omega_bar=0.0075 zeta=0.05 pass=True reason=IN_GRID label=in-grid coordinate note=Stage 5 probe fraction 0.05*qc / 0.05*omega_c
IG-EDGE-Q q_bar=0.25 omega_bar=0 zeta=0.05 pass=True reason=IN_GRID label=in-grid coordinate note=q_bar_c upper edge, omega_bar=0
IG-EDGE-W q_bar=0.0001 omega_bar=0.15 zeta=0.05 pass=True reason=IN_GRID label=in-grid coordinate note=omega_bar_c upper edge at q_floor
IG-CORNER q_bar=0.25 omega_bar=0.15 zeta=0.05 pass=True reason=IN_GRID label=in-grid coordinate note=window corner q_bar_c / omega_bar_c
SMOKE-OUT q_bar=0.5 omega_bar=0.3 zeta=0.05 pass=False reason=q_bar_above_qc label=outside SCR control note=existing smoke seed
CHARGE-Q q_bar=50 omega_bar=0.3 zeta=0.05 pass=False reason=q_bar_above_qc label=outside SCR control note=charge default q_bar~50
CHARGE-W q_bar=0.5 omega_bar=30 zeta=0.05 pass=False reason=q_bar_above_qc label=outside SCR control note=charge default omega_bar~30
SMOKE_FILTER q_bar=0.50 omega_bar=0.30 zeta=0.05 in_grid=False reason=q_bar_above_qc required_label=outside SCR control
in_grid_count=7
rejected_or_outside_count=4
physics_outputs=none
ctest_smokes=none
residuals_fabricated=none
claim=plausibility_only
physics_sc_claimed=false
```

Exit code: `0`.

---

## 4. Extracted in-grid coordinates

These rows passed the coordinate filter. They are coordinates only. No `χ`, Mix residual, or algebraic residual is attached.

| ID | `q_bar` | `omega_bar` | `|ζ|` | Source |
|----|---------|-------------|-------|--------|
| `IG-FLOOR-00` | `1.0e-4` | `0` | `0` | `q_floor` lower bound |
| `IG-FLOOR-05` | `1.0e-4` | `0` | `0.05` | `q_floor` lower bound |
| `IG-S5PROBE-00` | `0.0125` | `0.0075` | `0` | Stage 5 probe fraction |
| `IG-S5PROBE-05` | `0.0125` | `0.0075` | `0.05` | Stage 5 probe fraction |
| `IG-EDGE-Q` | `0.25` | `0` | `0.05` | `q_bar_c` upper edge |
| `IG-EDGE-W` | `1.0e-4` | `0.15` | `0.05` | `omega_bar_c` upper edge |
| `IG-CORNER` | `0.25` | `0.15` | `0.05` | Window corner |

`q=0` was rejected first and is not listed as an in-grid sample.

---

## 5. Out-of-grid holdings

| Sample / record | Filter result | Required label |
|-----------------|---------------|----------------|
| `q_bar=0.50`, `omega_bar=0.30` | Failed. `0.50 > 0.25` | `outside SCR control` |
| S5–S8 records | Existing engineering records at the smoke point | `outside SCR control` |
| Charge defaults `q̄~50` / `ω̄~30` | Failed the in-grid filter | Excluded. Not Moriya |

Existing residual holdings stay unmerged engineering records labeled `outside SCR control`: Hedin `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`; Parquet `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. This extract does not attach those residuals to the in-grid coordinates.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records a non-mutating, coordinate-only in-grid sample extract under `KM-IN-GRID-EVALUATION-PLAN-001`. Status is `IN_GRID_SAMPLES_EXTRACTED_COORDINATES_ONLY`. A read-only Python filter applied `q=0` first reject, `q_floor=1.0e-4`, `0 < q_bar <= 0.25`, `0 <= omega_bar <= 0.15`, `|ζ| <= 0.2`, `q_bar_max=1.0`, and `omega_bar_max=1.0`. Seven deterministic coordinates passed. `q_bar=0.50` / `omega_bar=0.30` failed the in-grid filter and remains `outside SCR control`. Charge defaults `q̄~50` / `ω̄~30` stayed excluded. No physics outputs were produced. No CTest smoke was executed. No residuals were fabricated. Output claim remains `plausibility_only`. `physics_sc_claimed=false`. AUTH-K3 remains `DEFERRED_OUT_OF_SCOPE`. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** A coordinate-only dry-run can name remaining in-grid points from locked bounds and Stage 5 probe fractions without executing physics or inventing residuals. Passing the coordinate filter is not Moriya SCR closure and not Kim–Moriya agreement.

**Proposal.** Keep this file as a coordinate extract. Do not treat the seven coordinates as evaluated physics samples. Do not fabricate residuals from this extract. Do not relabel `q_bar=0.50` / `omega_bar=0.30` as in-grid. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this extract.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- Coordinate extraction is not a physics evaluation.
- No fabricated physics outputs or residuals.
- No new smoke. No CTest.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- `"n/a"` is not numeric `0`. Residuals stay unmerged.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This extract does not close Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
