# Sinc-quadrature and FP-rung verification plan

**Status:** Part of `Q_MU_SINC_FP_AUDIT_AUX`. **Stage 1 executed** ([run note](stage1_run_note.md)); **Stage 2 executed** ([run note](stage2_run_note.md)); **other stages unexecuted.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`../kk_precision_ladder.md`](../kk_precision_ladder.md)

---

## 1. Parameters

| Parameter | Production value | Audit values |
|-----------|------------------|--------------|
| Half-node count `N` | `128` | Set by step and extent |
| Step `h` | `√(7π/128) ≈ 0.4145` | `h/f` at fixed extent |
| Extent `L = N·h` | `≈ 53.06` | `L/2`, `L`, `2L` at fixed step |
| Residual cut | `40τ` | `20τ`, `40τ`, `80τ`, none. Excised path only for `Re` |
| Grid shift | `0` | `0`, `1/8`, `1/4`, `3/8`, `1/2` of a step, plus the two edge-aligned shifts in §4.4. `audit_only` |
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
| Fixed-density `γ(T)` solver, residual within `tol_n` | **Available**, audit only. See [`fixed_density_gamma_note.md`](fixed_density_gamma_note.md) | Stage 3 |
| `species`, `density_residual_unity`, and `gamma_unity_status` fields | **Available**, audit only. See [`row_gate_fields_note.md`](row_gate_fields_note.md) | Stage 3 |
| Grid shift | **Available**, audit only, Fp64. Edge-aligned values fit the existing `±0.5` range | Stage 1 |
| `residual_nodes_near_edge` and `shift_status` fields | **Available**, audit only. See [`row_gate_fields_note.md`](row_gate_fields_note.md) | Stage 1 |
| Variable grid on Fp128 / Fp256 | **Available**, audit only. See [`variable_grid_rung_note.md`](variable_grid_rung_note.md) | Stages 4, 5 |
| Temperatures outside the ladder on all rungs | **Available** through the audit diagnostic path. The ladder runner keeps its seven fixed temperatures | Stages 2, 4 |
| Trend origin, `pre_resolution`, and `unresolved_at_floor` fields | **Available**, audit only. See [`trend_gate_fields_note.md`](trend_gate_fields_note.md) | Any run under v5 or later |
| Ion `floor_diagnostic` label, its measured levels, and truncation controls at every ion step (v6 §3) | **Available**, audit only. See [`v6_floor_labels_note.md`](v6_floor_labels_note.md) | Any run that reports a v6 label |
| Reference error below the electron thermal shift | At 1 K the shift is about `1e-11` to `1e-10`, near the binary64 rounding floor | Stages 1, 2 |
| Run HEAD in the log | `git_lindhard` is a fixed default SHA | All |

The two items that blocked every `T_min` sweep, the fixed-density solver and the variable Fp128 / Fp256 grids, are now available. The other missing items still block the stages that use them. Any sweep needs its own directive.

A stage whose prerequisite is missing is recorded as `not_run`. It is not approximated with a different sample.

---

## 3. Tolerances

[`tolerance_draft_v6.md`](tolerance_draft_v6.md) (`Q_MU_SINC_FP_TOLERANCE_DRAFT_V6`) is the source, for future runs, for these values and for the gates on truncation, thermal survival, monotonicity, and fallback. It supersedes [`tolerance_draft_v5.md`](tolerance_draft_v5.md), [`tolerance_draft_v4.md`](tolerance_draft_v4.md), [`tolerance_draft_v3.md`](tolerance_draft_v3.md), [`tolerance_draft_v2.md`](tolerance_draft_v2.md), and [`tolerance_draft_v1.md`](tolerance_draft_v1.md).

