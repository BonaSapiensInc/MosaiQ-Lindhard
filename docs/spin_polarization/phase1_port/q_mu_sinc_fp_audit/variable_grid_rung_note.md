# Variable grids on Fp128 / Fp256

**Status:** `Q_MU_VARIABLE_GRID_RUNG_NOTE`. Records audit-only code for the Stage 4 and Stage 5 prerequisite. **All `T_min` sweeps remain unexecuted.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`tolerance_draft_v4.md`](tolerance_draft_v4.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `ff94621d4ab246b3e0fc9378ede64179f71fb758`. Tests used that tree plus the source changes recorded with this note.

---

## 1. What was added

| Item | Behavior |
|------|----------|
| Grid | Step, half-node count, cut multiplier, and `grid_shift` now apply on Fp64, Fp128, and Fp256. Both the `fd_only` and excised paths are covered |
| Same grid | Every rung uses the same binary64 step. The ladder instead rounds `√(7π/128)` on each rung, so its values can differ from these by the step rounding |
| Explicit request | Only the requested rung runs. `allow_promote=true` throws. A failed rung is never replaced |
| Holds | `fallback_flag` and `PRECISION_HOLD` come from the downcast audit. A held row gets `row_disposition=precision_hold_excluded` |
| Rung comparison | Checks both `tol_rung` limits. It needs one Fp64, one Fp128, and one Fp256 row at the same sample, grid, and path, and it fails if any row is held |
| Trend | The v3 §3 rule now runs on Fp128 and Fp256, with changes taken in binary256 and the floor of that rung |
| Diagnostic row | Adds `rung_request`, `precision_hold_reason`, and `ulp_downcast` to `lindhard.phase1.kk_quadrature_diag.v1`. The default request is still Fp64 |

The code is Phase 1 only. The production kernel and its `N=128` grid are unchanged. The ladder shares the high-rung sums but keeps its own fixed grid. The reference is still binary64.

---

## 2. Tests

Build directories and the source copy were outside the repository.

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 35/35, including the new `Phase1KkVariableGridRungs` |
| `test_phase1_kk_precision_ladder` | `0` | Log identical to the run before this change |

The first run of the new test failed. It expected changes below `1e-16` by `h/16`, but the change there was `2.0e-14`. The grids were extended to `h/64`; the bound was not loosened.

---

## 3. Point checks

All samples are off the temperature ladder. They test the code and are not a sweep.

### 3.1 Rung agreement

Nine cases at `h`, `h/2`, and `h/4` cover shifted grids, half extent, `γ=-13`, and `τ=0`.

| Difference | Largest value | Limit |
|------------|---------------|-------|
| `\|Fp128 − Fp64\|` | `6.1e-16` | `1e-12` |
| `\|Fp256 − Fp128\|` | `1.2e-36` | `1e-30` |

**Agreement between rungs is not accuracy.** At `τ=0.3` on the production grid, the Fp256 row still differs from the reference by `2.7e-03`.

### 3.2 Step refinement at `τ=0.3`, `fd_only`

| Step pair | Fp128 change | Fp256 change |
|-----------|--------------|--------------|
| `h` → `h/2` | `2.7e-03` | `2.7e-03` |
| `h/2` → `h/4` | `7.9e-05` | `7.9e-05` |
| `h/4` → `h/8` | `5.2e-08` | `5.2e-08` |
| `h/8` → `h/16` | `2.0e-14` | `2.0e-14` |
| `h/16` → `h/32` | `1.4e-25` | `1.4e-25` |
| `h/32` → `h/64` | `9.5e-36`, `floor_reached` | `7.3e-50`, `decreasing` |

### 3.3 Cost

On the test machine, one `fd_only` value at `h/64` took about 0.36 s on Fp128 and 1.25 s on Fp256. Cost grows in proportion to the node count. Scaled to the finest electron factor, `h/4096`, that is about 23 s and 80 s per value. This is an estimate and was not run.

---

## 4. Still missing

Both items that blocked every sweep now exist. The items below still block the stages that use them, and any run needs its own directive.

- `residual_nodes_near_edge` and `shift_status` fields (Stage 1). Added later, see [`row_gate_fields_note.md`](row_gate_fields_note.md).
- `species`, `density_residual_unity`, and `gamma_unity_status` fields for v4 §3 (Stage 3). Added later, see [`row_gate_fields_note.md`](row_gate_fields_note.md).
- A reference precise enough for electron shifts near 1 K (Stages 1, 2).
- Run HEAD in the ladder log.

---

## 5. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain | `3a81a913586009afe04276df4ea035ec97e53f46` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 6. Fact / Inference / Proposal

**Fact.** Fp128 and Fp256 accept variable audit grids, and every tested case meets `tol_rung`. Both suites pass, and the ladder log is unchanged.

**Inference.** At `τ=0.3` the grid error, not rounding, limits the production value. The finest electron grids look affordable for single values on both rungs, but electron convergence at those steps was not tested.

**Proposal.** Add the Stage 1 and Stage 3 fields next. Then improve the reference before judging electron rows near 1 K.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established. All three species stay `"not_established"`.
- Does not execute any stage or explain the `τ=0.02` jump.
- Does not lift Q-μ HOLD or resolve the `mono_hold=0` exception.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
