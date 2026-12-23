# Q-μ sinc / FP audit — tolerance draft v2

**Status:** `Q_MU_SINC_FP_TOLERANCE_DRAFT_V2`. Locks all five named plan tolerances for pre-run gating. **No sweep was executed.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Supersedes:** [`tolerance_draft_v1.md`](tolerance_draft_v1.md) for pre-run gating. v1 is kept unedited as the historical record.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`../q_mu_80_to_0k_audit_followup_note.md`](../q_mu_80_to_0k_audit_followup_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `8037bbda97f6f753097789c933feed9e5256b9b9`

---

## 1. Locked named tolerances

| Name | Quantity | Limit |
|------|----------|-------|
| `tol_rung` | `\|Fp128 − Fp64\|` on one grid | `<= 1e-12` |
| `tol_rung` | `\|Fp256 − Fp128\|` on one grid | `<= 1e-30` |
| `tol_rung` trend | `\|Re χ(N_next) − Re χ(N_prev)\|` between successive grids, on each rung | Must decrease |
| `tol_abs` | `E_abs`, production against reference | `<= 1e-6` |
| `tol_th` | Thermal-shift error against the reference shift | `<= 0.1` relative **and** `<= 1e-5` absolute (§2.1) |
| `tol_ref` | Self-convergence of the independent reference | `<= 1e-6` |
| `tol_n` | Absolute residual of the fixed-density equation for `γ(T)` | `<= 1e-6` |

Absolute limits are in the reduced units of the logged `Re χ`, except `tol_n`, which is in the units of the density integral whose target is `2/3`. The same numbers apply to each species, judged separately. Fp64 is the comparison baseline and has no standalone pass.

### 1.1 Gates carried over from v1

| Gate | Rule |
|------|------|
| Truncation, `ε_trunc` | Fp64 `<= 1e-4` (diagnostic ceiling), Fp128 `<= 1e-6`, Fp256 `<= 1e-8`. Hold if it exceeds the reference `T=0` shift |
| Thermal survival, `ε_thermal` | `t0_delta > 0` and the cutoff has not removed every node. `t0_delta == 0` excludes the sample |
| Monotonicity, `ε_mono` | `mono_hold=1` required |
| Fallback | `fallback_flag=0` and no `PRECISION_HOLD`. `ulp_downcast` is recorded only |

Every limit and gate must hold. Passing one does not offset failing another.

---

## 2. Notes on the limits

### 2.1 `tol_th`: why both parts are required

The directive gave the ceiling as `0.1` relative **or** `1e-5` absolute, and required it to reject the 720 to 62,000 times Fermi-edge blowup. If meeting either part were enough, that requirement would fail on recorded rows:

| Recorded row, Fp64 | Absolute error | Relative error | Either part enough | Both required |
|--------------------|----------------|----------------|--------------------|---------------|
| Majority, `γ=(2h)²`, 80 K | `3.7e-04` | `7.7e+02` | Reject | Reject |
| Majority, `γ=(2h)²`, 1 K | `4.6e-06` | `6.2e+04` | **Accept** | Reject |
| Majority, `γ=0.69`, 40 K | `9.4e-08` | `0.80` | **Accept** | Reject |
| Majority, `γ=0.69`, 20 K | `3.0e-08` | `1.0` | **Accept** | Reject |

`tol_abs` would still catch the 1 K blowup row. It would not catch the two `γ=0.69` rows, which also have `t0_delta > 0`. v2 therefore requires **both** parts, the reading that meets the stated purpose. The numbers are as directed. Changing the combination rule needs a new version.

### 2.2 `tol_abs` and the electron shift

- The majority reference shift at 80 K is `2.16e-07`, below the `1e-6` limit. Production returns none of that shift at `γ=1` and still passes `tol_abs`. For ladder electrons `tol_abs` cannot show that thermal response is present; `tol_th` and the survival gate must do that.
- `1e-6` is far looser than the rung caps. It applies to every rung alike, and using a higher rung does not reduce a grid error.
- For `ion_fe` at `γ=1`, the recorded production error is `6.2e-07` at 4 K and `5.8e-05` at 1 K. The production grid therefore fails `tol_abs` at 1 K, separately from the `mono_hold` gate.

### 2.3 `tol_ref`

`1e-6` is a ceiling for the reference value. It is also larger than the 80 K electron shift, so meeting it does not make an electron shift usable. For `tol_th`, the reference's **measured** self-convergence error in the shift must be small enough to decide the `0.1` relative limit. If it is not, `E_th` is `"n/a"` and the temperature fails. Recorded ion values are converged below `1e-13`, well inside the ceiling.

### 2.4 Trend gate

- Successive grids refine the step at fixed extent. Same-grid rounding differences are not used.
- At least three grids are needed to show a decrease.
- Two zero differences are not a decrease. At 80 K and `γ=1` the recorded electron shift is `0` at both `h` and `h/16`, because neither grid sees the thermal layer.
- The recorded ion 1 K values satisfy the gate through `h/8`, with changes of about `5.9e-05`, `1.2e-06`, and `7.9e-11`.
- The recorded electron values do not: the change grows from `7.0e-08` (`h/16` to `h/256`) to `1.5e-07` (`h/256` to `h/4096`). A finer final grid is needed to show convergence.

---

## 3. The seven open v1 definitions

| v1 open point | v2 decision |
|---------------|-------------|
| Quantity for the decreasing trend | `\|Re χ(N_next) − Re χ(N_prev)\|` between successive grids on each rung |
| Rung pairs | `\|Fp128 − Fp64\|` and `\|Fp256 − Fp128\|` |
| Scope of `ε_trunc` | Finite extent and cut only. Grid-step error is separate and is judged by `tol_abs`, `tol_th`, and the trend gate |
| Source of the `T=0` shift | The independent reference shift, with its own error bounded and recorded (§2.3). Never the production shift |
| Fermi-edge blowup threshold | `tol_th`, with both parts required |
| Survival on `fd_only` rows | Node survival is `"n/a"`, because that `Re` path has no cut. `t0_delta > 0` still applies |
| `τ=0.02` jump | The recorded `8.5e-3` is a diagnostic ceiling, not a pass limit. The jump stays on `HOLD` until a separate directive, whatever its measured size |

---

## 4. Floor rules

1. `T_min` must hold at its own temperature and at every tested temperature above it.
2. `electron_majority`, `electron_minority`, and `ion_fe` are judged separately and never averaged.
3. `mono_hold=0` is excluded from passing and blocks floor promotion for that species. The row stays logged as `mono_exception_open`.
4. A temperature range that crosses the `τ=0.02` switch cannot supply a floor while the jump is on `HOLD`.
5. Any failure, exclusion, invalid rung, missing row, or `"n/a"` in a required criterion fails that temperature. The one exception is node survival on `fd_only` rows (§3).
6. If no temperature qualifies, record `"not_established"`. Never record `0`.
7. Values are not changed after sweep output is seen. A change needs a new version and directive before the affected run.

### 4.1 Expected effect on existing rows

| Species | On the existing `γ=1` ladder | Reason |
|---------|------------------------------|--------|
| `electron_majority`, `electron_minority` | `"not_established"` | `t0_delta=0` on every row |
| `ion_fe` | `"not_established"` | `mono_hold=0` at 0 K. Production also exceeds `tol_abs` at 1 K |

This applies v2 to recorded values. It is not a new audit result.

---

## 5. What still blocks a run

All five named tolerances are set, so unset tolerances no longer block a run. These still do:

- A separate execution directive.
- The missing audit code in [plan §2](sinc_quadrature_fp_plan.md): grid shift, `γ ≤ 0` support, a fixed-density solver, variable high-rung grids, and off-ladder temperatures.
- A rule for successive differences that reach the rounding floor, where they stop decreasing. Until one is set, such a sequence fails the trend gate.

---

## 6. Guards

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

## 7. Fact / Inference / Proposal

**Fact.** v2 locks the five named tolerances and settles the seven v1 open definitions. The numeric limits are as directed. The rule that both parts of `tol_th` must hold is an interpretation, explained in §2.1. Comparisons use recorded results only. No sweep was run, and v1 is unedited.

**Inference.** For ladder electrons, `tol_th` and the survival gate carry the decision, because `tol_abs` and `tol_ref` are both larger than the shift being tested. No species has a floor on the existing ladder under these rules.

**Proposal.** Confirm the `tol_th` combination rule. Set the rounding-floor rule for the trend gate. Then authorize the audit-only prerequisite code, starting with grid shift for Stage 1.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not execute a sweep or establish any `T_min`.
- Setting a tolerance does not authorize a run.
- Rung agreement is not quadrature accuracy.
- Does not lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change the production kernel or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