| Tolerance | Applies to | Value |
|-----------|------------|-------|
| `tol_abs` | `E_abs` | `<= 1e-6` |
| `tol_th` | Thermal-shift error | `<= 0.1` relative (`E_th`) and `<= 1e-5` absolute |
| `tol_rung` | Rung-to-rung difference on one grid | Fp128 against Fp64 `<= 1e-12`, Fp256 against Fp128 `<= 1e-30`. Changes between successive grids must also decrease on each rung, subject to the v3 §3 rounding-floor rule and v5 §3–§4, both kept by v6. The v6 §3 ion labels do not change this gate |
| `tol_ref` | Reference self-convergence | `<= 1e-6`. For thermal shifts, the measured error must also be small enough to decide `tol_th` |
| `tol_n` | Density residual of `γ(τ)` | `<= 1e-6`. Electron rows must also be `distinct` from the `γ=1` baseline (v4 §3) |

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

### 4.4 Grid shift and near-edge node count

Every shifted row is `audit_only` with `allow_promote=0`. No shifted value feeds production, `G`, or a `T_min` entry directly.

#### 4.4.1 Shifts

Run all seven shifts at the coarsest and finest steps. For electrons on the excised path, future runs need them at every step, because the v5 §3 trend origin depends on `shift_status`. `Δ` is the step of the grid under test.

| Shift | Value, as a fraction of `Δ` | Purpose |
|-------|------------------------------|---------|
| Fixed | `0`, `1/8`, `1/4`, `3/8`, `1/2` | Sensitivity to node position |
| Edge-aligned, `+√γ` | `a₊ = √γ/Δ − round(√γ/Δ)` | Puts a node on the upper edge |
| Edge-aligned, `−√γ` | `a₋ = −a₊` | Puts a node on the lower edge |

- `a₊` depends on both `Δ` and `γ`. Recompute it for each grid and each `γ`, and log the value used.
- One shift generally aligns one edge only, so both probes are needed.
- For `γ ≤ 0` there is no edge. The aligned probes are recorded as `"n/a"` and do not count as missing in §4.4.3.
- An aligned probe is a stress test, not a better grid. At 80 K and `γ=1` the aligned majority-electron shift at the production step was about 1,570 times too large ([`grid_shift_gamma_audit_note.md`](grid_shift_gamma_audit_note.md) §3.2).

#### 4.4.2 Node counts

`s` is the position of a shifted node, `(k+a)Δ`.

| Field | Definition |
|-------|------------|
| `surviving_nodes` | Existing field. Nodes with `\|γ−s²\|` inside the cut, both edges added together |
| `residual_nodes_near_edge` | Kept nodes with `\|γ−s²\| ≤ 4τ`, counted separately at `−√γ` and `+√γ`. The smaller count is used for decisions |

The narrower window is needed because a node near `40τ` survives the cut but has a weight of about `e⁻⁴⁰`. At `4τ` the residual is about 2.6% of its edge value. The factor 4 is chosen here, before any sweep. It is a plan criterion, not a v4 tolerance.

Both counts apply to the excised path at `τ>0` and `γ>0`. On `fd_only` rows the near-edge count and `shift_status` are `"n/a"`. The spread and deviations are still logged, and Stage 1 judged them with an audit-only secondary check ([`stage1_run_note.md`](stage1_run_note.md) §3.1). That check does not replace `shift_status` or support `T_min` (v5 §5, kept by v6).

Smallest counts per edge over all seven shifts, at 80 K and `γ=1` (majority / minority). These are arithmetic on node positions, not sweep output:

| Step | Aligned shifts | Inside `40τ` | `residual_nodes_near_edge` |
|------|----------------|--------------|----------------------------|
| `h` | `±0.412576` | 0 / 0 | 0 / 0 |
| `h/16` | `±0.398782` | 0 / 1 | 0 / 0 |
| `h/256` | `±0.380508` | 14 / 15 | 1 / 1 |
| `h/1024` | `±0.477968` | 59 / 63 | 5 / 6 |
| `h/4096` | `±0.088129` | 235 / 252 | 23 / 25 |

#### 4.4.3 Joint decision

For each shift `a`, compute the deviation `δ(a) = |ΔRe χ(a) − ΔRe χ_ref|`. Across shifts, compute the spread, the largest `ΔRe χ(a)` minus the smallest. Apply the first matching row:

