# Q-μ sinc / FP audit — tolerance draft v6

**Status:** `Q_MU_SINC_FP_TOLERANCE_DRAFT_V6`. Current pre-run gating values, **for future runs only**. **No sweep was executed for this draft.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Supersedes:** [`tolerance_draft_v5.md`](tolerance_draft_v5.md), for future runs. v1–v5 are kept unedited as historical records.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`v5_trend_gate_run_note.md`](v5_trend_gate_run_note.md) · [`stage2_run_note.md`](stage2_run_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `b61d982f5b2bd8bc4a3c74d8cc8fcc00911096ed`

---

## 1. What v6 changes

| Item | v5 | v6 |
|------|----|----|
| Ion `fd_only` trend changes at or below a measured rounding or truncation level | No label | Diagnostic label (§3). **The trend gate result does not change** |
| Every numerical limit, including the v3 §3.1 floor constant | | Unchanged |

**Prospective only.** v6 applies to runs started after it is committed. [`stage1_run_note.md`](stage1_run_note.md), [`v5_trend_gate_run_note.md`](v5_trend_gate_run_note.md), [`high_t_electron_probe_note.md`](high_t_electron_probe_note.md), and [`stage2_run_note.md`](stage2_run_note.md) keep their recorded outcomes. Their logs must not be re-scored or labeled under v6.

**Written after ion output was seen.** The question came from the v5 trend-gate run and Stage 2. A new run on the same samples and steps would therefore not be an independent test of §3.

---

## 2. Limits in force

| Name | Quantity | Limit |
|------|----------|-------|
| `tol_rung` | `\|Fp128 − Fp64\|` on one grid | `<= 1e-12` |
| `tol_rung` | `\|Fp256 − Fp128\|` on one grid | `<= 1e-30` |
| `tol_rung` trend | Change between successive grids, on each rung | Must decrease, subject to v3 §3 and v5 §3–§4 |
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
- v3 §3, the rounding-floor rule, with its floor `64·ε_rung·max(1, |Re χ|)`. **The floor is not raised.**
- v3 §4, the floor rules for `T_min`. A species without a qualifying temperature is `"not_established"`, never `0`.
- v4 §3, the `γ=1` baseline comparison.
- v5 §3, the electron trend origin, and v5 §4, `unresolved_at_floor`.
- v5 §5, under which the ion `fd_only` secondary check is diagnostic only.

The `τ=0.02` jump stays on `HOLD` until a separate directive.

---

## 3. Ion floor diagnostics

### 3.1 Scope

Applies to `fd_only` trend sequences of `ion_fe`, at one temperature, `γ` rule, rung, and fixed shift. On every other sequence the label is `"n/a"`.

### 3.2 Measured levels

Neither level is taken from the step changes being judged. Both are measured on each grid of the sequence, at the same shift:

| Level on grid `N` | Definition | Not available when |
|-------------------|------------|--------------------|
| Rounding, `r(N)` | Difference between this rung and the next higher one on the same grid: `\|Fp128 − Fp64\|` or `\|Fp256 − Fp128\|` | The rung is Fp256, which has no higher rung to compare with |
| Truncation, `t(N)` | Largest change on this rung from relaxing the truncation at the same step: `2L`, `80τ`, or no cut | Any of the three controls is missing on that grid |

`L/2` and `20τ` are left out of `t(N)`. They tighten the truncation, so they would overstate the level of the setting in use. They still count toward `ε_trunc` as before.

For a change between two neighboring grids, the level is the sum over both grids:

\[
R = r(N_{prev}) + r(N_{next}), \qquad T_{tr} = t(N_{prev}) + t(N_{next}).
\]

No margin factor is applied. A measured level never replaces the v3 §3.1 floor.

### 3.3 Labels

The candidate changes are the longest run of consecutive changes, ending at the finest grid, that are all at or below the level in question.

| `floor_diagnostic` | Condition |
|--------------------|-----------|
| `rounding_floor_limited` | At least two candidate changes at or below `R` |
| `truncation_floor_limited` | The rounding label does not apply, and at least two candidate changes are at or below `T_tr` |
| `not_measured` | Neither label applies, and a level needed to decide is missing |
| `none` | Both levels were measured and neither label applies |

Each label also needs all of these:

1. The sequence has at least three grids.
2. No change before the candidate changes is `failed` under v3 §3.
3. `fallback_flag=0` and no `PRECISION_HOLD` on every grid, including the higher rung and the truncation controls.
4. Every level used is at or below `tol_abs` and below `0.1` times the reference thermal shift in magnitude.
5. For the rounding label, `tol_rung` holds on every grid used. For the truncation label, `ε_trunc` holds on every grid used.
6. For the truncation label, each `t(N)` is above the v3 §3.1 floor and above `r(N)` where that is available. Otherwise the control measures rounding, not truncation.

If a condition fails, the label is withheld and the failed condition is logged. `R`, `T_tr`, and every change are logged whether or not a label applies.

### 3.4 What a label does not do

Both labels are **diagnostic only and non-promoting**:

- `trend_gate` keeps its v5 result. `trend_not_passed` stays `trend_not_passed`, and `failed` stays permanent.
- `shift_status` stays `"n/a"`. A label is never read as `shift_stable`.
- `mono_hold=0` is not lifted and `mono_exception_open` is not closed.
- No label establishes `T_min` or counts as evidence toward it, alone or together with `fd_only_shift_stable`.
- A label does not replace `tol_abs`, `tol_th`, or any other §2 limit, or excuse a failed one.
- Rows with `γ ≤ 0` stay `gamma_nonpositive_audit=1` and never feed production `G`.

**Consequence.** `ion_fe` stays `"not_established"` on `fd_only` rows, as under v5. v6 records a likely reason for a trend failure. It does not turn that failure into a pass.

---

## 4. Implementation and stage state

**The labels are not coded.** The audit code has no field for `floor_diagnostic`, `r(N)`, `t(N)`, `R`, or `T_tr`. Until a separate directive adds them with tests, no run may report a v6 label.

A run that uses the labels also needs `2L`, `80τ`, and no-cut controls at **every** ion step. Runs so far measured them at the production step only.

**Stage 3 remains `not_run` as a closed protocol stage.** The fixed-density comparison in [`stage2_run_note.md`](stage2_run_note.md) §5 does not close it, and neither does this draft. Stages 4 and 5 are also `not_run`.

---

## 5. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain, re-observed | `64e6aedae2cb710d14fc24911a86193d3ffbc4c3` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 6. Fact / Inference / Proposal

**Fact.** v6 keeps every v5 limit and rule, and adds two diagnostic labels by directive. The directive did not settle how to measure the levels. These are the choices made here:

- Rounding is measured against the next higher rung on the same grid. Fp256 therefore has no measured rounding level.
- Truncation is measured only with controls that relax it.
- The two grid levels are added, with no margin factor.
- At least two changes, ending at the finest grid, must be at or below the level.
- A label is withheld when `tol_rung` or `ε_trunc` fails.

No sweep was run and no earlier result was changed.

**Inference.** If a sequence on one rung changes by no more than `R`, the change is no larger than the measured rounding on its two grids can account for. That fits rounding as the cause but does not prove it. The same holds for truncation. The labels can separate these cases from a real failure to converge, but they say nothing about accuracy against the reference.

**Proposal.** Add the label fields and per-step truncation controls as audit-only code with tests, under a separate directive. Use a new sample for the first run under v6. Whether an ion `fd_only` accuracy criterion is wanted, and what closes Stage 3, are still separate decisions.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not execute a sweep or establish any `T_min`.
- Does not re-score or label any earlier run.
- `rounding_floor_limited` and `truncation_floor_limited` are audit labels, not accuracy or convergence results.
- Does not raise a rounding floor or widen any limit.
- Does not close Stage 3, lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change the production kernel or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
