# Five-stage `T_min` audit protocol

**Status:** Part of `Q_MU_SINC_FP_AUDIT_AUX`. **Stage 1 executed** ([run note](stage1_run_note.md)); **Stage 2 executed** ([run note](stage2_run_note.md)); **Stage 3 closed as an audit deliverable from existing logs** ([closure note](stage3_closure_note.md)); **Stage 4 executed twice, first `unresolved`** ([run note](stage4_run_note.md)), **then `discretization`** ([re-check](stage4_recheck_note.md)); **Stage 5 executed, rungs `consistent`, no floor** ([run note](stage5_run_note.md)). `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD.<br>
**Parents:** [`README.md`](README.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`../q_mu_80_to_0k_audit_followup_note.md`](../q_mu_80_to_0k_audit_followup_note.md)

---

## 0. Definition of `T_min`

For one species and one sample `(q̄, ω̄, γ rule)`, compare production with the grid-independent reference using two metrics:

| Metric | Definition | What it detects |
|--------|------------|-----------------|
| `E_abs` | `\|Re χ_prod(T) − Re χ_ref(T)\|` | Error in the value itself |
| `E_th` | `\|ΔRe χ_prod(T) − ΔRe χ_ref(T)\| / \|ΔRe χ_ref(T)\|`, with `ΔRe χ(T) = Re χ(T) − Re χ(0)` | Error in the thermal response |

`T_min` is the lowest tested temperature for which **that temperature and every tested temperature above it** meet both tolerances.

- **Contiguity is required.** The ion error is not monotone in `T`: it is about `6e-5` at 1 K, peaks near `1.1e-2` around 0.2 K, and is about `6e-5` again at 0.02 K. A single passing point below the peak is not a floor.
- **Both metrics are required.** At 80 K and `γ=1` the majority electron `E_abs` is only about `2e-7`, yet production returns none of the thermal shift, so `E_th=1`.
- `E_th` is undefined where `ΔRe χ_ref` is zero or below the reference's own error. It is then recorded as `"n/a"`, and that temperature does not pass.
- `T_min` may be bounded only by the tested grid of temperatures. Report it as "at or below" the lowest passing temperature if nothing below it was tested.
- If no temperature passes, record `T_min="not_established"`. Never record `0`.

Tolerances must be fixed before a run, not chosen from its output. [`tolerance_draft_v6.md`](tolerance_draft_v6.md) locks all of them for future runs and adds gates that also apply to `T_min`. Stage 1 was judged under v4 and Stage 2 under v5. Neither is re-scored. For the thermal shift it limits both the relative error `E_th` and the absolute error.

---

## 1. Stage 1 — Cutoff / grid decoupling baseline

**Question.** Which control limits the electron thermal term: the cut, the grid step, the grid extent, or the node position relative to the Fermi edge?

Recorded starting point: the step is `h = √(7π/128) ≈ 0.4145`. At `γ=1` the nearest node is `0.313` from the edge in `|γ−(kh)²|`, while the largest electron `40τ` on the ladder is `0.0255`.

1. Vary one control at a time: cut, step at fixed extent, extent at fixed step. The rule `h = √(7π/N)` changes step and extent together, so an `N` sweep alone does not decouple them.
2. Keep `γ=1` and shift the whole grid by a fraction of a step. This tests Fermi-edge alignment without changing the electron state, unlike the earlier `γ=(2h)²` samples. Include the two edge-aligned shifts in plan §4.4. All shifted rows are `audit_only` and non-promoting.
3. Record kept nodes, `residual_nodes_near_edge`, and `E_th` together at every point. Judge the spread across shifts jointly with the near-edge count (plan §4.4.3).

**Exit condition.** Each control has a measured effect on `E_th`, and `shift_status` is `shift_stable` at the finest step. Neither node survival nor agreement across shifts is an exit condition by itself. The ion `fd_only` secondary check is diagnostic only and does not meet this condition (v5 §5, kept by v6). Neither do the v6 §3 ion floor labels.

---

## 2. Stage 2 — Species-independent lower bounds

**Question.** What is `T_min` for `electron_majority`, `electron_minority`, and `ion_fe`, each on its own?

Arithmetic from recorded constants, for `γ=1` on the production grid:

| Species | `τ` at 80 K | Lowest `T` with any kept residual node | `T` at the `τ=0.02` switch |
|---------|-------------|-----------------------------------------|------------------------------|
| `electron_majority` | `5.9675e-04` | about 1048 K | about 2681 K |
| `electron_minority` | `6.3793e-04` | about 981 K | about 2508 K |
| `ion_fe` | `3.9822e+01` | about 0.0157 K | about 0.0402 K |

The kept-node column is only a necessary condition for a thermal term on the excised path. It is not an accuracy floor and must not be reported as `T_min`.

1. Determine `T_min` for each species from its own `E_F`, `τ`, and temperature grid.
2. Extend the electron grid above 80 K. The ladder range alone is not expected to contain an electron floor. Rows above 80 K are audit rows, not ladder rows.
3. Do not copy a floor, tolerance result, or pass from one species to another.
4. Do not publish one combined floor. The electron and ion limits differ by orders of magnitude in kelvin.

**Exit condition.** Three separate entries, each a temperature or `"not_established"`.

---

## 3. Stage 3 — Fixed density against fixed `γ`

**Question.** Does the ion 1 K → 0 K reversal (`mono_hold=0`) survive when density, not `γ`, is held fixed?

At fixed density, in units of the species' own `E_F`, `γ(τ)` solves

\[
\int_0^\infty \frac{\sqrt{x}\,dx}{e^{(x-\gamma)/\tau}+1} = \frac{2}{3},
\qquad \gamma(0)=1 .
\]

1. Solve `γ(τ)` for every ladder temperature and record the density residual of each solution. Electron rows must also pass the `γ=1` baseline comparison in [`tolerance_draft_v4.md`](tolerance_draft_v4.md) §3, which v6 keeps.
2. Expect negative `γ` on the warmer ion rows, where `τ > 1`. The audit diagnostics accept `γ ≤ 0` only with `gamma_nonpositive_audit=1`. The ladder runner rejects it. The audit-only solver is described in [`fixed_density_gamma_note.md`](fixed_density_gamma_note.md).
3. Re-run the input gate for each `γ(τ)`. The `|ξ²−γ| ≤ 0.05` window moves with `γ`, so a sample allowed at `γ=1` may be blocked. A blocked row stays blocked.
4. Tabulate fixed-`γ` and fixed-density `Re χ` side by side, from both production and the reference.

| Outcome in the reference | Reading |
|--------------------------|---------|
| Reversal absent at fixed density | The recorded reversal comes from holding `γ=1` |
| Reversal present at fixed density | It is a feature of the ideal-gas response at this sample. Still not an interacting or SC result |
| Production and reference disagree in sign | Quadrature failure. No reading is allowed |

**Exit condition.** One of the three outcomes is recorded. The existing `mono_exception_open` rows stay open in every case unless a later directive changes the policy. Criteria for closing this stage as an audit deliverable are in [`stage3_closure_criteria_note.md`](stage3_closure_criteria_note.md). The recorded outcome is `reversal_from_gamma_unity_holding`, the first row of the table above. See [`stage3_closure_note.md`](stage3_closure_note.md).

---

## 4. Stage 4 — Bracketing the `τ=0.02` switch

**Question.** Is the `8.5e-3` jump fully explained by discretization, and over what range does it affect production?

1. Evaluate production at `τ=0.02` and at the next representable value below it, then at pairs widening on both sides.
2. At each `τ`, evaluate both formulas and the reference, so each formula's error is separate from the jump.
3. **Precision invariance:** repeat at Fp64, Fp128, and Fp256 on the same grid. A discretization jump should not change with precision.
4. **Grid invariance:** refine the step at fixed extent. A discretization jump should shrink toward zero. The recorded `h/32` check already points this way in Fp64.
5. Record the interval where either formula exceeds `E_abs` tolerance.

For `ion_fe` the switch is near 0.04 K, between ladder rows. For electrons it is above 2500 K, so all electron ladder rows are on the excised side.

**Exit condition.** The jump is classified as `discretization`, `precision`, or `unresolved`. The switch value is not moved by this stage.

---

## 5. Stage 5 — Cross-rung FP gate

**Question.** Are the Stage 1–4 results free of rounding effects?

| Rule | Requirement |
|------|-------------|
| Explicit request | Each rung is run because it was requested. `rung_request` must equal the executed `rung` |
| Same formula, same grid | Rungs are compared only at identical step, extent, cut, and shift |
| Exclusion | A row with `fallback_flag=1` or `PRECISION_HOLD=1` is kept in the log and excluded from every `T_min` decision |
| Propagation | If any rung at a temperature is excluded, that temperature does not pass |
| No substitution | A higher rung never replaces a failed Fp64 row |
| `ulp_downcast=1` | Expected on inexact downcasts. Not a hold by itself |

Close agreement between rungs shows arithmetic consistency only. All rungs share the same quadrature, so rung agreement cannot establish `T_min`; the reference comparison does that.

**Exit condition.** Every temperature used for a `T_min` entry has all three rungs present, unheld, and within the rung tolerance.

---

## 6. Order and carry-over

Stages run in order. A stage that ends `unresolved` or hits a stop blocks any later use of its result. Stage 5 applies to every row that supports a decision, including rows from earlier stages. Completing all five stages yields numerical floors only. It does not lift Q-μ HOLD.

---

## 7. Fact / Inference / Proposal

**Fact.** Stage 1 was run with electrons limited to 80 K ([`stage1_run_note.md`](stage1_run_note.md)), and Stage 2 with electrons up to 2450 K ([`stage2_run_note.md`](stage2_run_note.md)). Stage 3 was closed from the logs of Stage 2 and the v6 ion run, without a new run ([`stage3_closure_note.md`](stage3_closure_note.md)). Stage 4 was first run with result `unresolved` ([`stage4_run_note.md`](stage4_run_note.md)). A re-check at finer steps, with unchanged limits, gave `discretization` ([`stage4_recheck_note.md`](stage4_recheck_note.md)). Stage 5 was run once on a new sample ([`stage5_run_note.md`](stage5_run_note.md)). Its rungs agree within `tol_rung`, and no temperature passes the other gates. Recorded values quoted here come from the follow-up note. The temperatures in §2 are arithmetic on recorded `τ`, `h`, the `40τ` cut, and the `0.02` threshold.

**Inference.** The electron floor probably lies well above the 80 K ladder top on the production grid, because a kept node needs roughly 1000 K and is still not sufficient for accuracy.

**Proposal.** The v5 trend fields needed before Stage 2 are now coded ([`trend_gate_fields_note.md`](trend_gate_fields_note.md)). Stage 2 has since been run ([`stage2_run_note.md`](stage2_run_note.md)). That note also holds a fixed-density comparison. Stage 3 was later closed under its own directive ([`stage3_closure_note.md`](stage3_closure_note.md)). The v6 ion floor labels are coded for future runs only ([`v6_floor_labels_note.md`](v6_floor_labels_note.md)).

---

## 8. Non-claims

- No `T_min` is established, for any species.
- A numerical floor is not a physical transition or crossover temperature.
- Does not resolve `mono_hold=0`, move the `τ=0.02` switch, or lift Q-μ HOLD.
- Does not raise `physics_sc_claimed` or change `allow_promote=0`.