| Order | Condition | `shift_status` |
|-------|-----------|----------------|
| 1 | Any shift is missing, held, or a fallback, or the reference cannot decide `tol_th` | `unresolved` |
| 2 | `residual_nodes_near_edge = 0` at either edge for any shift | `layer_missed` |
| 3 | Spread above `0.1·\|ΔRe χ_ref\|` or above `1e-5` | `alignment_sensitive` |
| 4 | Any `δ(a)` fails either part of `tol_th` | `stable_but_wrong` |
| 5 | None of the above | `shift_stable` |

- Only `shift_stable` supports a convergence reading. Under `layer_missed`, a small or zero spread is **not** evidence of convergence.
- A nonzero count is necessary, not sufficient. No count replaces the deviation test.
- The status applies only to the step tested. `shift_stable` at the finest step does not carry over to the production step.
- `shift_stable` does not replace the trend gate in v3 §3 and v5 §3–§4, which is judged along step refinement at one fixed shift, never across shifts. `trend_floor_reached=1` alone is still not a pass.
- `E_abs` and every other v6 limit still apply. `shift_stable` alone never sets `T_min`.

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
| `shift_status` is anything other than `shift_stable` at the finest step | No convergence reading. That temperature cannot support `T_min` |
| Density residual above `tol_n`, or an electron `gamma_unity_status` that does not pass v4 §3 | Exclude the row. Stage 3 cannot conclude from it |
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
| Sample | `species`, `T_kelvin`, `tau`, `q_bar`, `omega_bar`, `gamma`, `gamma_rule` (`fixed_unity`, `fixed_probe`, or `fixed_density`), density residual, `density_residual_unity`, `gamma_unity_status` |
| Grid | Step, half-nodes, extent, cut, shift and its kind (`fixed`, `edge_plus`, `edge_minus`), kept and cut residual nodes, `residual_nodes_near_edge` at each edge, shift spread, `shift_status` |
| Precision | `rung_request`, `rung`, `path_tag`, `fallback_flag`, `PRECISION_HOLD`, `precision_hold_reason`, `ulp_downcast` |
| Result | Production, reference, reference error, `E_abs`, `E_th`, rung differences, grid differences |
| Floors | `T_min` for each species, or `"not_established"` |
| Policy | `mono_hold`, `row_disposition`, excluded-row count and list |
| Locks | Keldysh HEAD and dirty count against prior lock **49**, Dual-Res sha256 / mode / mtime, `dualres_reads`, `allow_promote`, `physics_sc_claimed` |
| Residuals | Hedin and Parquet residuals carried separately and unmerged, with `"n/a"` kept as a string |
| Text | Fact / Inference / Proposal, non-equivalence statements, Non-claims, and the scope of the unpublished-material check |

---

## 7. Fact / Inference / Proposal

**Fact.** The Stage 1 part of this plan was run once, with electrons limited to 80 K. Results are in [`stage1_run_note.md`](stage1_run_note.md), not here. Recorded values quoted here are from the [follow-up note](../q_mu_80_to_0k_audit_followup_note.md). The aligned-probe result in §4.4 is from the [controls note](grid_shift_gamma_audit_note.md). The tail factors in §4.2 and the node counts in §4.4 are arithmetic. The `4τ` window and the `shift_status` names are choices made in this plan. All five tolerances are set by v6 with the same values as v4 and v5. Stage 2 was also run once and is recorded in [`stage2_run_note.md`](stage2_run_note.md).

**Inference.** Agreement across shifts at a coarse step can mean that every grid missed the thermal layer. Reading the spread together with the near-edge count separates that case from convergence.

**Proposal.** The v5 trend fields and v6 ion labels in §2 are available. Fix the step list before running the remaining stages.

---

## 8. Non-claims

- This plan is not a run and contains no audit result.
- No `T_min` is established. All three species stay `"not_established"`.
- Does not change any `tolerance_draft_v6.md` value or status rule.
- `shift_stable` is not a physics result and does not promote a row.
- Does not change production quadrature or select a replacement for it.
- Does not promote binary128 / binary256.
- Does not lift Q-μ HOLD, close neighboring gates, or raise `physics_sc_claimed`.
