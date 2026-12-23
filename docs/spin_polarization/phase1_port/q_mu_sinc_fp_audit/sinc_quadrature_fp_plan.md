# Sinc-quadrature and FP-rung verification plan

**Status:** Part of `Q_MU_SINC_FP_AUDIT_AUX`. **Unexecuted in this commit.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`../kk_precision_ladder.md`](../kk_precision_ladder.md)

---

## 1. Parameters

| Parameter | Production value | Audit values |
|-----------|------------------|--------------|
| Half-node count `N` | `128` | Set by step and extent |
| Step `h` | `√(7π/128) ≈ 0.4145` | `h/f` at fixed extent |
| Extent `L = N·h` | `≈ 53.06` | `L/2`, `L`, `2L` at fixed step |
| Residual cut | `40τ` | `20τ`, `40τ`, `80τ`, none. Excised path only for `Re` |
| Grid shift | `0` | `0`, `1/8`, `1/4`, `3/8`, `1/2` of a step |
| Formula switch | `τ=0.02` | Unchanged. Both formulas evaluated on each side |
| Rung | Fp64 | Fp64, Fp128, Fp256 by explicit request |
| Sample | `q̄=0.50`, `ω̄=0.30`, `γ=1`, `ζ=0.05` | Same, plus fixed-density `γ(τ)` in Stage 3 |
| Reference | None | Principal-value Gauss–Legendre integral, no sinc grid, no cut |

Input order for every sample: `q=0` reject → `q_floor=1.0e-4` → `omega_near_mu_delta=0.05`, before any kernel call.

---

## 2. Prerequisites

The current code cannot run the whole plan. Each item needs a later directive that permits Phase 1 source and test edits. None requires a production-kernel change.

| Need | Current state | Used by |
|------|---------------|---------|
| Diagnostics for `γ ≤ 0` | **Available**, audit only. See [`grid_shift_gamma_audit_note.md`](grid_shift_gamma_audit_note.md) | Stage 3 |
| Fixed-density `γ(τ)` solver | Absent from the ladder and sensitivity diagnostics | Stage 3 |
| Grid shift | **Available**, audit only, Fp64 | Stage 1 |
| Variable grid on Fp128 / Fp256 | The high-rung sums are fixed at the 128-node grid | Stages 4, 5 |
| Temperatures outside the ladder on all rungs | The ladder runner uses its seven fixed temperatures | Stages 2, 4 |
| Reference error below the electron thermal shift | At 1 K the shift is about `1e-11` to `1e-10`, near the binary64 rounding floor | Stages 1, 2 |
| Run HEAD in the log | `git_lindhard` is a fixed default SHA | All |

A stage whose prerequisite is missing is recorded as `not_run`. It is not approximated with a different sample.

---

## 3. Tolerances

[`tolerance_draft_v3.md`](tolerance_draft_v3.md) (`Q_MU_SINC_FP_TOLERANCE_DRAFT_V3`) is the source for these values and for the gates on truncation, thermal survival, monotonicity, and fallback. It supersedes [`tolerance_draft_v2.md`](tolerance_draft_v2.md) and [`tolerance_draft_v1.md`](tolerance_draft_v1.md).

| Tolerance | Applies to | Value |
|-----------|------------|-------|
| `tol_abs` | `E_abs` | `<= 1e-6` |
| `tol_th` | Thermal-shift error | `<= 0.1` relative (`E_th`) and `<= 1e-5` absolute |
| `tol_rung` | Rung-to-rung difference on one grid | Fp128 against Fp64 `<= 1e-12`, Fp256 against Fp128 `<= 1e-30`. Changes between successive grids must also decrease on each rung, subject to the v3 §3 rounding-floor rule |
| `tol_ref` | Reference self-convergence | `<= 1e-6`. For thermal shifts, the measured error must also be small enough to decide `tol_th` |
| `tol_n` | Density residual of `γ(τ)` | `<= 1e-6` |

A run cannot start while any tolerance it needs is unset. Tolerances are fixed per species before the run and are not widened afterward. Electron values are not copied to ions.

---

## 4. Sweeps

### 4.1 Grid refinement (step only)

| Species | Factors `f` | Reason |
|---------|-------------|--------|
| `ion_fe`, ladder rows | `1, 2, 4, 8` | The recorded 1 K error falls below `1e-13` by `h/8` |
| `ion_fe`, near `τ=0.02` | `1, 2, 4, 8, 16, 32` | The recorded jump is removed by `h/32` |
| Electrons, `γ=1` | `1, 16, 256, 1024, 4096` | At 80 K the recorded shift is `0` at `h/16`, `7.0e-08` at `h/256`, and `2.20e-07` at `h/4096`, against a reference of `2.16e-07` |

