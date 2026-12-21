# Phase 1 port — Kim–Moriya plausibility comparison run report

**Status:** `RUN_RECORDED`. Separately directed `plausibility_only` comparison evaluation under `KM-EXECUTION-PROFILE-001`, `KM-COMPARISON-RUN-PROTOCOL-001`, and `KM-SCR-CONTROL-GRID-SPEC-001`. Not Kim–Moriya agreement. Not Moriya SCR closure. Not PHYSICS / SC. Not an AUTH close.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_execution_profile.md`](kim_moriya_execution_profile.md) · [`kim_moriya_comparison_run_protocol.md`](kim_moriya_comparison_run_protocol.md) · [`kim_moriya_scr_control_grid_spec.md`](kim_moriya_scr_control_grid_spec.md) · [`kim_moriya_gate_audit_record.md`](kim_moriya_gate_audit_record.md) · [`s5_s8_regression_smoke_note.md`](s5_s8_regression_smoke_note.md)  
**Authored:** 2026-12-21

---

## 0. Run header

| Field | Value |
|-------|-------|
| `run_id` | `KM-COMPARISON-RUN-REPORT-001` |
| Matching profile | `KM-EXECUTION-PROFILE-001` |
| Matching protocol | `KM-COMPARISON-RUN-PROTOCOL-001` |
| Matching grid spec | `KM-SCR-CONTROL-GRID-SPEC-001` |
| `status` | `RUN_RECORDED` |
| Evaluation mode | Non-mutating. Existing S5–S8 / Gate 1–5 records only |
| Smoke policy | `no_new_smoke`. No CTest smoke re-run. No new samples |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |

This run evaluates existing records against the adopted draft SCR grid and the Gate 1–5 protocol. It does not generate new smoke. It does not fill `chi_spin_retarded`. It does not ingest into Keldysh.

A recorded plausibility evaluation is not Kim–Moriya agreement, not Moriya SCR closure, and not PHYSICS / SC.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this run | `17369bd79ba39a3341e80fe2c81c29107b5a4bb4` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res was checked by `stat` / `shasum` only. Dual-Res HDF5 contents were not opened. `dualres_reads=0`.

---

## 2. Adopted grid and no-new-smoke policy

| Field | Adopted value | Run holding |
|-------|---------------|-------------|
| `q_bar_c` | `0.25` | Adopted from `KM-SCR-CONTROL-GRID-SPEC-001` |
| `omega_bar_c` | `0.15` | Adopted from the same draft grid |
| `q_bar_max` | `1.0` | Charge mesh `q̄~50` stays off this grid |
| `omega_bar_max` | `1.0` | Charge mesh `ω̄~30` stays off this grid |
| `|ζ|` bound | `<= 0.2` | Smoke `|ζ|=0.05` sits below the ceiling |
| `q=0` | Reject first | Held |
| `q_floor` | `1.0e-4` after rejection | Held |
| Smoke seeds | `q_bar=0.50`, `omega_bar=0.30` | Labeled `outside SCR control` |
| S5–S8 records | Existing engineering records | Labeled `outside SCR control` |
| New smoke | None generated | `no_new_smoke` held |

Classification of the existing smoke point:

- `q=0` rejected first.
- `0.50 >= 1.0e-4`.
- `0.50 > 0.25` and `0.30 > 0.15`.
- Therefore `inside_adopted_scr_window=False`.
- Required label: `outside SCR control`.

Charge defaults `q̄~50` / `ω̄~30` were not mixed into this evaluation.

---

## 3. Read-only checks executed

No CTest smoke, no new `(q, ω)` sample, and no Dual-Res HDF5 open were executed.

### 3.1 Record-match and SCR-window classification

Command: a Lindhard-local Python record scan of existing docs, followed by classification of `q_bar=0.50` / `omega_bar=0.30` against the adopted draft grid.

Observed stdout:

```text
PASS: s5s8 contains 'r_mix_G=1.544911e-01'
PASS: s5s8 contains 'r_mix_D=3.301112e-01'
PASS: s5s8 contains 'r_schur=n/a'
PASS: s5s8 contains 'r_schur=0'
PASS: s5s8 contains 'r_parquet_axb=5.5511151231257827e-17'
PASS: s5s8 contains 'r_mix_G=n/a'
PASS: s5s8 contains 'physics_sc_claimed=0'
PASS: s5s8 contains 'HEDIN_SK_BASELINE'
PASS: s5s8 contains 'SMOKE_OUTER_PARQUET'
PASS: gate contains 'Gate 1 — Channel separation'
PASS: gate contains 'Gate 2 — `q=0` rejection and `q_floor`'
PASS: gate contains 'Gate 3 — SCR window versus `outside SCR control`'
PASS: gate contains 'Gate 4 — Unmerged residuals and `"n/a"` preservation'
PASS: gate contains 'Gate 5 — Q-μ pre-block versus full low-T ladder'
PASS: gate contains '`outside SCR control`'
PASS: profile contains 'no_new_smoke'
PASS: profile contains 'q_bar_c=0.25'
PASS: profile contains 'omega_bar_c=0.15'
PASS: grid contains 'q_bar=0.50'
PASS: grid contains 'outside SCR control'
PASS: protocol contains 'plausibility_only'
PASS: criteria contains '`q_bar` | `0.50`'
PASS: criteria contains '`omega_bar` | `0.30`'
SMOKE_POINT q_bar=0.50 omega_bar=0.30 zeta=0.05
q=0_rejected_first=True
q_bar>=q_floor=True
inside_adopted_scr_window=False
required_label=outside SCR control
charge_defaults_mixed=False
checks_failed=0
```

Exit code: `0`.

### 3.2 Lock and forbidden-path checks

Commands:

```text
rg -n "lindhard_jellium_dual_used = 0|physics_sc_claimed = false|production_ion_mass_ratio = 1836.15267343|kk_default_q_bar = 0.50|kk_default_omega_bar = 0.30|kk_q_floor_stage0 = 1.0e-4" simulator/include/mosaiq/lindhard/phase1/Phase1Guards.hpp simulator/include/mosaiq/lindhard/phase1/FeJelliumState.hpp simulator/include/mosaiq/lindhard/phase1/KkLadderAudit.hpp
rg -n "MOSAIQ_LINDHARD_BUILD_PHASE1" simulator/CMakeLists.txt
rg -n "evaluate_lindhard\(WaveVector" simulator/src/engine/Lindhard.hpp
git diff --stat -- src tests simulator/src simulator/include simulator/tests docs/spin_polarization/phase1_port/open_questions.md docs/spin_polarization/phase1_port/governance_lock.md
```

Observed:

```text
simulator/include/mosaiq/lindhard/phase1/Phase1Guards.hpp:20:inline constexpr int lindhard_jellium_dual_used = 0;
simulator/include/mosaiq/lindhard/phase1/Phase1Guards.hpp:23:inline constexpr bool physics_sc_claimed = false;
simulator/include/mosaiq/lindhard/phase1/FeJelliumState.hpp:22:inline constexpr double production_ion_mass_ratio = 1836.15267343;
simulator/include/mosaiq/lindhard/phase1/KkLadderAudit.hpp:23:inline constexpr double kk_default_q_bar = 0.50;
simulator/include/mosaiq/lindhard/phase1/KkLadderAudit.hpp:24:inline constexpr double kk_default_omega_bar = 0.30;
simulator/include/mosaiq/lindhard/phase1/KkLadderAudit.hpp:29:inline constexpr double kk_q_floor_stage0 = 1.0e-4;
20:option(MOSAIQ_LINDHARD_BUILD_PHASE1
101:if(MOSAIQ_LINDHARD_BUILD_PHASE1)
104:            "MOSAIQ_LINDHARD_BUILD_PHASE1 cannot be enabled with AS_SUBPROJECT")
35:[[nodiscard]] LindhardResult<T> evaluate_lindhard(WaveVector<T> q,
FORBIDDEN_DIFF_EXIT:0
```

`simulator/CMakeLists.txt` line 22 remains `OFF`. `evaluate_lindhard` remains four-argument. Forbidden-path diff was empty.

### 3.3 Keldysh and Dual-Res read-only inspection

Commands:

```text
git -C /Users/igkim/Developments/MosaiQ-Keldysh rev-parse HEAD origin/main
git -C /Users/igkim/Developments/MosaiQ-Keldysh status --porcelain | wc -l
shasum -a 256 /Users/igkim/Developments/MosaiQ-Keldysh/artifacts/22_38_qft_dualres_8x8x8_sealed.h5
stat -f '%Sp %Lp %Sm' -t '%Y-%m-%d %H:%M:%S %Z' /Users/igkim/Developments/MosaiQ-Keldysh/artifacts/22_38_qft_dualres_8x8x8_sealed.h5
```

Observed:

```text
eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6
eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6
      49
a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6  /Users/igkim/Developments/MosaiQ-Keldysh/artifacts/22_38_qft_dualres_8x8x8_sealed.h5
-r--r--r-- 444 2026-11-18 23:03:58 KST
```

Untracked `artifacts/22_38_d5_live_work/` remained present. Keldysh was not reverted, cleaned, or overwritten.

---

## 4. Gate 1–5 evaluation against existing records

No gate was waived. No new comparison mesh was executed.

### Gate 1 — Channel separation

| Check | Run observation | Status |
|-------|-----------------|--------|
| Longitudinal `k_{Fσ}` | `FeJelliumState::fermi_wavevector_from_spin_density` remains the species-local map | **PASS** |
| Transverse path | `transverse_path_invokes_charge_rpa()` returns `false` | **PASS** |
| Charge / ion mass | Production `1836.15267343`. Phase 1 Fe mass `55.845 × 1836.15267343` | **PASS** |
| Charge constants off spin | Spec / criteria keep `W_ζ`, Coulomb softening, and `(3/(2π))·(7/40)` out of spin comparison | **PASS** |
| Q-Fe1 occupancy | Smoke `ζ=0` / `0.05` remain parameters | **HOLD** |

Non-equivalence: Gate 1 PASS is channel isolation. It is not Kim–Moriya agreement.

### Gate 2 — `q=0` rejection and `q_floor`

| Check | Run observation | Status |
|-------|-----------------|--------|
| `q=0` rejected first | Protocol and Q-μ3 hold `q=0` as a non-sample | **PASS** |
| `q_floor` after rejection | `kk_q_floor_stage0=1.0e-4`. Smoke `q_bar=0.50` sits above the floor | **PASS** |
| Q-WT1 | WT remains diagnostic | **HOLD** |

Non-equivalence: Gate 2 PASS is rejection / floor discipline. It is not Goldstone closure.

### Gate 3 — SCR window versus `outside SCR control`

| Check | Run observation | Status |
|-------|-----------------|--------|
| Smoke samples | `q_bar=0.50`, `omega_bar=0.30` classified `inside_adopted_scr_window=False` | **PASS** as labeling |
| Outside-window label | Required label remains `outside SCR control` | **PASS** as labeling |
| S5–S8 records | Existing engineering records remain `outside SCR control` | **PASS** as labeling |
| Charge defaults | `q̄~50` / `ω̄~30` not mixed into this evaluation | **PASS** |
| Moriya SCR control window | Adopted draft `q_c` / `ω_c` exist. No in-window comparison mesh was executed under `no_new_smoke` | **HOLD** |
| Q-EP1 | Migdal, `K_ep=0`. Dual-ω recorded only | **HOLD** |

Non-equivalence: labeling smoke samples `outside SCR control` is not Moriya SCR closure.

### Gate 4 — Unmerged residuals and `"n/a"` preservation

| Field | Track | Recorded value | Run holding |
|-------|-------|----------------|-------------|
| `r_mix_G` | `HEDIN_SK_BASELINE`, `α=0.35` | `1.544911e-01` | Unmerged |
| `r_mix_D` | `HEDIN_SK_BASELINE`, `α=0.35` | `3.301112e-01` | Unmerged |
| `r_schur` | Hedin | `"n/a"` | String preserved. Not numeric `0` |
| `r_schur` | `SMOKE_OUTER_PARQUET`, `α=1.0` | `0` | Algebraic machine residual. Not SC |
| `r_parquet_axb` | `SMOKE_OUTER_PARQUET`, `α=1.0` | `5.5511151231257827e-17` | Unmerged |
| `r_mix_G` | Parquet | `"n/a"` | String preserved. Not numeric `0` |
| `claim` | Output stamp | `plausibility_only` | Held |
| `physics_sc_claimed` | Guard | `false` | Held, including `r_schur=0` |

Non-equivalence: Gate 4 PASS is residual hygiene. It is not SC and not Kim–Moriya agreement.

### Gate 5 — Q-μ pre-block versus full low-T ladder

| Check | Run observation | Status |
|-------|-----------------|--------|
| Q-μ1–Q-μ7 pre-block | Existing record: `δ_μ=0.05`. `q=0` rejected first | **PASS** |
| Full low-T ladder | Pre-block record is not a full `80→0` K ladder pass | **HOLD** |
| Forbidden reading | Q-μ pre-block is not promoted | **PASS** as labeling |

Non-equivalence: Gate 5 PASS is pre-block / full-ladder separation. The full low-T ladder remains HOLD.

---

## 5. Plausibility summary

| Item | Result |
|------|--------|
| Run executed | Yes. Non-mutating evaluation of existing records |
| New smoke generated | No |
| Smoke / S5–S8 SCR label | `outside SCR control` |
| Gate 1–5 | Not waived. PASS / HOLD as recorded above |
| Residuals | Unmerged. `"n/a"` preserved as strings |
| Claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Kim–Moriya agreement | Not claimed |
| Moriya SCR closure | Not claimed |
| AUTH-K3 / T2 / T3 | Deferred / OPEN / HELD |

This run reuses S5–S8 engineering numbers. Those numbers are not a Kim–Moriya score.

---

## 6. Fact / Inference / Proposal

**Fact.** This report records a separately directed `plausibility_only` Kim–Moriya comparison evaluation on HEAD `17369bd79ba39a3341e80fe2c81c29107b5a4bb4`. The evaluation was non-mutating and used existing S5–S8 / Gate 1–5 records. `no_new_smoke` held. No CTest smoke was re-run. The adopted draft grid is `q_bar_c=0.25`, `omega_bar_c=0.15`, `q_bar_max=1.0`, `omega_bar_max=1.0`, `|ζ| <= 0.2`, with `q_floor=1.0e-4` after `q=0` rejection. Existing `q_bar=0.50` / `omega_bar=0.30` and S5–S8 records are labeled `outside SCR control` because `0.50 > 0.25` and `0.30 > 0.15`. Gate 1 channel separation PASS, Q-Fe1 HOLD. Gate 2 `q=0` / `q_floor` PASS, Q-WT1 HOLD. Gate 3 labeling PASS, Moriya SCR window HOLD, Q-EP1 HOLD. Gate 4 residual non-merging and `"n/a"` preservation PASS. Gate 5 Q-μ separation PASS, full low-T ladder HOLD. Residuals: Hedin `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`; Parquet `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. `physics_sc_claimed=false`. AUTH-K3 remains `DEFERRED_OUT_OF_SCOPE`. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held by `stat` / `shasum` only. `dualres_reads=0`. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** A no-new-smoke evaluation can classify existing engineering records against an adopted draft SCR window without generating a comparison mesh. Because the only available smoke point lies outside `q_bar_c=0.25` / `omega_bar_c=0.15`, the run can complete as a labeled plausibility evaluation while the Moriya SCR window remains HOLD. Unmerged residuals of order `10^{-1}` and algebraic residuals near machine zero still do not form Kim–Moriya agreement.

**Proposal.** Keep this file as a plausibility run report. Do not treat it as Kim–Moriya agreement or Moriya SCR closure. Do not generate new smoke from this report. Do not relabel `q_bar=0.50` / `omega_bar=0.30` or S5–S8 records as SCR-controlled. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this report.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- Output claim remains `plausibility_only`.
- No new smoke was generated.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- Q-μ pre-block is not a full low-T ladder physics pass.
- `r_schur=0` is not SC. `"n/a"` is not numeric `0`. Residuals stay unmerged.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This report does not close Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
