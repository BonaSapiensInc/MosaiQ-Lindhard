# Fixed-density `γ(T)` solver

**Status:** `Q_MU_FIXED_DENSITY_GAMMA_NOTE`. Records an audit-only solver for the Stage 3 prerequisite. **Stage 3 and all `T_min` sweeps remain unexecuted.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`tolerance_draft_v3.md`](tolerance_draft_v3.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `b302db8743fbcc8642d561ddb7757eab2b12ffd5`. Tests used that tree plus the source changes recorded with this note.

---

## 1. What was added

The solver finds `γ` from the protocol §3 equation, in units of each species' own `E_F`:

\[
\int_0^\infty \frac{\sqrt{x}\,dx}{e^{(x-\gamma)/\tau}+1} = \frac{2}{3}
\]

| Item | Behavior |
|------|----------|
| Method | Gauss–Legendre density integral and bisection down to adjacent binary64 values. For `γ ≥ 60τ` only the small thermal part is integrated, which avoids cancellation |
| Tolerance check | `within_tol_n=1` needs `\|residual\|` plus the quadrature error to be `<= 1e-6` |
| `γ ≤ 0` | Throws unless the caller permits it. The sample then carries `gamma_nonpositive_audit=1`. A positive root never carries it |
| Diagnostic row | Adds `gamma_rule`, `density_residual`, and `within_tol_n` to `lindhard.phase1.kk_quadrature_diag.v1`. Existing fields are unchanged |
| Wrong `γ` | The residual is recomputed for each `fixed_density` row. A row outside `tol_n` gets `row_disposition=density_residual_excluded` |
| Promotion | Every row has `allow_promote=0`, and none can feed `G` |

`gamma_rule` is `fixed_density`, `fixed_unity` (`γ=1`), or `fixed_probe` (any other chosen `γ`). The code is Phase 1 only. The production kernel and the ladder runner are unchanged, and the ladder still rejects `γ ≤ 0`.

---

## 2. Tests

Build directories and the source copy were outside the repository.

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 34/34, including the new `Phase1KkFixedDensityGamma` |
| `test_phase1_kk_precision_ladder` | `0` | Log identical to the previous run |

The roots are checked against the low-`τ` Sommerfeld expansion, the high-`τ` fugacity series, and the closed form for `γ=0` at `τ=0.98873`. They also agree within `1.2e-12` with the engine's existing `find_chemical_potential`, which uses a different quadrature and root finder.

---

## 3. Solved values

These are `γ` values only. No fixed-density `Re χ` was evaluated at a ladder temperature.

| `T` (K) | Majority `γ−1` | Minority `γ−1` | Ion `γ` |
|---------|----------------|----------------|---------|
| 80 | `-2.929e-07` | `-3.347e-07` | `-231.379` |
| 40 | `-7.322e-08` | `-8.368e-08` | `-94.949` |
| 20 | `-1.831e-08` | `-2.092e-08` | `-37.069` |
| 10 | `-4.576e-09` | `-5.230e-09` | `-13.282` |
| 4 | `-7.322e-10` | `-8.368e-10` | `-2.436` |
| 1 | `-4.576e-11` | `-5.230e-11` | `0.745506` |
| 0 | `0` | `0` | `1` |

All residuals are below `1e-14`. At `q̄=0.50`, `ω̄=0.30`, none of these `γ` values falls in the `ω≈μ` window.

**`tol_n` does not constrain the electrons.** At `γ=1` the density residual is at most `3.35e-07` on the electron ladder, already inside `1e-6`. A `fixed_density` row that wrongly kept `γ=1` would therefore pass. The solver avoids this by converging far below `tol_n`, but the row check cannot detect it. The gap closes only above `τ≈1.10e-3`, about 148 K for the majority and 138 K for the minority. The ion rows are not affected.

---

## 4. Still missing

- Variable grids on Fp128 / Fp256. Added later, see [`variable_grid_rung_note.md`](variable_grid_rung_note.md).
- `residual_nodes_near_edge` and `shift_status` fields. Added later, see [`row_gate_fields_note.md`](row_gate_fields_note.md).
- Off-ladder temperatures on all rungs, enough reference precision for electron shifts near 1 K, and the run HEAD in the ladder log.
- A Stage 3 driver. It must check the `ω≈μ` window for each solved `γ`, because the sample builder does not.

---

## 5. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain | `29ee06b9defe08456171278702f29fb95522159e` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 6. Fact / Inference / Proposal

**Fact.** The solver meets `tol_n` at every ladder temperature for all three species. The ion `γ` is negative from 80 K to 4 K and `0.7455` at 1 K. For electrons, `γ=1` already meets `tol_n` on the whole ladder.

**Inference.** For ions, holding `γ=1` is far from holding density, so Stage 3 can change the reading of the 1 K → 0 K reversal. Whether it does is not known, because `Re χ` was not compared.

**Proposal.** Add the variable Fp128 / Fp256 grids next. In a later tolerance version, also require the residual to be small against the residual at `γ=1`, so that electron rows are tested. That rule is now in [`tolerance_draft_v4.md`](tolerance_draft_v4.md) §3. It was coded later, see [`row_gate_fields_note.md`](row_gate_fields_note.md).

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established. All three species stay `"not_established"`.
- Does not execute Stage 3 or say whether the ion reversal survives at fixed density.
- Does not lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance, the production kernel, or the ladder.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
