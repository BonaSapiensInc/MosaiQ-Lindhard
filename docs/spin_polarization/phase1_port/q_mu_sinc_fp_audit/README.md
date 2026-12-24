# Q-μ sinc / FP audit — auxiliary project

**Status:** `Q_MU_SINC_FP_AUDIT_AUX`. Protocol, plan, and audit-only controls. **Stages 1 and 2, one v5 trend-gate run, one high-temperature electron probe, and one v6 ion run executed; Stage 3 closed as an audit deliverable from existing logs; Stage 4 executed twice, first `unresolved`, then `discretization` on re-check; Stage 5 executed once, rungs `consistent` for all three species; quadrature prototypes compared once outside production; F-full then adopted for production `Re χ` at `τ>0` by user ruling; factor of four between `Im χ` and `Re χ` reviewed and prototyped outside production with `7/40`, ruling pending; stored `k_F` prefactor found inconsistent with its own formula; `k_F`, `Im χ`, and `v` then corrected together, first outside production and then in production by user directive (Step 1); two defective `SumRulesTest` checks then replaced (Step 2); static `S(q)` made two-sided, with its missing `S_ei` factor and narrow plasmon restored (Step 3); plasmon extractor made to return the weakly damped branch (Step 4); ZetaRPA small-`q̄` options compared outside production, none adopted, and PolyLog output rules set; `q`-dependent ZetaRPA weights prototyped outside production, not adopted; ZetaRPA rows then flagged where they are not neutral, and PolyLog zeros moved to their own file with a status, in production; compressibility and sum-rule constraints on small-`q̄` `W_ab(q)` then scoped, Q2 against Q4 asymptotics compared, and `v`-position-independent rescue metrics defined, with no weight adopted; tracked traces and figures then regenerated under the current baseline, with option C flags and PolyLog rule P7; sibling anchors re-observed, gamma-sweep output named by pathway, and PolyLog kept off the Zeta `χ` grid.** No `T_min` established. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`../README.md`](../README.md) · [`../q_mu_80_to_0k_audit_followup_note.md`](../q_mu_80_to_0k_audit_followup_note.md) · [`../q_mu_80_to_0k_audit_contract_spec.md`](../q_mu_80_to_0k_audit_contract_spec.md) · [`../kk_precision_ladder.md`](../kk_precision_ladder.md) · [`../open_questions.md`](../open_questions.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `c62582ed42b43cc8ac1d7d498ed9568dd70d8952`

---

## 1. Scope

The auxiliary project asks one question: **down to what temperature, for each species, is the production `Re χ` quadrature accurate enough to use as audit evidence?** That floor is called `T_min`. It is a numerical accuracy limit, not a physical temperature scale.

| File | Content |
|------|---------|
| [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) | Definition of `T_min` and the five audit stages |
| [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) | Parameters, sweeps, edge-aligned shifts with the near-edge node criterion, prerequisites, stop table, and report fields |
| [`grid_shift_gamma_audit_note.md`](grid_shift_gamma_audit_note.md) | Audit-only grid-shift and `γ ≤ 0` controls, with point checks |
| [`fixed_density_gamma_note.md`](fixed_density_gamma_note.md) | Audit-only fixed-density `γ(T)` solver, with solved values |
| [`variable_grid_rung_note.md`](variable_grid_rung_note.md) | Audit-only variable grids on Fp128 / Fp256, with point checks |
| [`row_gate_fields_note.md`](row_gate_fields_note.md) | Audit-only v4 baseline and shift-status fields, with point checks and open points |
| [`trend_gate_fields_note.md`](trend_gate_fields_note.md) | Audit-only v5 trend origin, `pre_resolution`, and `unresolved_at_floor`, for future runs only |
| [`v6_floor_labels_note.md`](v6_floor_labels_note.md) | Audit-only v6 ion `floor_diagnostic` labels and their measured levels, for future runs only |
| [`stage1_run_note.md`](stage1_run_note.md) | Stage 1 audit run: results, gate outcomes, and per-species disposition |
| [`v5_trend_gate_run_note.md`](v5_trend_gate_run_note.md) | v5 trend-gate audit run on a new sample: results, gate outcomes, and per-species disposition |
| [`high_t_electron_probe_note.md`](high_t_electron_probe_note.md) | High-temperature electron probe of the production step: node survival against `tol_abs` and `tol_th` |
| [`stage2_run_note.md`](stage2_run_note.md) | Stage 2 audit run, with a `γ=1` against fixed-density comparison: results, gate outcomes, and per-species disposition |
| [`v6_ion_run_note.md`](v6_ion_run_note.md) | First audit run under v6, ions only: labels, gate outcomes, and disposition |
| [`stage3_closure_criteria_note.md`](stage3_closure_criteria_note.md) | Criteria for closing Stage 3 as an audit deliverable |
| [`stage3_closure_note.md`](stage3_closure_note.md) | Stage 3 closure from existing logs, with full ladder tables and a C1–C9 check. No `T_min`, no HOLD lift |
| [`stage4_run_note.md`](stage4_run_note.md) | Stage 4 run at the `τ=0.02` switch. One sample `unresolved`, one `discretization`. The jump stays on `HOLD` |
| [`stage4_recheck_note.md`](stage4_recheck_note.md) | Stage 4 re-check to `h/1024` with a third sample and unchanged limits. All three `discretization`. The jump stays on `HOLD` |
| [`stage5_run_note.md`](stage5_run_note.md) | Stage 5 cross-rung gate on a new sample. All rows within `tol_rung`, none held. Other gates still fail, so no `T_min` |
| [`five_stage_summary_note.md`](five_stage_summary_note.md) | **Summary of Stages 1–5.** Results, remaining failures, and what was not tested. No `T_min`, and Q-μ stays on `HOLD` |
| [`production_quadrature_review_scope_note.md`](production_quadrature_review_scope_note.md) | Scope for reviewing the production `Re χ` quadrature before any code change: options, affected outputs and logs, and approvals needed. Approves no edit |
| [`production_quadrature_review_criteria_note.md`](production_quadrature_review_criteria_note.md) | Pre-run criteria for that review: options, samples, unchanged v6 limits, and cost. How Stage 0 card §1 applies to adoption is `PENDING_USER_RULING`. Approves no run or edit |
| [`legacy_audit_grid_freeze_note.md`](legacy_audit_grid_freeze_note.md) | Freezes the audit grid settings and the Fp64 rung apart from production. Ladder log unchanged. Audit code only |
| [`quadrature_prototype_comparison_note.md`](quadrature_prototype_comparison_note.md) | Prototype comparison outside production. F-full meets every criterion, F-low the low-`τ` ones, and C fails stability. Nothing adopted |
| [`f_full_production_transition_note.md`](f_full_production_transition_note.md) | **Production change.** Narrow card ruling, F-full for `Re χ` at `τ>0`, root finder fix, changed test expectations, drift guards, and old and new hashes |
| [`im_re_factor_of_four_review_note.md`](im_re_factor_of_four_review_note.md) | Review of the factor of four between `Im χ` and `Re χ`: effect on `ε`, plasmon roots, RPA, and `S(q)`, and options. `PENDING_USER_RULING`. Changes no code |
| [`im_re_factor_of_four_prototype_note.md`](im_re_factor_of_four_prototype_note.md) | Prototype of that change outside production, with and without rescaling `7/40`: `S(q)`, f-sum, roots, SCR, and test results. `PENDING_USER_RULING`. Changes no code |
| [`kf_lock_consistency_audit_note.md`](kf_lock_consistency_audit_note.md) | Audit of the stored `k_F` prefactor: provenance, call sites, effect on `ε`, and which checks depend on it. Rejects `0.700554` as a calibration constant. `PENDING_USER_RULING`. Changes no code |
| [`kf_im_re_prototype_note.md`](kf_im_re_prototype_note.md) | Joint prototype of `k_F`, `Im χ`, and `v` outside production, checked against the plasmon frequency, Debye–Hückel, f-sum, and static KK. Lists remaining `S(q)`, `S_ei`, and extractor problems. `PENDING_USER_RULING`. Changes no code |
| [`kf_im_re_transition_note.md`](kf_im_re_transition_note.md) | **Production change, Step 1.** `k_F`, `Im χ`, `v` on both paths, and removal of `7/40`. Theory checks, changed test expectations, the deferred `SumRulesTest` failure, and old and new hashes |
| [`kf_im_re_transition_step2_note.md`](kf_im_re_transition_step2_note.md) | **Test change, Step 2.** Static KK and the plasma frequency at three `r_s` replace perfect screening and compressibility. Deliberate errors in `v` now fail the suite |
| [`kf_im_re_transition_step3_note.md`](kf_im_re_transition_step3_note.md) | **Production change, Step 3.** Static `S(q)` covers `\|ω̄\| ≤ cut`, has the missing `S_ei` factor, and resolves narrow plasmons. Matches Debye–Hückel, free particles, and neutrality. ZetaRPA differs at small `q̄` |
| [`kf_im_re_transition_step4_note.md`](kf_im_re_transition_step4_note.md) | **Production change, Step 4.** `PlasmonPoleExtractor` returns the plasmon and matches the Step 2 plasma frequencies. Ion modes are excluded. Records the open ZetaRPA neutrality gap at small `q̄` |
| [`zeta_rpa_small_q_and_polylog_criteria_note.md`](zeta_rpa_small_q_and_polylog_criteria_note.md) | **Documentation only.** Compares three ZetaRPA options at small `q̄`. None gives both neutrality and rescue, and none is adopted. Sets rules that keep PolyLog roots out of plasmon dispersion |
| [`zeta_q_dependent_weight_prototype_note.md`](zeta_q_dependent_weight_prototype_note.md) | **Prototype outside production.** ZetaRPA weights that tend to 1 as `q → 0`. A quartic form is neutral and keeps every rescue, but with a much larger response. A quadratic form misses the limits. Not adopted |
| [`zeta_c_flag_and_polylog_quarantine_note.md`](zeta_c_flag_and_polylog_quarantine_note.md) | **Production change, output only.** Adds a `non_neutral` flag to two-component ZetaRPA rows and applies PolyLog rules P2 to P6. No existing value changes. Records the extra trailer on `d272b3c` |
| [`zeta_compressibility_and_rescue_metric_note.md`](zeta_compressibility_and_rescue_metric_note.md) | **Documentation only.** Derives candidate small-`q̄` `W_ab(q)` behavior and `κ` from compressibility and sum-rule constraints. Compares Q2 and Q4 asymptotics. Defines pole-shift, residual-norm, and damping-bounded rescue metrics. Records the Stage 2 pre-regeneration gate. Not adopted |
| [`figure_regeneration_note.md`](figure_regeneration_note.md) | **Figure regeneration.** Tracked traces and figures rebuilt under the current baseline. Option C flags and StandardRPA small-`q̄` pairs shown. PolyLog omitted from plasmon figures. Artifact hashes and the superseded-figure ledger |
| [`audit_rebaseline_and_output_hygiene_note.md`](audit_rebaseline_and_output_hygiene_note.md) | **Output hygiene and re-baseline.** Re-observed Keldysh HEAD and dirty porcelain. Records the `7fe4ea19` copy history, pathway-specific gamma-sweep names, PolyLog isolation from the Zeta `χ` grid, non-promoting `Co-authored-by` metadata, and the deferred `Re χ` low-`T` / spin-RG gate |
| [`tolerance_draft_v6.md`](tolerance_draft_v6.md) | **Current, for future runs only.** All limits in force, unchanged from v5, plus diagnostic labels for ion trend changes at a measured rounding or truncation level |
| [`tolerance_draft_v5.md`](tolerance_draft_v5.md) | Historical record, and the version the v5 trend-gate run, the high-temperature probe, and Stage 2 were judged under. Superseded by v6, which keeps its electron trend origin, rounding-floor start, and ion secondary-check rules |
| [`tolerance_draft_v4.md`](tolerance_draft_v4.md) | Historical record, and the version Stage 1 was judged under. Superseded by v5, then v6, which still relies on its `γ=1` baseline comparison |
| [`tolerance_draft_v3.md`](tolerance_draft_v3.md) | Historical record. Superseded by v4, v5, then v6, which still relies on its rounding-floor and `T_min` floor rules |
| [`tolerance_draft_v2.md`](tolerance_draft_v2.md) | Historical record. Superseded by v3, v4, v5, then v6, which still relies on its explanations and definitions |
| [`tolerance_draft_v1.md`](tolerance_draft_v1.md) | Historical record. Superseded by v2, v3, v4, v5, then v6 |

It starts from four recorded results in the [follow-up note](../q_mu_80_to_0k_audit_followup_note.md):

- The ion 1 K → 0 K reversal appears in a grid-independent reference at fixed `γ=1`.
- Production `Re χ` jumps by `8.5e-3` at the `τ=0.02` formula switch.
- No electron thermal residual node survives at `γ=1` on the ladder.
- Where electron nodes do survive, the thermal shift can be wrong by orders of magnitude.

---

## 2. Separation

| Boundary | Rule |
|----------|------|
| Production kernel | `Re χ` at `τ>0` uses F-full since the [transition](f_full_production_transition_note.md). The `N=128` grid, `40τ` cut, and `τ=0.02` switch remain only in the frozen audit code. Audit results do not feed production |
| Q-μ HOLD | Neither this project nor a completed run of it lifts HOLD. That needs a later explicit declaration |
| Neighboring gates | Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, and AUTH-K7 stay OPEN. AUTH-K3 and T3 are not lifted |
| Build | `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` by default. Any later run uses a build directory outside the repository |
| Masses | Production `1836.15267343` stays separate from Fe `55.845 × 1836.15267343` |
| Execution | A run needs its own directive. Several stages also need source changes first (plan §2) |

---

## 3. Anchors and guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint / prior lock observation | `b6a6be91da0430a487e3dbe306dab7888469d7fe` / `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Keldysh HEAD / dirty porcelain, re-observed | `47344781cb2c8ea90231818421898e8aa69b6ce6` / **46**. Figure-regeneration observation `ae76ae9f68b67395bb119114dbdaee5df46448cd` / **46**. Earlier observed HEADs `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997`, `64e6aedae2cb710d14fc24911a86193d3ffbc4c3`, `63a38b5153e35f3055fe4bd7c3f133009f0f579f`, `3a81a913586009afe04276df4ea035ec97e53f46`, `29ee06b9defe08456171278702f29fb95522159e`, and `5861f7e713d7f07bd645f721f92862c835d413e7`. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 4. Fact / Inference / Proposal

**Fact.** This directory holds a protocol, a plan, and six tolerance drafts, of which v6 is current for future runs. Stage 1 was run once and is recorded in [`stage1_run_note.md`](stage1_run_note.md). It was judged under v4, and no species passed every gate. Later drafts do not re-score it. One run on a different sample was judged under v5 and is recorded in [`v5_trend_gate_run_note.md`](v5_trend_gate_run_note.md). No species passed every gate there either. A high-temperature electron probe is recorded in [`high_t_electron_probe_note.md`](high_t_electron_probe_note.md). Nodes survive at the production step there, but `tol_th` still fails. Stage 2 was run once under v5 and is recorded in [`stage2_run_note.md`](stage2_run_note.md), again with no species passing every gate. It includes a fixed-density comparison in which the ion reversal is absent. Stage 3 was then closed as an audit deliverable from existing logs, under the criteria in [`stage3_closure_criteria_note.md`](stage3_closure_criteria_note.md). The result is in [`stage3_closure_note.md`](stage3_closure_note.md): the ion reversal comes from holding `γ=1`. The `mono_hold=0` and `mono_exception_open` records are unchanged. Stage 4 was then run once and is recorded in [`stage4_run_note.md`](stage4_run_note.md). Precision is ruled out as the cause of the `τ=0.02` jump. The jump shrinks with the step at both samples, but one misses the fixed limit, so that run's result is `unresolved`. A re-check down to `h/1024`, with a third sample and unchanged limits, classifies the jump as `discretization` at all three samples ([`stage4_recheck_note.md`](stage4_recheck_note.md)). The production step and the switch are unchanged, and the jump stays on `HOLD`. Stage 5 was then run once on a new sample ([`stage5_run_note.md`](stage5_run_note.md)). The rungs agree within `tol_rung` on every row and no row was held, but no temperature passes the other gates. The earlier 70 K ion `tol_rung` failure stands. All five stages and their remaining failures are summarized in [`five_stage_summary_note.md`](five_stage_summary_note.md). A review of the production quadrature is scoped in [`production_quadrature_review_scope_note.md`](production_quadrature_review_scope_note.md), and its criteria are fixed in [`production_quadrature_review_criteria_note.md`](production_quadrature_review_criteria_note.md). The audit grid is now frozen apart from the production settings ([`legacy_audit_grid_freeze_note.md`](legacy_audit_grid_freeze_note.md)). Prototypes were then compared once outside production ([`quadrature_prototype_comparison_note.md`](quadrature_prototype_comparison_note.md)). An edge-resolving rule used at every `τ>0` met every criterion, and the refined uniform grid did not. The user then ruled on Stage 0 card §1 and approved that rule for production, which now uses it ([`f_full_production_transition_note.md`](f_full_production_transition_note.md)). Earlier results in this directory describe the former grid. The factor of four between production `Im χ` and `Re χ` was then reviewed without any code change ([`im_re_factor_of_four_review_note.md`](im_re_factor_of_four_review_note.md)). A prototype outside production then changed it together with the `7/40` calibration ([`im_re_factor_of_four_prototype_note.md`](im_re_factor_of_four_prototype_note.md)). The f-sum and static KK checks hold there, and 34 of 38 tests pass. Nothing is adopted, and both rulings are `PENDING_USER_RULING`. An audit then found that the stored `k_F` prefactor, 1.70448, does not equal `(9π/4)^{1/3}` as its comment says ([`kf_lock_consistency_audit_note.md`](kf_lock_consistency_audit_note.md)). It rejects any fitted `S(q)` constant until that is ruled on. A joint prototype outside production then corrected `k_F`, `Im χ`, and a missing `k_F²` in `v` ([`kf_im_re_prototype_note.md`](kf_im_re_prototype_note.md)). It matches independent theory with no fitted constant, and 32 of 38 tests pass. It also lists three further problems in `S(q)` and the plasmon extractor. A later directive applied the corrections to production as Step 1 ([`kf_im_re_transition_note.md`](kf_im_re_transition_note.md)). That left `SumRulesTest` failing on two checks with wrong targets. Step 2 replaced them with static KK and the plasma frequency at three `r_s` ([`kf_im_re_transition_step2_note.md`](kf_im_re_transition_step2_note.md)), and both suites pass again. Step 3 then corrected static `S(q)`: both signs of `ω`, the missing `S_ei` factor, and narrow plasmon peaks ([`kf_im_re_transition_step3_note.md`](kf_im_re_transition_step3_note.md)). Step 4 then made the plasmon extractor return the weakly damped branch instead of the damped zero ([`kf_im_re_transition_step4_note.md`](kf_im_re_transition_step4_note.md)). All three further problems are now corrected. One new problem is open: ZetaRPA breaks charge neutrality at small `q̄`, because its channel weights do not satisfy `W_ee W_ii = W_ei²`. Three options were then compared outside production ([`zeta_rpa_small_q_and_polylog_criteria_note.md`](zeta_rpa_small_q_and_polylog_criteria_note.md)). Setting `W_ei = √(W_ee W_ii)` meets that condition but is still not neutral, which needs all three weights equal as `q → 0`. No option is adopted. The same note excludes PolyLog roots from plasmon dispersion by default, and the code does not follow all of its rules yet. Weights that tend to 1 as `q → 0` were then prototyped outside production ([`zeta_q_dependent_weight_prototype_note.md`](zeta_q_dependent_weight_prototype_note.md)). A quartic form is neutral and keeps every rescue, but its crossover scale has no physical basis yet, so it is not adopted. The locked weights stay, and production output now flags the rows that are not neutral ([`zeta_c_flag_and_polylog_quarantine_note.md`](zeta_c_flag_and_polylog_quarantine_note.md)). The same change applies the PolyLog rules in code. The PolyLog zeros at small `q̄` turn out to be numerical artifacts. Compressibility and sum-rule constraints on a candidate small-`q̄` `W_ab(q)` are then scoped in [`zeta_compressibility_and_rescue_metric_note.md`](zeta_compressibility_and_rescue_metric_note.md). Neutrality and compressibility require `W_ab → 1` faster than `q̄²`. Q2 leaves a shifted `q²` coefficient; Q4 returns the StandardRPA slope. `κ` is not fixed by the sum rules. The `1e6` rescue count is replaced in that note by pole-shift, residual-norm, and damping-bounded checks. No weight is adopted. Tracked traces and figures were then regenerated under the current baseline ([`figure_regeneration_note.md`](figure_regeneration_note.md)). Option C flags and StandardRPA small-`q̄` pairs are visible. PolyLog is absent from the plasmon figures. Sibling anchors were then re-observed, gamma-sweep output was named by pathway, and PolyLog was kept off the Zeta `χ` grid ([`audit_rebaseline_and_output_hygiene_note.md`](audit_rebaseline_and_output_hygiene_note.md)). v6 was written after Stage 2 and does not re-score any earlier run. One ion run on a new sample was then judged under v6 and is recorded in [`v6_ion_run_note.md`](v6_ion_run_note.md). Every trend sequence passed there, so the labels had no failure to explain, and no floor was found. Its ion labels are now coded for future runs only ([`v6_floor_labels_note.md`](v6_floor_labels_note.md)). Tests of the audit code are recorded in [`grid_shift_gamma_audit_note.md`](grid_shift_gamma_audit_note.md), [`fixed_density_gamma_note.md`](fixed_density_gamma_note.md), [`variable_grid_rung_note.md`](variable_grid_rung_note.md), [`row_gate_fields_note.md`](row_gate_fields_note.md), and [`trend_gate_fields_note.md`](trend_gate_fields_note.md). The last one closes the v5 §6 code gap for future runs only. `T_min` stays `"not_established"` for all three species. Other numbers quoted in this directory come from the follow-up note or are arithmetic on recorded constants, and are marked as such.

**Inference.** A per-species floor is needed because the electron and ion rows fail for different reasons and at very different reduced temperatures.

**Proposal.** Read the limits in [`v6_floor_labels_note.md`](v6_floor_labels_note.md) §5 before a run reports v6 ion labels. A label gives a likely reason for a trend failure but does not turn it into a pass. Fix the sample and step list before every run. Each further run needs its own directive.

---

## 5. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` value is established here.
- Does not lift Q-μ HOLD or resolve the `mono_hold=0` exception.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not promote binary128 / binary256 to production.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Two-fermion jellium is not Dual-Res.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