The finest electron factors may be impractical on Fp128 / Fp256. If so, those rows are `not_run`, and the affected temperature cannot pass Stage 5.

### 4.2 Truncation (extent only)

Run `L/2`, `L`, `2L` at every temperature, not only at 1 K. The neglected tail is largest for hot ions: at 80 K the factor `exp(−(L²−γ)/τ)` is about `2e-31` at `L` and about `2e-8` at `L/2`.

### 4.3 Cut

Vary the cut on the excised `Re` path at fixed grid. The `fd_only` `Re` path has no cut, so its rows record the cut sweep as `"n/a"`.

### 4.4 Grid shift

Run every shift at the coarsest and finest steps. If the spread in `ΔRe χ` across shifts exceeds `tol_th` relative to the reference shift, the grid does not resolve the thermal layer, even if one shift happens to agree.

### 4.5 FP rungs

Run Fp64, Fp128, and Fp256 at identical grids. Report rung differences and grid differences in separate columns. Do not combine them into one error number.

---

## 5. Stop / abort table

| Condition | Action |
|-----------|--------|
| `allow_promote != 0`, `physics_sc_claimed != false`, `dualres_reads != 0`, or `lindhard_jellium_dual_used != 0` | Abort the run |
| Input order broken, or a kernel call on a rejected or blocked sample | Abort the run |
| Production kernel, public bridge, or `BUILD_PHASE1` default changed | Abort the run |
| Keldysh written, reverted, or cleaned, or the Dual-Res seal changed | Abort the run |
| Production and Fe masses mixed, or one species' floor applied to another | Abort the run |
| Fp64 failure replaced by a higher rung | Abort the run |
| Required tolerance unset, or changed after output is seen | Abort the run |
| Residuals merged, or `"n/a"` / `"not_established"` turned into `0` | Abort the run |
| Reference not converged to `tol_ref` | Stop the stage. Mark `unresolved` |
| `fallback_flag=1` or `PRECISION_HOLD=1` | Keep the row, exclude it, and fail that temperature |
| Density residual above `tol_n` | Exclude the row. Stage 3 cannot conclude from it |
| Sample blocked by the `ω≈μ` window | Keep the row with `"n/a"`. Do not move the sample to avoid the block |
| Unexpected `mono_hold=0` | Record as `mono_exception_open`. Do not mask |

A stop is not a pass. Rows produced after an abort condition are not audit evidence.

---

## 6. Required report fields

| Group | Fields |
|-------|--------|
| Provenance | Branch, run HEAD, parent, base anchor, commands, exit codes, toolchain, log sha256 |
| Execution | `executed`, `not_run`, `unresolved`, or `aborted` for each stage, with the reason |
| Tolerances | Every value in §3 and the commit that fixed it |
| Sample | `species`, `T_kelvin`, `tau`, `q_bar`, `omega_bar`, `gamma`, `gamma_rule` (`fixed_unity` or `fixed_density`), density residual |
| Grid | Step, half-nodes, extent, cut, shift, kept and cut residual nodes |
| Precision | `rung_request`, `rung`, `path_tag`, `fallback_flag`, `PRECISION_HOLD`, `precision_hold_reason`, `ulp_downcast` |
| Result | Production, reference, reference error, `E_abs`, `E_th`, rung differences, grid differences |
| Floors | `T_min` for each species, or `"not_established"` |
| Policy | `mono_hold`, `row_disposition`, excluded-row count and list |
| Locks | Keldysh HEAD and dirty count against prior lock **49**, Dual-Res sha256 / mode / mtime, `dualres_reads`, `allow_promote`, `physics_sc_claimed` |
| Residuals | Hedin and Parquet residuals carried separately and unmerged, with `"n/a"` kept as a string |
| Text | Fact / Inference / Proposal, non-equivalence statements, Non-claims, and the scope of the unpublished-material check |

---

## 7. Fact / Inference / Proposal

**Fact.** No sweep in this plan was run for this commit. Recorded values are from the [follow-up note](../q_mu_80_to_0k_audit_followup_note.md). The tail factors in §4.2 are arithmetic. All five tolerances are set by v3.

**Inference.** Stage 3 and most of Stages 4 and 5 cannot run until the §2 prerequisites exist.

**Proposal.** Add an edge-aligned shift to §4.4 and the fixed-density solver as audit-only work. Run Stage 1 before the costlier high-rung sweeps.

---

## 8. Non-claims

- This plan is not a run and contains no audit result.
- Does not change production quadrature or select a replacement for it.
- Does not promote binary128 / binary256.
- Does not lift Q-μ HOLD, close neighboring gates, or raise `physics_sc_claimed`.
