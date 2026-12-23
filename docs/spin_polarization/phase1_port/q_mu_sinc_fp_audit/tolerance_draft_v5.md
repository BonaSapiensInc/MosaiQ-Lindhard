# Q-μ sinc / FP audit — tolerance draft v5

**Status:** `Q_MU_SINC_FP_TOLERANCE_DRAFT_V5`. Current pre-run gating values, **for future runs only**. **No sweep was executed for this draft.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Supersedes:** [`tolerance_draft_v4.md`](tolerance_draft_v4.md), for future runs. v1–v4 are kept unedited as historical records.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`stage1_run_note.md`](stage1_run_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `72d43ab4671f1a593e16bceac6a5e35c304cf9e0`

---

## 1. What v5 changes

| Item | v4 | v5 |
|------|----|----|
| Start of the electron trend sequence | Coarsest step run | First step that resolves the thermal layer (§3) |
| Sequence that never rises above the rounding floor | `unresolved`, does not pass | `unresolved_at_floor`, never a pass by itself (§4) |
| Ion `fd_only` secondary check | Not covered | Diagnostic only, never a basis for `T_min` (§5) |
| Every numerical limit | | Unchanged |

**Prospective only.** v5 applies to runs started after it is committed. The Stage 1 run in [`stage1_run_note.md`](stage1_run_note.md) and all earlier runs keep their recorded outcomes. Their logs must not be re-scored under v5.

**Written after Stage 1 output was seen.** The trend questions came from that run. A new run on the same sample and steps would therefore not be an independent test of the §3 and §4 rules.

---

## 2. Limits in force

| Name | Quantity | Limit |
|------|----------|-------|
| `tol_rung` | `\|Fp128 − Fp64\|` on one grid | `<= 1e-12` |
| `tol_rung` | `\|Fp256 − Fp128\|` on one grid | `<= 1e-30` |
| `tol_rung` trend | Change between successive grids, on each rung | Must decrease, subject to v3 §3 and to §3 and §4 below |
| `tol_abs` | `E_abs`, production against reference | `<= 1e-6` |
| `tol_th` | Thermal-shift error against the reference shift | `<= 0.1` relative **and** `<= 1e-5` absolute |
| `tol_ref` | Self-convergence of the independent reference | `<= 1e-6` |
| `tol_n` | Absolute residual of the fixed-density equation for `γ(T)` | `<= 1e-6`. Electron `fixed_density` rows must also pass `gamma_unity_status` in v4 §3 |
| `ε_trunc` | Finite extent and cut only | Fp64 `<= 1e-4` (diagnostic ceiling), Fp128 `<= 1e-6`, Fp256 `<= 1e-8`. Hold if it exceeds the reference `T=0` shift |
| `ε_thermal` | Thermal survival | `t0_delta > 0` and the cutoff has not removed every node. Node survival is `"n/a"` on `fd_only` rows |
| `ε_mono` | Monotonicity | `mono_hold=1`. `mono_hold=0` blocks floor promotion |
| Fallback | Every rung | `fallback_flag=0` and no `PRECISION_HOLD`. `ulp_downcast` is recorded only |

Every row must hold. These parts of earlier drafts stay in force without change:

- v2 §2 explanations and v2 §3 definitions.
- v3 §3, the rounding-floor rule, except where §3 and §4 below add to it. `trend_floor_reached=1` alone is still not a pass.
- v3 §4, the floor rules for `T_min`. A species without a qualifying temperature is `"not_established"`, never `0`.
- v4 §3, the `γ=1` baseline comparison.

The `τ=0.02` jump stays on `HOLD` until a separate directive.

---

## 3. Electron trend origin

### 3.1 Scope

Applies to excised-path rows of `electron_majority` and `electron_minority`. The origin is found separately for each species, temperature, and rung. Other rows keep the v3 §3 starting point.

### 3.2 Origin

The origin is the coarsest step in the planned list that meets both conditions:

1. `residual_nodes_near_edge > 0`, using the smaller edge count over all seven shifts.
2. `shift_status` is `alignment_sensitive`, `stable_but_wrong`, or `shift_stable`.

`layer_missed` never qualifies. `unresolved` does not qualify either, because a set with a missing or held row cannot show that the layer was resolved.

`shift_status` needs a full shift set. Electron runs under v5 must therefore evaluate all seven shifts at **every** step, not only the coarsest and finest.

### 3.3 Judging the sequence

- Changes up to and including the one that arrives at the origin are logged as `pre_resolution`. They never count toward a pass or a failure of the trend gate.
- The first change after the origin takes its v3 §3 status as if it were the first in the sequence. From there v3 §3 applies in full, and `failed` stays permanent.
- The sequence is taken at one fixed shift, as before.
- At least three grids are required from the origin onward. With fewer, the trend gate does not pass.
- If no step qualifies, or a step finer than the origin is `layer_missed` or `unresolved`, the trend gate does not pass.
- The step list is fixed before the run. Steps are not added or removed to move the origin.

**A rise before resolution is not evidence of accuracy.** Leaving it out settles only where the trend starts. The production row must still meet `tol_abs` and both parts of `tol_th`, even when the production step is coarser than the origin.

---

## 4. Sequences that start at the rounding floor

### 4.1 Tag

A sequence whose first judged change is at or below the rung floor of v3 §3.1 is tagged `unresolved_at_floor`. For excised electron rows, the first judged change is the first one after the §3 origin. The status of each change is still logged as in v3 §3.2.

| Rest of the sequence | Trend gate |
|----------------------|------------|
| A later change is above the floor | The tag stays in the log. v3 §3 judges the sequence from that change. §4.2 cannot be used |
| Every change is at or below the floor | Not passed, unless every condition in §4.2 holds |

### 4.2 Conditions

The tag is **never a `T_min` pass by itself**. It stops blocking the trend gate only if all of these hold:

1. The sequence has at least three grids.
2. Every grid in it meets `tol_abs` and both parts of `tol_th`, each measured against the independent reference.
3. The reference meets `tol_ref`, and its error is small enough to decide `tol_th`.
4. The floor is below `0.1` times the reference thermal shift.
5. The floor constant is recorded, with `fallback_flag=0` and no `PRECISION_HOLD` on every grid.

Agreement between grids or between rungs does not replace condition 2. Meeting §4.2 settles the trend gate only. Every other §2 limit still applies, and the tag remains `unresolved_at_floor` in the log.

---

## 5. Ion `fd_only` secondary check

`fd_only_shift_stable` and `fd_only_unresolved` are the labels defined in [`stage1_run_note.md`](stage1_run_note.md) §3.1.

- Both labels are **diagnostic only**. `fd_only_shift_stable` is never an independent basis for `T_min`.
- It does not turn `shift_status="n/a"` into `shift_stable` and does not meet the Stage 1 exit condition.
- It does not lift `mono_hold=0` or close `mono_exception_open`.
- It does not bypass the `τ=0.02` jump `HOLD`.
- `fd_only_unresolved` is reported and never masked.

**Consequence.** Plan §5 requires `shift_stable` at the finest step, and every nonzero ion ladder row is `fd_only`. Under v5 no such row can support an ion `T_min`, even if every other gate passes. `ion_fe` stays `"not_established"` on the ladder until a separate directive sets another criterion.

---

## 6. Implementation state

The new rules are **not coded yet**. The audit rows have no field for the trend origin, `pre_resolution`, or `unresolved_at_floor`. `kk_trend_passes` implements v3 §3 only. The secondary ion check exists only in the Stage 1 driver, outside the repository.

Until the fields exist, no row may be reported as passing the v5 trend gate through §3 or §4.

---

## 7. Guards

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

## 8. Fact / Inference / Proposal

**Fact.** v5 keeps every v4 limit and adds three rules by directive. The directive did not settle some details. These are the choices made here:

- `unresolved` shift sets cannot be the origin.
- At least three grids are needed from the origin onward.
- A later `layer_missed` or `unresolved` step blocks the gate.
- `unresolved_at_floor` stops blocking the trend gate only under §4.2, which requires `tol_abs` and `tol_th` on every grid.

No sweep was run and no earlier result was changed.

**Inference.** The electron rule removes a failure caused by grids too coarse to see the thermal layer. It cannot by itself give an electron floor. The production-step failures of `tol_th` and `t0_delta > 0` recorded in Stage 1 do not depend on the trend rule.

**Proposal.** Add the origin, `pre_resolution`, and `unresolved_at_floor` fields as audit-only code with tests before any run under v5. Decide by separate directive whether an ion criterion for `fd_only` rows is wanted.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not execute a sweep or establish any `T_min`.
- Does not re-score Stage 1 or any earlier run.
- `unresolved_at_floor` and `fd_only_shift_stable` are audit labels, not accuracy results.
- Does not lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change the production kernel or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
