# Stage 1 audit run: cut, step, extent, and grid shift

**Status:** `Q_MU_SINC_FP_STAGE1_RUN_NOTE`. Records one Stage 1 audit run. **`T_min` is `"not_established"` for all three species.** Stages 2–5 remain unexecuted. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`tolerance_draft_v4.md`](tolerance_draft_v4.md) · [`row_gate_fields_note.md`](row_gate_fields_note.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Run HEAD (parent / pre-commit):** `660881e2fa0b29e752d1cc0b9a833b1c6a54f94a`

---

## 1. Scope and provenance

Sample: `q̄=0.50`, `ω̄=0.30`, `γ=1`, `ζ=0.05`. Limits are those of v4, fixed in `ff94621d4ab246b3e0fc9378ede64179f71fb758` and unchanged after output was seen.

| Species | Executed | `not_run` | Steps |
|---------|----------|-----------|-------|
| `electron_majority`, `electron_minority` | 80 K | 40, 20, 10, 4, 1 K | `h/f`, `f = 1, 16, 256, 1024, 4096` |
| `ion_fe` | 80, 40, 20, 10, 4, 1 K | None | `h/f`, `f = 1, 2, 4, 8` |

- The seven shifts ran at the coarsest and finest steps. The step trend ran at shift 0. Extent (`L/2`, `2L`) and cut (`20τ`, `80τ`, none; electrons only) were varied one at a time from the default at both steps. Everything ran on Fp64, Fp128, and Fp256.
- The driver was built outside the repository and calls only the committed audit code.
- 522 rows were produced and 0 excluded. Every row has `fallback_flag=0`.

| Item | Value |
|------|-------|
| Command / exit code | `./stage1 4096` / `0` |
| `stage1.cpp` sha256 | `5d4fc466954085f77fba6bbe427ac3273bbfca346f9de55fa4093c58ad02aa9e` |
| `stage1.log` sha256 | `e83309d419a2f9fbdd5723acaf870b979de47ca7ab3b6f87771c9fd9bdc4c27d` |
| Toolchain | Apple clang 21.0.0, x86_64 target, macOS 26.7.3 |

An earlier run with the electron grid stopped at `h/256` checked the driver only. It is not used below.

---

## 2. Electrons at 80 K

### 2.1 Shift sets

All three rungs give the same status and the same printed digits:

| Species | Step | `residual_nodes_near_edge` | Spread | Worst deviation | Reference shift | `shift_status` |
|---------|------|----------------------------|--------|-----------------|-----------------|----------------|
| majority | `h` | 0 | `3.388e-04` | `3.386e-04` | `2.163e-07` | `layer_missed` |
| majority | `h/4096` | 23 | `7.387e-09` | `6.149e-09` | `2.163e-07` | `shift_stable` |
| minority | `h` | 0 | `3.622e-04` | `3.619e-04` | `2.471e-07` | `layer_missed` |
| minority | `h/4096` | 25 | `7.387e-09` | `6.149e-09` | `2.471e-07` | `shift_stable` |

### 2.2 Step trend at shift 0

Changes in `Re χ` between successive steps, in the order `h → h/16 → h/256 → h/1024 → h/4096`:

| Species | Rung | Changes | Trend gate |
|---------|------|---------|------------|
| majority | Fp64 | `0`, `6.98e-08`, `1.39e-07`, `1.21e-08` | Fails |
| majority | Fp128, Fp256 | `1.13e-21`, `6.98e-08`, `1.39e-07`, `1.21e-08` | Fails |
| minority | Fp64 | `0`, `8.95e-08`, `1.50e-07`, `1.20e-08` | Fails |
| minority | Fp128, Fp256 | `1.15e-20`, `8.95e-08`, `1.50e-07`, `1.20e-08` | Fails |

The changes grow until the grid reaches the thermal layer, then shrink. v3 §3 makes `failed` permanent within a sequence, so the last decrease does not recover the gate.

### 2.3 Cut and extent

| Control | Largest change at `h` | Largest change at `h/4096` |
|---------|-----------------------|----------------------------|
| Cut `20τ` | `0` | `6.7e-16` |
| Cut `80τ` or none | `2.9e-39` | `1.3e-24` |
| Extent `L/2` or `2L` | `0` | `0` |

All are within `ε_trunc`.

### 2.4 Temperatures not run

Smallest near-edge counts at `h/4096`, from node positions only. No `Re χ` was evaluated:

| Species | 40 K | 20 K | 10 K | 4 K | 1 K |
|---------|------|------|------|-----|-----|
| majority | 11 | 5 | 3 | 1 | 0 |
| minority | 12 | 6 | 3 | 1 | 0 |

These temperatures were left out by the run scope. They are `not_run`, not failures.

---

## 3. Ions

Every row is `fd_only`, so `shift_status` and the near-edge count stay `"n/a"`.

### 3.1 Audit-only secondary check

The check applies the plan §4.4.3 tests for held rows, reference error, spread, and both parts of `tol_th`. It uses **no node count**. A set that passes is `fd_only_shift_stable`. Any other set is `fd_only_unresolved`. These labels exist only in this note and the driver log. They do not replace `shift_status`.

Fp64 values. Fp128 and Fp256 give the same labels:

| `T` (K) | Step | Spread | Worst deviation | `E_abs`, shift 0 | Secondary check |
|---------|------|--------|-----------------|------------------|-----------------|
| 80 | `h` | `1.8e-13` | `1.4e-13` | `2.0e-14` | `fd_only_shift_stable` |
| 80 | `h/8` | `1.9e-13` | `1.2e-13` | `5.3e-15` | `fd_only_shift_stable` |
| 40 | `h` | `7.8e-14` | `6.2e-14` | `4.0e-15` | `fd_only_shift_stable` |
| 40 | `h/8` | `9.6e-14` | `6.9e-14` | `3.6e-15` | `fd_only_shift_stable` |
| 20 | `h` | `6.8e-13` | `7.0e-13` | `2.2e-14` | `fd_only_shift_stable` |
| 20 | `h/8` | `4.4e-14` | `2.8e-14` | `2.2e-15` | `fd_only_shift_stable` |
| 10 | `h` | `3.0e-09` | `3.0e-09` | `2.1e-11` | `fd_only_shift_stable` |
| 10 | `h/8` | `2.2e-14` | `1.7e-14` | `2.4e-15` | `fd_only_shift_stable` |
| 4 | `h` | `7.5e-06` | `8.1e-06` | `6.2e-07` | `fd_only_shift_stable` |
| 4 | `h/8` | `9.5e-15` | `5.1e-15` | `4.1e-15` | `fd_only_shift_stable` |
| 1 | `h` | `5.5e-03` | `5.6e-03` | `5.8e-05` | `fd_only_unresolved` |
| 1 | `h/8` | `4.3e-15` | `5.2e-15` | `1.1e-15` | `fd_only_shift_stable` |

- At 1 K and `h`, the spread exceeds the `1e-5` absolute limit. The unshifted row also fails `tol_abs` and the absolute part of `tol_th`.
- At 4 K and `h`, the worst shifted row has `E_abs=8.1e-06`, above `tol_abs`, although the secondary check passes. The unshifted row passes.

### 3.2 Step trend and extent

| `T` (K) | Fp64 trend | Fp128 / Fp256 trend |
|---------|------------|---------------------|
| 80, 40, 20 | Does not pass: `unresolved` | Pass |
| 10, 4, 1 | Pass | Pass |

At 80–20 K every Fp64 change is at or below `2.2e-14`. No decrease above the rounding floor was seen, so v3 §3 leaves the sequence `unresolved`.

The largest extent change is `4.1e-10`, at 80 K with `L/2`. With `2L` it is at most `5.0e-34`. Both are within `ε_trunc`.

---

## 4. Gates common to all species

- **`tol_rung` between rungs:** met in every shift set. The largest values are `1.4e-13` for Fp128 against Fp64 and `3.5e-35` for Fp256 against Fp128.
- **`tol_ref`:** met. The largest reference error is `1.2e-14`.
- **`tol_n` and `gamma_unity_status`:** the solved `γ(T)` passes at every executed temperature. Both electron species are `distinct`. The residuals are `1.2e-17` and `3.6e-17`, against baselines of `2.9e-07` and `3.3e-07`. Ions are `"n/a"` for the baseline rule. This checks density only. All Stage 1 `Re χ` rows use `γ=1`, so their own status is `"n/a"`, and no fixed-density `Re χ` was evaluated.

---

## 5. Disposition

| Gate | Electrons, 80 K | `ion_fe` |
|------|-----------------|----------|
| Protocol §1 exit condition | Met at `h/4096` | Cannot be met: `shift_status="n/a"` |
| `tol_abs`, production row | Passes | Fails at 1 K |
| `tol_th`, production row | **Fails.** The thermal shift is `0`, so the relative error is 1 | Fails at 1 K |
| `t0_delta > 0`, ladder | **Fails.** `0` on every row | Nonzero above 0 K |
| Trend | **Fails** on all rungs | **Not passed** on Fp64 at 80, 40, 20 K |
| `mono_hold` | Not a deciding gate here | `0` on the 0 K row. `mono_exception_open` |
| Rung, reference, truncation, density, fallback | Pass | Pass |
| **`T_min`** | **`"not_established"`** | **`"not_established"`** |

For ions the trend at 80 K already blocks a floor, because `T_min` needs every tested temperature above it to pass.

---

## 6. Regression checks

Build directories and the source copy were outside the repository.

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 36/36 |
| `test_phase1_kk_precision_ladder` | `0` | Log byte-identical to the earlier one, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

---

## 7. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain, re-observed | `3a81a913586009afe04276df4ea035ec97e53f46` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 8. Fact / Inference / Proposal

**Fact.** Both electron species are `layer_missed` at the production step and `shift_stable` at `h/4096`, at 80 K. Their step trend fails on every rung. The ion secondary check passes everywhere except 1 K at the production step. No species passes all v4 gates.

**Inference.** For electrons at 80 K the limiting controls are the step and the node position, not the cut or the extent. Higher precision does not help, because all rungs agree. The electron trend failure comes from coarse grids that miss the thermal layer. The ion trend result at 80–20 K comes from values already converged at `h`. Neither is a sign that the finest grid is inaccurate, but both still count as not passed.

**Proposal.** Decide by separate directive whether a later tolerance version should start the electron trend at the first step that resolves the layer, and how it should treat a sequence that begins at the rounding floor. Any such rule would apply to a new run, not to this one. Decide separately whether the secondary ion check may ever support a floor.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established for any species.
- `shift_stable` at `h/4096` says nothing in favor of the production step.
- `fd_only_shift_stable` is an audit label. It is not `shift_stable`, does not meet the Stage 1 exit condition, and does not lift `mono_hold=0`.
- Does not execute Stages 2–5, lift Q-μ HOLD, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
