# Q-μ sinc / FP audit — tolerance draft v3

**Status:** `Q_MU_SINC_FP_TOLERANCE_DRAFT_V3`. Current pre-run gating values. **No sweep was executed.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Supersedes:** [`tolerance_draft_v2.md`](tolerance_draft_v2.md). v2 and [`tolerance_draft_v1.md`](tolerance_draft_v1.md) are kept unedited as historical records.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `e02b2d5b36d8a751f810acf04fe7650f2a5c8b1e`

---

## 1. What v3 changes

| Item | v2 | v3 |
|------|----|----|
| `tol_th` combination | Both parts required, marked as an interpretation | Both parts required, **confirmed by directive**. Meeting one part is never a pass |
| Trend gate at rounding level | No rule, so a converged sequence could fail | Rounding-floor rule in §3 |
| Everything else | | Unchanged |

---

## 2. Limits in force

| Name | Quantity | Limit |
|------|----------|-------|
| `tol_rung` | `\|Fp128 − Fp64\|` on one grid | `<= 1e-12` |
| `tol_rung` | `\|Fp256 − Fp128\|` on one grid | `<= 1e-30` |
| `tol_rung` trend | `\|Re χ(N_next) − Re χ(N_prev)\|` between successive grids, on each rung | Must decrease, subject to §3 |
| `tol_abs` | `E_abs`, production against reference | `<= 1e-6` |
| `tol_th` | Thermal-shift error against the reference shift | `<= 0.1` relative **and** `<= 1e-5` absolute |
| `tol_ref` | Self-convergence of the independent reference | `<= 1e-6` |
| `tol_n` | Absolute residual of the fixed-density equation for `γ(T)` | `<= 1e-6` |
| `ε_trunc` | Finite extent and cut only | Fp64 `<= 1e-4` (diagnostic ceiling), Fp128 `<= 1e-6`, Fp256 `<= 1e-8`. Hold if it exceeds the reference `T=0` shift |
| `ε_thermal` | Thermal survival | `t0_delta > 0` and the cutoff has not removed every node. Node survival is `"n/a"` on `fd_only` rows |
| `ε_mono` | Monotonicity | `mono_hold=1`. `mono_hold=0` blocks floor promotion |
| Fallback | Every rung | `fallback_flag=0` and no `PRECISION_HOLD`. `ulp_downcast` is recorded only |

Every row must hold. The explanations in v2 §2 and the definitions in v2 §3 stay in force. The `τ=0.02` jump stays on `HOLD` until a separate directive.

---

## 3. Rounding-floor rule for the trend gate

### 3.1 Floor constant

\[
\mathrm{floor} = 64\,\varepsilon_{\mathrm{rung}}\,\max\bigl(1,\ |\mathrm{Re}\,\chi(N_{prev})|,\ |\mathrm{Re}\,\chi(N_{next})|\bigr)
\]

| Rung | `ε_rung` | Floor when `\|Re χ\| ≤ 1` |
|------|----------|----------------------------|
| Fp64 | `2^-52` | `1.4e-14` |
| Fp128 | `2^-112` | `1.2e-32` |
| Fp256 | `2^-236` | `5.8e-70` |

`ε_rung` follows the nominal IEEE formats. The factor 64 is a fixed margin for accumulated rounding, chosen before any sweep. It is not fitted to output. If real rounding noise is larger than this floor, the sequence fails; the floor is not raised to fit.

### 3.2 Status of each change

| Status | Condition | Counts toward a pass |
|--------|-----------|----------------------|
| `unresolved` | At or below the floor, with no earlier change above it | No |
| `pending` | First change above the floor | No |
| `decreasing` | Above the floor and smaller than the previous change | Yes |
| `floor_reached` | At or below the floor, after an earlier change above it | Yes, if §3.3 holds |
| `failed` | Not smaller than the previous change, or back above the floor after reaching it | No. The whole sequence fails |

`trend_floor_reached=1` is logged for every change at or below the floor, including `unresolved` ones. **The flag alone is not a pass; the status decides.**

The `unresolved` status matters for electrons. At 80 K and `γ=1` the recorded shift is `0` at both `h` and `h/16`, because neither grid sees the thermal layer. That zero change is at the floor but shows no convergence. Leading `unresolved` changes are skipped, and the trend is judged from the first change above the floor.

### 3.3 Conditions for a floor pass

All of these are required:

1. The floor constant used is recorded in the row.
2. `fallback_flag=0` and no `PRECISION_HOLD` on every grid in the sequence.
3. An earlier change above the floor exists, and no change in the sequence has `failed`.
4. For a thermal-shift decision, the floor is below `0.1` times the reference shift.
5. Every other §2 limit holds. A floor pass settles the trend gate only.

A missing floor constant fails the gate. The final status must be `decreasing` or `floor_reached`.

---

## 4. Floor rules for `T_min`

1. `T_min` must hold at its own temperature and at every tested temperature above it.
2. `electron_majority`, `electron_minority`, and `ion_fe` are judged separately and never averaged.
3. Any failure, exclusion, invalid rung, missing row, or `"n/a"` in a required criterion fails that temperature. Node survival on `fd_only` rows is the one exception.
4. A range that crosses the `τ=0.02` switch cannot supply a floor while the jump is on `HOLD`.
5. If no temperature qualifies, record `"not_established"`. Never record `0`.
6. Values are not changed after sweep output is seen. A change needs a new version and directive.

On existing recorded rows, all three species remain `"not_established"`, for the reasons in v2 §4.1.

---

## 5. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint / prior lock observation | `b6a6be91da0430a487e3dbe306dab7888469d7fe` / `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Keldysh HEAD / dirty porcelain | `5861f7e713d7f07bd645f721f92862c835d413e7` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 6. Fact / Inference / Proposal

**Fact.** v3 confirms that both parts of `tol_th` are required and adds a rounding-floor rule. All other v2 limits are unchanged. The directive asked for a recorded floor constant without giving its value; the factor 64 and the `unresolved` status are the choices made here. No sweep was run.

**Inference.** The Fp64 floor is far below `0.1` times the recorded electron shifts, including about `3.4e-11` at 1 K, so it should not hide a thermal-shift error.

**Proposal.** Add audit-only grid shift, `γ ≤ 0` support, and the trend-status fields. Keep the `T_min` sweeps for a separate directive.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not execute a sweep or establish any `T_min`.
- Reaching the rounding floor is not quadrature accuracy.
- Does not lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change the production kernel or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
