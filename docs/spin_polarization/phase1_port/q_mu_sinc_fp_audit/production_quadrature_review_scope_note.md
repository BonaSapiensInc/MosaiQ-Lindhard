# Production quadrature review: scope before any code change

**Status:** `Q_MU_PROD_QUAD_REVIEW_SCOPE_NOTE`. Scopes a review of the production `Re χ` quadrature at low `τ` and at the `τ=0.02` switch. **It approves no kernel edit and chooses no replacement.** No code change, no sweep, no new run. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_summary_note.md`](five_stage_summary_note.md) · [`stage4_run_note.md`](stage4_run_note.md) · [`../governance_lock.md`](../governance_lock.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `b1ec5fd5a293ebbcf1472afd98e05dae38bbccaa`

---

## 1. Summary

- **The review covers `Re χ` only.** `Im χ` is a closed form and uses no grid.
- **Moving the switch cannot fix the error at the current step.** At `γ=1`, for the two samples scanned, neither formula meets `tol_abs` between about `τ=0.0015` and `1.8`.
- **The `40τ` cut is not the cause.** Changing it moved audited values by about `1e-12` or less.
- **The step is the limiting item.** Refining it everywhere on a uniform grid is expensive, so an edge-resolving method should be reviewed as well.
- **Changing `N` itself conflicts with an existing lock.** Stage 0 card §1 records production `N = default_kk_sinc_nodes = 128`, and that section may not be reopened (§7.1).
- **A constant-only edit is also unsafe.** The audit code repeats some of the same numbers as literals, so its rungs would stop sharing one grid (§3).
- **Some committed tests assert the present error.** A more accurate kernel is expected to fail them (§5).

What a change would do is read from the source and earlier notes. Nothing was built or run for this note.

---

## 2. What is under review

| Item | Current value | Where it is set | What it affects |
|------|---------------|-----------------|-----------------|
| Node count | `N=128`, so 257 nodes per branch | `default_kk_sinc_nodes` in `simulator/src/physics/Constants.hpp` | Both `Re χ` formulas |
| Step | `h = √(7π/N) ≈ 0.4145` | `simulator/src/engine/Lindhard.cpp`, from `sinc_strip_factor` | Both `Re χ` formulas. The factor `7` is also used by the Fermi–Dirac and GV integrals |
| Cut | `40τ` | Literal in `softplus_smooth_residual` and again in `softplus_scaled`, `simulator/src/core/SincQuadrature.hpp` | The first affects `Re χ` below the switch. The second affects `Im χ` |
| Switch | `τ < 0.02` uses the excised formula, otherwise `fd_only` | `singularity_excision_tau_threshold` in `Constants.hpp` | Which `Re χ` formula runs |

At `τ=0`, `Re χ` is a closed form. No option below should change it.

**`N` controls step and extent together.** To reach `h/f` through `N` alone takes `N = 128·f²`, and the extent grows by `f`. The audit runs instead used `h/f` at fixed extent, with `128·f` half-nodes. Results from those runs do not carry over to a plain increase in `N`.

---

## 3. Copies in the audit code

| Location | Copied item | If only the production constant changes |
|----------|-------------|-----------------------------------------|
| `KkLadderAudit.cpp`, high-rung sums | `7` and `128` in the step are literals, but the node count follows the constant | **Fp128 and Fp256 keep the old step with a new node count. Fp64 uses the new step.** The rungs no longer share a grid |
| `KkLadderAudit.cpp`, sums and cut counter | `40` as a literal | The audit cut no longer matches production |
| `KkLadderAudit.hpp` | `kk_path_tau_threshold = 0.02` | The audit switches at a different `τ` |
| `KkQuadratureSensitivity.cpp`, `kk_production_grid()` | Follows the constant for `N`. Cut `40` is a literal | Every audit grid moves with `N` |
| `KkFloorDiagnostic.cpp` | `production_cut = 40` | Mismatch. This file is currently locked |

Any edit must therefore either change all copies together or first give the audit code its own frozen "old production" grid. The second choice keeps the old runs reproducible.

---

## 4. Options to review

None is recommended for adoption here.

| Option | `Re χ` below the switch | `Re χ` at or above it | `Im χ` | What is known |
|--------|-------------------------|-----------------------|--------|---------------|
| A. No change | Same | Same | Same | All recorded failures stay |
| B. Larger `N` for both formulas | Changes | Changes | Same | **Conflicts with Stage 0 card §1**, which records `N=128`. Also costly, see below |
| C. Separate grid for the excised formula | Changes | Same | Same | Could keep the recorded `N=128` constant, but the card conflict must still be ruled on. Helps electrons. Leaves the `fd_only` error from `τ=0.02` to about `1.8`, so the jump is not removed by this alone |
| D. Move the switch only | Changes between the old and new threshold | Same rule | Same | **Moves the jump, does not remove it.** No position meets `tol_abs` everywhere |
| E. Change the `40τ` cut | Negligible at tested points | Same | Changes only if `softplus_scaled` is edited too | No benefit seen |
| F. Edge-resolving quadrature, for example panels placed at `s = ±√γ` | Changes | Same, unless it is also used there | Same | The audit reference resolves the edge without the sinc grid. It is audit code and was not reviewed for production cost or robustness |

**How fine a uniform step must be, from recorded runs:**

| Case | Recorded behaviour |
|------|--------------------|
| Electrons, 1000–2400 K | `shift_stable` from `h/256` |
| Electrons, 100–150 K | `shift_stable` from `h/2048` |
| Electrons, 80 K | `layer_missed` at `h`, `shift_stable` at `h/4096`. Only these two steps had shift sets |
| `γ=1` scan, no shift | `h/8` still exceeds `tol_abs` up to about `τ=0.07`, and `h/32` up to about `0.017` |

**Cost.** One `Re χ` call now evaluates 514 kernel terms. At fixed extent, `h/1024` needs about 524,000, roughly 1000 times more. This is a count, not a timing.

A smaller `τ` always needs a finer uniform step. Options B and C would therefore need either a stated lower limit in `τ` or a step that depends on `τ`.

---

## 5. What would change

### 5.1 Outputs

| Output | Effect of any option that changes `Re χ` |
|--------|------------------------------------------|
| `evaluate_lindhard(...).real()` and `real_lindhard_kk` at `τ>0` | Changes directly |
| `χ_e`, `χ_i`, and `χ_ei` grids written by `simulator/src/main.cpp` | Real parts change. `χ_ei` may change in both parts |
| RPA response, `S(q,ω)`, `S(q)` | Change through the screened denominator, even though bare `Im χ` does not |
| Plasmon pole positions and Landau damping | Change through `Re ε` |
| Longitudinal spin response at `τ>0` | Changes |
| Phase 1 Hedin and Parquet smokes | No change expected at their default 0 K. Would change at `T>0` |
| `CausalPrimitives` public bridge | No change expected. It does not use this grid, the cut, or the switch |

The largest recorded production errors at `γ=1` are about `1.1e-02` and `1.2e-02`, near `τ=0.095`. This gives the scale of the change at those two samples. It is not a bound for others.

### 5.2 Tests

| Test | Built by default | Expected effect |
|------|------------------|-----------------|
| `Stage0CardTest` | Yes | Asserts the present `fd_only` value at `τ=0.05`, `q̄=0.02`. **Fails if that sum changes** |
| `LindhardTest` | Yes | Rebuilds the current sum at `τ=0.05` from the same constant. Follows a new `N`, but fails if the formula there changes enough |
| `T0LimitTest` | Yes | Requires `Re χ` at `τ=1e-2` and `1e-4` to agree within `1e-4`. The true thermal shift may be close to that size, so an accurate kernel **may fail** |
| `Phase1KkQuadratureSensitivity` | No | Asserts that the jump is `8e-3` to `9e-3` and that a grid error above `1e-3` exists. **Fails if either is fixed** |
| `Phase1KkShiftGammaAudit` | No | Asserts that the audit sum equals production. Fails if the two separate |
| `Phase1KkPrecisionLadder` | No | Asserts 514 nodes, 516 cut hits, and the `0.02` path labels. Fails if `N` or the switch changes them |

A failing test here is not automatically a defect in a new kernel. Each changed expectation needs its own justification. **Do not widen a tolerance just to make a test pass.**

---

## 6. Records that would stop reproducing

The sha256 values stay valid as fingerprints of old files. What is lost is the ability to regenerate the same bytes from the new code.

| Record | sha256 | Calls production directly? | When a rerun would differ |
|--------|--------|----------------------------|---------------------------|
| Precision ladder log | `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` | Yes, Fp64 rows | `N` or either formula changes. Moving only the switch matters if it crosses a ladder `τ` |
| Stage 4 log | `09a7b0e63dd5e5fd95bd8f6f09f02d321c6ab2a53eb6284076bff4b01cb386a8` | Yes | Any change to `Re χ` or the switch |
| Stage 4 re-check log | `251c09bf46c02f70694ee0251b299b3ac893b772ec5ba227974894fb1aff63e3` | Yes | Any change to `Re χ` or the switch |
| Stage 1 log | `e83309d419a2f9fbdd5723acaf870b979de47ca7ab3b6f87771c9fd9bdc4c27d` | No | Audit grid moves with `N` |
| v5 run log | `db1a14ca5bbc6f67b31dbec6c0cebb31bcded690e8398acadbd8c903986f66c0` | No | Same |
| High-temperature probe log | `647a1ec76aa1666106017fcf5b759f4f58e18ae24c781acc8352f9c1c14e9905` | No | Same |
| Stage 2 log | `7b3c5d8904c1f160a4dcf56ac8319d52caf670c68ad54f9dd802132e5387541b` | No | Same |
| v6 ion log | `4bfa7b6dd17139567e13460b0e04b1e6f1c642ff10f642bd5e7fd75e2e239fd8` | No | Same |
| Stage 5 log | `05e874de1a3434bd839bc731f123f87ec034c224d35c10b6409fda5a9ac2668b` | No | Same |
| `T0LimitTest` grid file | `1e99058cfaba41559131e363fcf89afcbfc3cc64e53271a8b82f7f4d4ecfa0af` | Yes, `τ=1e-4` | The excised sum gains nodes near the edge |

- **The six "No" logs can be kept reproducible** by freezing the old audit grid first (§3). Their "production" rows are audit copies of the production formula, not calls to it.
- The printed values at `τ=0.05` in [`02_stage0_spec_card.md`](../../02_stage0_spec_card.md) §3.1 would also become historical if the `fd_only` sum changes.
- The T1 manifest [`t1_jsonl_manifest_v1.jsonl`](../t1_jsonl_manifest_v1.jsonl) holds residuals from 0 K smokes. No change is expected, but this should be confirmed because AUTH-K11 was closed on it.
- The older raw log cited in [`../q_mu_80_to_0k_audit_run_report.md`](../q_mu_80_to_0k_audit_run_report.md) was already superseded by later runner fields.
- Files under `simulator/output/` are not tracked. Any that hold `Re χ` or RPA values at `τ>0` would be out of date.

Earlier notes stay as written. They describe the old kernel.

---

## 7. Approvals needed before a kernel edit

**No existing AUTH ticket covers this change, and this note does not create one.** Current directives keep the production kernel, its grid, its cut, and its switch fixed.

### 7.1 Existing locks that still apply

| Lock | Consequence for the review |
|------|----------------------------|
| `evaluate_lindhard` signature widening is forbidden | No new argument for step, `N`, or tolerance |
| `CausalPrimitives` contract is unchanged | No public bridge change |
| Stage 0 card §1 may not be reopened | It records production `N=128`, the sign, and the normalization. Option B contradicts it as written. Options C and F need a ruling on whether that entry covers them. An unresolved conflict stops the work |
| `BUILD_PHASE1=OFF` by default | A production fix cannot depend on Phase 1 code |
| `allow_promote=0` | High-precision rungs stay audit-only and may not feed production |
| AUTH-K3 is deferred, and Keldysh is read-only | No export of new values to Keldysh |

### 7.2 Approvals to obtain, in order

These steps are proposed here. Each needs an explicit user directive.

| # | Approval | Must be fixed at that point |
|---|----------|-----------------------------|
| 1 | Open the review | Which options are compared, the target `τ` range, and how the Stage 0 card §1 entry `N=128` applies to each |
| 2 | Acceptance criteria | Samples, limits, and allowed cost, before any candidate is evaluated. Existing v6 limits are not relaxed |
| 3 | Freeze the old audit grid | Audit-only edit, including permission for any locked file. The ladder log must stay byte-identical |
| 4 | Prototype outside production | Audit-only comparison against the reference. Production unchanged |
| 5 | Kernel edit | Named files, chosen option, every changed test expectation, and a rollback commit |
| 6 | New baselines | New log hashes recorded beside the old ones, never over them |
| 7 | Audit of the new kernel | New run of the five stages. Old passes and failures do not carry over |

Lifting Q-μ `HOLD` is not in this list. It needs its own later declaration, even if every step succeeds.

---

## 8. Kept separate: the ion `fd_only` rule

This review is about how `Re χ` is computed. Whether an accurate `fd_only` row may support an ion `T_min` is a question about the rules.

- This note proposes no `ion_fe` accuracy rule and no new tolerance draft. v6 stays in force.
- A better kernel would not give `ion_fe` a floor by itself, because its nonzero rows would still be `fd_only` under v6.
- A new ion rule would not repair the kernel either.
- The two should not share a directive or a commit. Otherwise a rule could be fitted to the new kernel's output.

---

## 9. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 10. Fact / Inference / Proposal

**Fact.** Stage 0 card §1 records production `N=128` and may not be reopened. The production settings, their copies in the audit code, and the test assertions are as listed in §2, §3, and §5.2. Three recorded audit logs call production directly, and six do not. No AUTH ticket covers a kernel edit.

**Inference.** Option D alone cannot meet `tol_abs`, because both formulas fail between about `τ=0.0015` and `1.8` at the scanned samples. A uniform grid is probably too costly for the electron temperatures of interest, so option F deserves a serious comparison. The effects in §5 and §6 are expectations from reading the code.

**Proposal.** If the review is opened, start with approvals 1 and 2 as one documentation-only directive: rule on the Stage 0 card conflict, then fix the options, `τ` range, samples, limits, and cost before anything is evaluated. Freezing the old audit grid should come next, before any candidate is written.

---

## 11. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not approve, select, or implement a quadrature change.
- Does not change `N`, the step, the `40τ` cut, the switch, or any test.
- No `T_min` is established, for any species. Does not lift Q-μ HOLD or the `τ=0.02` jump `HOLD`.
- Does not add an ion `fd_only` rule, a tolerance draft, or an AUTH ticket.
- Does not re-score or alter any earlier result, or resolve the `mono_hold=0` exception.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
