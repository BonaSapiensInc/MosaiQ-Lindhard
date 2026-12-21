# Phase 1 port — Kim–Moriya in-grid numeric run report

**Status:** `NUMERIC_RUN_RECORDED`. Separately directed numeric evaluation of the seven extracted in-grid coordinates under `KM-IN-GRID-EVALUATION-PLAN-001`. Not Kim–Moriya agreement. Not Moriya SCR closure. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_in_grid_samples.md`](kim_moriya_in_grid_samples.md) · [`kim_moriya_in_grid_evaluation_plan.md`](kim_moriya_in_grid_evaluation_plan.md) · [`kim_moriya_comparison_run_protocol.md`](kim_moriya_comparison_run_protocol.md)  
**Authored:** 2026-12-21

---

## 0. Run header

| Field | Value |
|-------|-------|
| `run_id` | `KM-IN-GRID-NUMERIC-RUN-REPORT-001` |
| Matching plan | `KM-IN-GRID-EVALUATION-PLAN-001` |
| Matching sample extract | `KM-IN-GRID-SAMPLES-001` |
| `status` | `NUMERIC_RUN_RECORDED` |
| Evaluation mode | Non-mutating. Temporary `/tmp` driver calling existing `evaluate_lindhard` |
| Kernel | Four-argument `evaluate_lindhard` FP64 |
| Transverse | Not evaluated. Transverse is not `evaluate_lindhard` |
| Hedin / Parquet Mix | Not executed |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |

This run evaluates the seven extracted coordinates with the existing Lindhard kernel. It does not modify `src/` or `tests/`. It does not fill `chi_spin_retarded`. It does not ingest into Keldysh. It does not merge S5–S8 residuals.

Kernel values are rational-unit Lindhard outputs before DOS scaling, matching the Phase 1 smoke call pattern. They are not a Kim–Moriya score.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this run | `bafc281c6371019620fafc2dcf2bae02c298f643` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res was checked by `stat` / `shasum` only. `dualres_reads=0`.

---

## 2. Evaluation convention

| Item | Holding |
|------|---------|
| `q=0` | Rejected first. Not a sample |
| `q_floor` | `1.0e-4` |
| Density seed | Hodge `r_s=2.1169`, density only. `n=3/(4π r_s³)` |
| `k_{Fσ}` | `(6π² n_σ)^{1/3}`. Not `fermi_wavevector_from_rs` |
| Reference coordinates | Extracted `q_bar` / `omega_bar` treated as majority-reduced, using majority `k_F` / `E_F` |
| Species map | `q = q_bar_ref · k_F↑`, `ω = omega_bar_ref · E_F↑`, then species-local reduced coordinates |
| `T` | `0`. `τ=0`. `γ=1` |
| Kernel arguments | Species-local reduced `(q_bar_σ, omega_bar_σ, τ, γ)` |
| Charge assembly | Rational-unit `χ↑ + χ↓`. Not a Kim–Moriya residual |
| In-grid label | Applied after species-local remap against `0 < q_bar <= 0.25` and `0 <= omega_bar <= 0.15` |

---

## 3. Exact commands and outputs

Compile and run used a temporary driver outside the repository. `src/` and `tests/` were not modified.

```text
c++ -std=c++20 -O2 -I /Users/igkim/Developments/MosaiQ-Lindhard/simulator/src -I /Users/igkim/Developments/MosaiQ-Lindhard/simulator/include /tmp/km_in_grid_numeric_eval.cpp /Users/igkim/Developments/MosaiQ-Lindhard/simulator/src/engine/Lindhard.cpp /Users/igkim/Developments/MosaiQ-Lindhard/simulator/src/core/SincQuadrature.cpp -o /tmp/km_in_grid_numeric_eval
/tmp/km_in_grid_numeric_eval
```

Observed stdout:

```text
helper=evaluate_lindhard four-argument FP64
n=0.025165778046094395 rs=2.1168999999999998 production_ion_mass_ratio=1836.15267343
T_kelvin=0 tau=0 gamma=1 reference=majority k_F / E_F
q=0_rejected_first=True
IG-FLOOR-00 zeta=0 q_bar_ref=0.0001 omega_bar_ref=0 k_F_maj=0.90658901822358784 k_F_min=0.90658901822358784 q_bar_maj=0.0001 omega_bar_maj=0 q_bar_min=0.0001 omega_bar_min=0 chi_maj_re=-0.99999999916727789 chi_maj_im=-0 chi_min_re=-0.99999999916727789 chi_min_im=-0 charge_sum_re=-1.9999999983345558 charge_sum_im=-0 maj_label=in-grid coordinate min_label=in-grid coordinate
IG-FLOOR-05 zeta=0.050000000000000003 q_bar_ref=0.0001 omega_bar_ref=0 k_F_maj=0.92145377525080951 k_F_min=0.89122013361220331 q_bar_maj=0.0001 omega_bar_maj=0 q_bar_min=0.00010339238763784053 omega_bar_min=0 chi_maj_re=-0.99999999916727789 chi_maj_im=-0 chi_min_re=-0.99999999910901738 chi_min_im=-0 charge_sum_re=-1.9999999982762953 charge_sum_im=-0 maj_label=in-grid coordinate min_label=in-grid coordinate
IG-S5PROBE-00 zeta=0 q_bar_ref=0.012500000000000001 omega_bar_ref=0.0074999999999999997 k_F_maj=0.90658901822358784 k_F_min=0.90658901822358784 q_bar_maj=0.012500000000000001 omega_bar_maj=0.0074999999999999997 q_bar_min=0.012500000000000001 omega_bar_min=0.0074999999999999997 chi_maj_re=-0.90712839477884444 chi_maj_im=-1.8849555921538637 chi_min_re=-0.90712839477884444 chi_min_im=-1.8849555921538637 charge_sum_re=-1.8142567895576889 charge_sum_im=-3.7699111843077273 maj_label=in-grid coordinate min_label=in-grid coordinate
IG-S5PROBE-05 zeta=0.050000000000000003 q_bar_ref=0.012500000000000001 omega_bar_ref=0.0074999999999999997 k_F_maj=0.92145377525080951 k_F_min=0.89122013361220331 q_bar_maj=0.012500000000000001 omega_bar_maj=0.0074999999999999997 q_bar_min=0.012924048454730067 omega_bar_min=0.0080174893660901088 chi_maj_re=-0.90712839477884444 chi_maj_im=-1.8849555921538637 chi_min_re=-0.90049629575425216 chi_min_im=-1.9489005926408698 charge_sum_re=-1.8076246905330966 charge_sum_im=-3.8338561847947332 maj_label=in-grid coordinate min_label=in-grid coordinate
IG-EDGE-Q zeta=0.050000000000000003 q_bar_ref=0.25 omega_bar_ref=0 k_F_maj=0.92145377525080951 k_F_min=0.89122013361220331 q_bar_maj=0.25 omega_bar_maj=0 q_bar_min=0.25848096909460133 omega_bar_min=0 chi_maj_re=-0.99477528067803389 chi_maj_im=-0 chi_min_re=-0.99441356508165435 chi_min_im=-0 charge_sum_re=-1.9891888457596882 charge_sum_im=-0 maj_label=in-grid coordinate min_label=outside SCR control
IG-EDGE-W zeta=0.050000000000000003 q_bar_ref=0.0001 omega_bar_ref=0.14999999999999999 k_F_maj=0.92145377525080951 k_F_min=0.89122013361220331 q_bar_maj=0.0001 omega_bar_maj=0.14999999999999999 q_bar_min=0.00010339238763784053 omega_bar_min=0.16034978732180219 chi_maj_re=5.3319126891437918e-07 chi_maj_im=-0 chi_min_re=6.6138943544935324e-07 chi_min_im=-0 charge_sum_re=1.1945807043637323e-06 charge_sum_im=-0 maj_label=in-grid coordinate min_label=outside SCR control
IG-CORNER zeta=0.050000000000000003 q_bar_ref=0.25 omega_bar_ref=0.14999999999999999 k_F_maj=0.92145377525080951 k_F_min=0.89122013361220331 q_bar_maj=0.25 omega_bar_maj=0.14999999999999999 q_bar_min=0.25848096909460133 omega_bar_min=0.16034978732180219 chi_maj_re=-0.90081974539386878 chi_maj_im=-1.8849555921538761 chi_min_re=-0.8936552641303962 chi_min_im=-1.9489005926408887 charge_sum_re=-1.794475009524265 charge_sum_im=-3.8338561847947648 maj_label=in-grid coordinate min_label=outside SCR control
SMOKE q_bar=0.50 omega_bar=0.30 in_grid=False label=outside SCR control
r_mix_G=n/a
r_mix_D=n/a
r_schur=n/a
r_parquet_axb=n/a
claim=plausibility_only
physics_sc_claimed=false
chi_spin_retarded_filled=false
keldysh_ingest=false
```

Exit code: `0`.

Post-run forbidden-path check: `git diff --stat` on `src/`, `tests/`, `simulator/src`, `simulator/include`, `simulator/tests`, `open_questions.md`, and `governance_lock.md` was empty.

---

## 4. Per-point values

Rational-unit `evaluate_lindhard` outputs. Not DOS-scaled. Not a Kim–Moriya residual.

| ID | Species | `q_bar_σ` | `omega_bar_σ` | `Re χ` | `Im χ` | Label |
|----|---------|-----------|---------------|--------|--------|-------|
| `IG-FLOOR-00` | maj | `1.0e-4` | `0` | `-0.99999999916727789` | `0` | in-grid coordinate |
| `IG-FLOOR-00` | min | `1.0e-4` | `0` | `-0.99999999916727789` | `0` | in-grid coordinate |
| `IG-FLOOR-05` | maj | `1.0e-4` | `0` | `-0.99999999916727789` | `0` | in-grid coordinate |
| `IG-FLOOR-05` | min | `0.00010339238763784053` | `0` | `-0.99999999910901738` | `0` | in-grid coordinate |
| `IG-S5PROBE-00` | maj | `0.0125` | `0.0075` | `-0.90712839477884444` | `-1.8849555921538637` | in-grid coordinate |
| `IG-S5PROBE-00` | min | `0.0125` | `0.0075` | `-0.90712839477884444` | `-1.8849555921538637` | in-grid coordinate |
| `IG-S5PROBE-05` | maj | `0.0125` | `0.0075` | `-0.90712839477884444` | `-1.8849555921538637` | in-grid coordinate |
| `IG-S5PROBE-05` | min | `0.012924048454730067` | `0.0080174893660901088` | `-0.90049629575425216` | `-1.9489005926408698` | in-grid coordinate |
| `IG-EDGE-Q` | maj | `0.25` | `0` | `-0.99477528067803389` | `0` | in-grid coordinate |
| `IG-EDGE-Q` | min | `0.25848096909460133` | `0` | `-0.99441356508165435` | `0` | `outside SCR control` |
| `IG-EDGE-W` | maj | `1.0e-4` | `0.15` | `5.3319126891437918e-07` | `0` | in-grid coordinate |
| `IG-EDGE-W` | min | `0.00010339238763784053` | `0.16034978732180219` | `6.6138943544935324e-07` | `0` | `outside SCR control` |
| `IG-CORNER` | maj | `0.25` | `0.15` | `-0.90081974539386878` | `-1.8849555921538761` | in-grid coordinate |
| `IG-CORNER` | min | `0.25848096909460133` | `0.16034978732180219` | `-0.8936552641303962` | `-1.9489005926408887` | `outside SCR control` |

`IG-EDGE-Q`, `IG-EDGE-W`, and `IG-CORNER` remain majority-referenced extract points. After species-local remap, the minority coordinate breaches the in-grid window and is labeled `outside SCR control`. That minority value is not presented as a Moriya SCR result.

---

## 5. Residual, claim, and out-of-grid holds

| Field | This run | Existing S5–S8 hold |
|-------|----------|---------------------|
| `r_mix_G` | `"n/a"` | Hedin `1.544911e-01`. Unmerged. `outside SCR control` |
| `r_mix_D` | `"n/a"` | Hedin `3.301112e-01`. Unmerged. `outside SCR control` |
| `r_schur` | `"n/a"` | Hedin `"n/a"`. Parquet `0`. Unmerged |
| `r_parquet_axb` | `"n/a"` | Parquet `5.5511151231257827e-17`. Unmerged |
| `"n/a"` | String preserved. Not numeric `0` | Same |
| `q_bar=0.50` / `omega_bar=0.30` | `outside SCR control` | Same |
| `claim` | `plausibility_only` | Same |
| `physics_sc_claimed` | `false` | Same |

This run did not execute Hedin Mix or Parquet Schur. Its residual fields stay `"n/a"`. Existing S5–S8 residuals stay separate out-of-grid engineering records.

---

## 6. Fact / Inference / Proposal

**Fact.** This report records a separately directed numeric evaluation of the seven extracted in-grid coordinates on HEAD `bafc281c6371019620fafc2dcf2bae02c298f643`. A temporary `/tmp` driver called existing four-argument `evaluate_lindhard` at `T=0`, `τ=0`, `γ=1`, with majority-referenced extracted coordinates remapped to species-local `k_{Fσ}`. `q=0` was rejected first. Density `n=0.025165778046094395` matched the recorded Hodge seed. At `ζ=0`, majority and minority kernels coincided. At `ζ=0.05`, species split. After species-local remap, `IG-EDGE-Q`, `IG-EDGE-W`, and `IG-CORNER` left the minority coordinate `outside SCR control`. Kernel values are recorded in §3 and §4. This run's residuals are `"n/a"` because Mix / Schur were not executed. S5–S8 residuals stayed unmerged. `q_bar=0.50` / `omega_bar=0.30` remained `outside SCR control`. `src/` and `tests/` were not modified. `chi_spin_retarded` was not filled. Keldysh was not ingested. `physics_sc_claimed=false`. AUTH-K3 remains `DEFERRED_OUT_OF_SCOPE`. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** Calling the existing Lindhard kernel at the extracted coordinates produces actual rational-unit values without modifying Phase 1 sources. Species-local remapping can move a majority-edge sample outside the minority window. Those kernel values and the charge-sum assembly are plausibility records. They are not Kim–Moriya agreement, not Moriya SCR closure, and not SC.

**Proposal.** Keep this file as a `plausibility_only` numeric run report. Do not treat the recorded `χ` values as Kim–Moriya agreement. Do not present minority edge / corner values as Moriya SCR results. Do not merge S5–S8 residuals into this run. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this report.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- Output claim remains `plausibility_only`.
- Kernel `χ` values are not a Kim–Moriya residual.
- Transverse was not evaluated as `evaluate_lindhard`.
- `"n/a"` is not numeric `0`. Residuals stay unmerged.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This report does not close Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open further `src/` / `tests/` / CMake work.
