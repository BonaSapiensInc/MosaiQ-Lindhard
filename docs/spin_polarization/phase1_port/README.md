# Phase 1 port — document index

**Status:** Design-Only. This directory does not authorize implementation, CMake, CTest, PHYSICS PASS, or SC closure.  
**Parents:** [`../00_design_plan.md`](../00_design_plan.md) · [`../02_stage0_spec_card.md`](../02_stage0_spec_card.md) · [`../../README.md`](../../README.md)  
**Branch (working baseline):** `feat/lindhard-phase1-port` — absent from the current tree. The anchor is `main` @ `ddcc132`.  
**License Holder:** Bona Sapiens, Inc.  
**Authored:** 2026-12-21

---

## 0. What this directory owns

The existing **Phase 1** in the Lindhard documentation is the two-component plasma / dual-pathway production stack. The **Phase 1 port** here leaves that production path unchanged and designs a Hedin–Parquet stage machine on continuum `(q, ω)` Spin-Polarized Fe Jellium as a **separate track**.

| This directory | Existing owner (do not modify) |
|----------------|--------------------------------|
| Port summary · eight steps · index | This file |
| M0–M4 roadmap · gates · promotion rules | [`roadmap.md`](roadmap.md) |
| Grok Build implementation-plan report (original record) | [`grok_port_report.md`](grok_port_report.md) |
| Keldysh RO · Dual-Res seal · Dual-Res vs two-fermion jellium non-equivalence · `dual_used=0` · `dualres_reads=0` · label firewall | [`governance_lock.md`](governance_lock.md) |
| FP64 default · binary64/128/256 · `uint64_t limbs[4]` | [`kk_precision_ladder.md`](kk_precision_ladder.md) |
| AUTH tickets · low-T sweep `ω≈μ` pre-block | [`open_questions.md`](open_questions.md) |
| M1 CTest gates · `λ=0` smoke record | [`m1_ctest_gates_record.md`](m1_ctest_gates_record.md) |
| Q-μ1–Q-μ7 `ω≈μ` pre-block record | [`q_mu_preblock_record.md`](q_mu_preblock_record.md) |
| M3 Hedin / Parquet continuum smoke record | [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md) |
| T1 external contract packet draft | [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md) |
| T1 `jsonl_manifest_v1` dry validation note | [`t1_jsonl_manifest_v1_validation_note.md`](t1_jsonl_manifest_v1_validation_note.md) |
| T2 spin/channel ownership audit note | [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) |
| T2 spin-channel contract draft | [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md) |
| Remaining gates and pre-implementation checklist | [`remaining_gates_and_preimpl_checklist.md`](remaining_gates_and_preimpl_checklist.md) |
| S5–S8 regression smoke verification note | [`s5_s8_regression_smoke_note.md`](s5_s8_regression_smoke_note.md) |
| Remaining open questions ledger | [`remaining_open_questions_ledger.md`](remaining_open_questions_ledger.md) |
| T3 hold / non-approval packet | [`t3_hold_non_approval_packet.md`](t3_hold_non_approval_packet.md) |
| Kim–Moriya comparison specification | [`kim_moriya_comparison_spec.md`](kim_moriya_comparison_spec.md) |
| Kim–Moriya comparison procedure | [`kim_moriya_comparison_procedure.md`](kim_moriya_comparison_procedure.md) |
| Kim–Moriya Gate 1–5 audit record | [`kim_moriya_gate_audit_record.md`](kim_moriya_gate_audit_record.md) |
| Kim–Moriya comparison run protocol | [`kim_moriya_comparison_run_protocol.md`](kim_moriya_comparison_run_protocol.md) |
| Kim–Moriya SCR control grid specification | [`kim_moriya_scr_control_grid_spec.md`](kim_moriya_scr_control_grid_spec.md) |
| Kim–Moriya execution profile | [`kim_moriya_execution_profile.md`](kim_moriya_execution_profile.md) |
| Kim–Moriya comparison run report | [`kim_moriya_comparison_run_report.md`](kim_moriya_comparison_run_report.md) |
| Kim–Moriya in-grid sample review | [`kim_moriya_in_grid_sample_review.md`](kim_moriya_in_grid_sample_review.md) |
| Kim–Moriya in-grid evaluation plan | [`kim_moriya_in_grid_evaluation_plan.md`](kim_moriya_in_grid_evaluation_plan.md) |
| Kim–Moriya in-grid sample coordinates | [`kim_moriya_in_grid_samples.md`](kim_moriya_in_grid_samples.md) |
| Kim–Moriya in-grid numeric run report | [`kim_moriya_in_grid_numeric_run_report.md`](kim_moriya_in_grid_numeric_run_report.md) |
| Kim–Moriya in-grid physics interpretation | [`kim_moriya_in_grid_physics_interpretation.md`](kim_moriya_in_grid_physics_interpretation.md) |
| Kim–Moriya intersection SCR control-grid convention | [`kim_moriya_intersection_control_grid_convention.md`](kim_moriya_intersection_control_grid_convention.md) |
| Q-WT1 Ward–Takahashi diagnostic boundary review | [`q_wt1_diagnostic_boundary_review.md`](q_wt1_diagnostic_boundary_review.md) |
| Q-Fe1–Q-Fe3 polarization, mass-source, and density-seed boundary review | [`q_fe1_fe3_seed_boundary_review.md`](q_fe1_fe3_seed_boundary_review.md) |
| Q-N1 continuum Parquet definition boundary review | [`q_n1_continuum_parquet_boundary_review.md`](q_n1_continuum_parquet_boundary_review.md) |
| Q-EP1 Migdal and dual-omega scale boundary review | [`q_ep1_migdal_dual_omega_boundary_review.md`](q_ep1_migdal_dual_omega_boundary_review.md) |
| Q-μ full low-T ladder boundary review | [`q_mu_full_low_t_ladder_boundary_review.md`](q_mu_full_low_t_ladder_boundary_review.md) |
| Non-physics governance closure review | [`non_physics_governance_closure_review.md`](non_physics_governance_closure_review.md) |
| Input and residual criteria | [`input_and_residual_criteria.md`](input_and_residual_criteria.md) |
| T1 boundary approval request | [`t1_boundary_approval_request.md`](t1_boundary_approval_request.md) |
| T1 boundary approval record | [`t1_boundary_approval_record.md`](t1_boundary_approval_record.md) |
| T1 verification and re-check procedure | [`t1_verification_and_recheck_procedure.md`](t1_verification_and_recheck_procedure.md) |
| T1 `jsonl_manifest_v1` artifact | [`t1_jsonl_manifest_v1.jsonl`](t1_jsonl_manifest_v1.jsonl) |
| T1 manifest verification log | [`t1_manifest_verification_log.md`](t1_manifest_verification_log.md) |
| T1 boundary close record | [`t1_boundary_close_record.md`](t1_boundary_close_record.md) |
| T1 AUTH-K3 ingest review request | [`t1_k3_ingest_review_request.md`](t1_k3_ingest_review_request.md) |
| T1 AUTH-K3 ingest deferral record | [`t1_k3_ingest_deferral_record.md`](t1_k3_ingest_deferral_record.md) |
| AUTH-K3 re-scope review and boundary check | [`auth_k3_rescope_review.md`](auth_k3_rescope_review.md) |
| Q-Fe2 then Q-Fe3 mass-source and density-seed confirmation | [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md) |
| Q-Fe1 polarization, exchange-splitting, and occupancy input convention | [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md) |
| Q-WT1 continuum Ward–Takahashi `q→0` limit and `q_floor` design review | [`q_wt1_ward_takahashi_design_review.md`](q_wt1_ward_takahashi_design_review.md) |
| Q-N1 continuum Parquet `s/t/u` jellium-bubble design review | [`q_n1_continuum_parquet_design_review.md`](q_n1_continuum_parquet_design_review.md) |
| Q-EP1 Migdal window and dual-omega scale design review | [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md) |
| Q-μ full `80→0 K` low-T ladder audit and design review | [`q_mu_full_low_t_ladder_audit_design_review.md`](q_mu_full_low_t_ladder_audit_design_review.md) |
| AUTH-K7 spin-degeneracy / `g_s` policy review | [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md) |
| AUTH-K4 `chi_spin_retarded` spin-channel ownership review | [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md) |
| AUTH-K5 `spin_polarized=1` and KBE `n_spin=1` ownership / enablement review | [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md) |
| T3 `HELD` / `NON-APPROVED` freeze confirmation | [`t3_hold_freeze_confirmation.md`](t3_hold_freeze_confirmation.md) |
| AUTH-K3 post-freeze re-check review | [`auth_k3_recheck_review.md`](auth_k3_recheck_review.md) |
| M4 freeze record | [`m4_freeze_record.md`](m4_freeze_record.md) |
| Q-μ `80→0 K` precision / path audit scope review | [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md) |
| T2 hold decision note | [`t2_hold_decision_note.md`](t2_hold_decision_note.md) |
| AUTH-K3 deferral preconditions note | [`auth_k3_deferral_preconditions_note.md`](auth_k3_deferral_preconditions_note.md) |
| T3 unmet physics-preconditions hold note | [`t3_physics_preconditions_hold_note.md`](t3_physics_preconditions_hold_note.md) |
| Q-WT1 / Q-N1 / Q-EP1 verification spec draft | [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md) |
| Q-μ `80→0 K` pre-audit checklist | [`q_mu_80_to_0k_pre_audit_checklist.md`](q_mu_80_to_0k_pre_audit_checklist.md) |
| T2 standalone review criteria note | [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md) |
| CS-RG three-sector RG flow schema | [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md) |
| `K_ep=0` regression verification note | [`k_ep_zero_regression_verification_note.md`](k_ep_zero_regression_verification_note.md) |
| AUTH-K7 standalone decision note | [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) |
| AUTH-K4 standalone decision note | [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) |
| AUTH-K5 standalone decision note | [`auth_k5_standalone_decision_note.md`](auth_k5_standalone_decision_note.md) |
| Q-N1 continuum Parquet scope note | [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md) |
| Q-WT1 Ward–Takahashi scope note | [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md) |
| Q-EP1 Migdal and dual-omega scope note | [`q_ep1_migdal_dual_omega_scope_note.md`](q_ep1_migdal_dual_omega_scope_note.md) |
| Q-μ `80→0 K` audit contract spec | [`q_mu_80_to_0k_audit_contract_spec.md`](q_mu_80_to_0k_audit_contract_spec.md) |
| Q-μ `80→0 K` audit run report | [`q_mu_80_to_0k_audit_run_report.md`](q_mu_80_to_0k_audit_run_report.md) |
| Q-μ `80→0 K` audit follow-up note | [`q_mu_80_to_0k_audit_followup_note.md`](q_mu_80_to_0k_audit_followup_note.md) |
| Q-μ sinc / FP audit auxiliary project | [`q_mu_sinc_fp_audit/README.md`](q_mu_sinc_fp_audit/README.md) |
| Kim–Moriya verdict, Stage 0–5 Exit | [`../00_design_plan.md`](../00_design_plan.md) |
| Stage 0 card §1 | [`../02_stage0_spec_card.md`](../02_stage0_spec_card.md) |
| Existing engine Phase 1 (two-component plasma) | [`../../README.md`](../../README.md) |

Path: these port documents live at `docs/spin_polarization/phase1_port/`. Stage 0–5 design documents sit in the same parent directory `docs/spin_polarization/`. The figure-output directory `output/spin-polarization/` is a separate path.

---

## 1. Summary

The reference physics baseline is **Spin-Polarized Fe Jellium**: majority/minority spin channels, mass ratio \(M_{\mathrm{Fe}}/m_e \approx 1.0\times 10^5\).

Facts confirmed in the current tree:

- Lindhard anchor `ddcc132`. 25 registered CTest cases. The production ion mass ratio is the proton value `1836.15267343`.
- Spin Stages 0–5 sit **above** `evaluate_lindhard`. The kernel signature is locked.
- `DX=C` lives in `Berezinian.hpp` / `LinalgUtils.hpp`. LDLT failure falls back to LU, with an `iη` shield.
- Keldysh checkpoint `b6a6be91` is read-only. `TriadSpan` / `HedinKernelView` / `KbeBoundary` / `UnpackedFP256` are absent from both source trees.
- Dual-Res seal `a72071c7…8f3b6`, mode `0o444`, mtime `2026-11-18 23:03:58 KST`.
- `lindhard_jellium_dual_used=0`. `dualres_reads=0`. `src/quarkyon/` is absent.
- `MosaiQ-Lindhard` and `MosaiQ-Keldysh` are strictly separate projects. Cross-project invocation is limited to explicit external calls and contracts.
- In `MosaiQ-Keldysh`, Dual-Res denotes separate k-mesh resolution across all-electron **core**, **core-valence**, and **valence** electronic states. A two-fermion jellium model in `MosaiQ-Lindhard` is not Dual-Res and is not a substitute for that k-mesh separation.

What the port will add (only after an implementation directive):

- `TriadSpan{R,A,K}` and `HedinKernelView` (`P/W/Γ/Σ`) on majority/minority/transverse/charge channels.
- `KbeBoundary`: production uses `SteadyQOmega`. `TwoTimeContour` is a type only; stepper calls are forbidden.
- Stages `P → W → Γ → Σ → CS → WT → G → [D] → Mix`.
- `DX=C` contract retained. Exclude `(I−K)^{-1}` · `log-det` · SDet claims.
- Convergence labels kept apart: `α=0.35` SK Hedin baseline vs `α=1.0` Outer/Parquet smoke (`r_schur ~ 1e-15`). Smoke results are not promoted to Physics SC.
- KK production default FP64. Ladder audits use binary128/256. Auto-promote is blocked.

Out of scope for the port: Keldysh edits, Dual-Res consumption, treating two-fermion jellium as Dual-Res, 676 Device Outer port, `src/quarkyon/`, Wigner–Moyal time axis, `norb==8` lock, widening `evaluate_lindhard`, filling `chi_spin_retarded`. Cross-project calls stay on explicit external boundaries.

---

## 2. Eight implementation steps

Each step opens only after the previous gate closes. Step passage is not a PHYSICS / SC promotion. Milestone detail is in [`roadmap.md`](roadmap.md).

| Step | Name | Deliverable | Closing gate |
|------|------|-------------|--------------|
| **S1** | Branch · governance | `feat/lindhard-phase1-port` @ `ddcc132`. Lock constants from [`governance_lock.md`](governance_lock.md) | Dual-Res sha/mode/mtime unchanged. Keldysh working tree unchanged. `dual_used=0` |
| **S2** | Guards · label firewall | `Phase1Guards.hpp`, `ConvergenceStamp`. No setter for `physics_sc_claimed` | `Phase1LabelFirewall`: an `α=1.0` smoke cannot raise an SC label |
| **S3** | Types · Fe state | `TriadSpan`, `HedinKernelView`, `KbeBoundary`, `FeJelliumState`, channel map | `norb==8` construction rejected. `TwoTimeContour` stepper rejected. `fermi_wavevector_from_rs` must not be used as `k_{Fσ}` |
| **S4** | `DX=C` fallback | LDLT→LU, `η` shield, residual logged separately | `Phase1DxEqCFallback`: analytic fixture, LDLT failure→LU, singular `D`+`η`, Langreth `X^K` |
| **S5** | `λ=0` restoration | Interaction OFF: `W=0`, `Σ=0`, `G=G₀` | Stage 1/2 `g_s` and longitudinal gates held. Fail if the Fe mass is the hydrogen value `1836` |
| **S6** | KK ladder | FP64 production match. Explicit-rung audit. Schema v1 logs | [`kk_precision_ladder.md`](kk_precision_ladder.md). Fail on auto-promote. `ω≈μ` pre-block is in [`open_questions.md`](open_questions.md) |
| **S7** | SK Hedin baseline | `α=0.35`, CS stub, WT diagnostic only, Migdal `K_ep=0` | Label `HEDIN_SK_BASELINE`. Mix residual and `r_schur` are not merged into one number |
| **S8** | Parquet smoke | Continuum `s/t/u`, `α=1.0`, `r_schur` recorded | Label `SMOKE_OUTER_PARQUET`. Even if `r_schur~1e-15`, `physics_sc_claimed=0`. Existing 25 CTest cases retained |

After S8, `PHYSICS_SC` remains false. Promotion rules are in [`roadmap.md`](roadmap.md) §7.

---

## 3. Reading order

1. [`governance_lock.md`](governance_lock.md) — what must not be touched
2. [`grok_port_report.md`](grok_port_report.md) — the five-axis original report
3. [`roadmap.md`](roadmap.md) — M0–M4 and gates
4. [`kk_precision_ladder.md`](kk_precision_ladder.md) — precision convention
5. [`open_questions.md`](open_questions.md) — AUTH tickets and the low-T `ω≈μ` memo
6. [`m1_ctest_gates_record.md`](m1_ctest_gates_record.md) — M1 CTest 25/25 OFF, 29/29 ON, and `λ=0` restoration. `physics_sc_claimed=false`
7. [`q_mu_preblock_record.md`](q_mu_preblock_record.md) — measured Q-μ1–Q-μ7 pre-block and the M2 `fp_slope_128_256` audit. `physics_sc_claimed=false`
8. [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md) — M3 Hedin / Parquet continuum smokes. `physics_sc_claimed=false`
9. [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md) — T1 external contract packet draft. `DRAFT_AWAITING_AUTH`. AUTH-K1 / AUTH-K3 / AUTH-K11 OPEN. `physics_sc_claimed=false`
10. [`t1_jsonl_manifest_v1_validation_note.md`](t1_jsonl_manifest_v1_validation_note.md) — T1 `jsonl_manifest_v1` dry validation. 62/62 PASS. AUTH-K11 OPEN. `physics_sc_claimed=false`
11. [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) — T2 spin/channel ownership audit. AUTH-K4 / AUTH-K5 / AUTH-K7 OPEN. `physics_sc_claimed=false`
12. [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md) — T2 spin-channel contract draft. `DRAFT_AWAITING_AUTH`. AUTH-K4 / AUTH-K5 / AUTH-K7 OPEN. `physics_sc_claimed=false`
13. [`remaining_gates_and_preimpl_checklist.md`](remaining_gates_and_preimpl_checklist.md) — Remaining OPEN gates AUTH-K6 / K8 / K9 / K10 / K12 and the S1–S8 pre-implementation lock checklist. `physics_sc_claimed=false`
14. [`s5_s8_regression_smoke_note.md`](s5_s8_regression_smoke_note.md) — S5–S8 regression smoke verification. OFF 25/25, ON 31/31. `physics_sc_claimed=false`
15. [`remaining_open_questions_ledger.md`](remaining_open_questions_ledger.md) — Remaining OPEN AUTH-K1–AUTH-K12, Q-μ pre-block status, and §3 Q items. `physics_sc_claimed=false`
16. [`t3_hold_non_approval_packet.md`](t3_hold_non_approval_packet.md) — T3 hold / non-approval packet. AUTH-K2 / K6 / K8 / K9 / K10 / K12 HELD, NON-APPROVED, OPEN. `physics_sc_claimed=false`
17. [`kim_moriya_comparison_spec.md`](kim_moriya_comparison_spec.md) — Pre-implementation Kim–Moriya comparison specification. Not a comparison result. `physics_sc_claimed=false`
18. [`input_and_residual_criteria.md`](input_and_residual_criteria.md) — Input and residual criteria. Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1 OPEN. Residuals unmerged. `physics_sc_claimed=false`
19. [`t1_boundary_approval_request.md`](t1_boundary_approval_request.md) — T1 boundary approval request for AUTH-K1 and AUTH-K11 only. `REQUEST_AWAITING_USER_APPROVAL`. AUTH-K1 / AUTH-K11 OPEN. `physics_sc_claimed=false`
20. [`t1_boundary_approval_record.md`](t1_boundary_approval_record.md) — T1 boundary approval record for AUTH-K1 and AUTH-K11 only. `USER_APPROVED_PENDING_CLOSE_EVIDENCE`. AUTH-K1 / AUTH-K11 OPEN. `physics_sc_claimed=false`
21. [`t1_verification_and_recheck_procedure.md`](t1_verification_and_recheck_procedure.md) — T1 schema / manifest verification log and post-exchange re-check procedure. `PROCEDURE_SPECIFIED`. AUTH-K1 / AUTH-K11 OPEN. Does not auto-close. `physics_sc_claimed=false`
22. [`t1_manifest_verification_log.md`](t1_manifest_verification_log.md) — T1 `jsonl_manifest_v1` verification log and post-exchange re-check. Artifact [`t1_jsonl_manifest_v1.jsonl`](t1_jsonl_manifest_v1.jsonl). PASS, exit `0`. AUTH-K1 / AUTH-K11 OPEN. Not auto-closed. `physics_sc_claimed=false`
23. [`t1_boundary_close_record.md`](t1_boundary_close_record.md) — Explicit user close of AUTH-K1 and AUTH-K11 only, within approved boundary scope. AUTH-K3 / T2 / T3 remain unclosed. `physics_sc_claimed=false`
24. [`t1_k3_ingest_review_request.md`](t1_k3_ingest_review_request.md) — Separate AUTH-K3 ingest review request. `REVIEW_AWAITING_DECISION`. AUTH-K3 OPEN and unapproved. AUTH-K1 / AUTH-K11 close does not open AUTH-K3. `physics_sc_claimed=false`
25. [`t1_k3_ingest_deferral_record.md`](t1_k3_ingest_deferral_record.md) — AUTH-K3 deferred out of current scope. Keldysh slot linkage removed from current scope. AUTH-K3 OPEN and unapproved. `physics_sc_claimed=false`
26. [`kim_moriya_comparison_procedure.md`](kim_moriya_comparison_procedure.md) — Non-executing Kim–Moriya comparison procedure. `PROCEDURE_SPECIFIED`. Not a comparison result. `physics_sc_claimed=false`
27. [`kim_moriya_gate_audit_record.md`](kim_moriya_gate_audit_record.md) — Non-running sequential Kim–Moriya Gate 1–5 audit. `AUDIT_RECORDED`. Not a comparison result. `physics_sc_claimed=false`
28. [`kim_moriya_comparison_run_protocol.md`](kim_moriya_comparison_run_protocol.md) — Pre-execution Kim–Moriya comparison run protocol. `PROTOCOL_SPECIFIED`. No run executed. `plausibility_only`. `physics_sc_claimed=false`
29. [`kim_moriya_scr_control_grid_spec.md`](kim_moriya_scr_control_grid_spec.md) — Draft SCR control grid for `KM-COMPARISON-RUN-PROTOCOL-001`. Candidate `q_c` / `ω_c` / `|ζ|`. Smoke seeds remain `outside SCR control`. `plausibility_only`. `physics_sc_claimed=false`
30. [`kim_moriya_execution_profile.md`](kim_moriya_execution_profile.md) — No-new-smoke execution profile for `KM-COMPARISON-RUN-PROTOCOL-001` and `KM-SCR-CONTROL-GRID-SPEC-001`. `PROFILE_SPECIFIED`. No run executed. Smoke seeds and S5–S8 records remain `outside SCR control`. Gate 1–5 not waived. `plausibility_only`. `physics_sc_claimed=false`
31. [`kim_moriya_comparison_run_report.md`](kim_moriya_comparison_run_report.md) — Separately directed `plausibility_only` Kim–Moriya comparison evaluation. `RUN_RECORDED`. `no_new_smoke`. Smoke seeds and S5–S8 records remain `outside SCR control`. Not Kim–Moriya agreement. Not Moriya SCR closure. `physics_sc_claimed=false`
32. [`kim_moriya_in_grid_sample_review.md`](kim_moriya_in_grid_sample_review.md) — Separate in-grid sample review packet. `IN_GRID_REVIEW_APPROVED_FOR_SCOPE_ONLY`. No comparison numbers fabricated. No new smoke. Remaining in-grid samples unrun. Smoke seeds remain `outside SCR control`. `plausibility_only`. `physics_sc_claimed=false`
33. [`kim_moriya_in_grid_evaluation_plan.md`](kim_moriya_in_grid_evaluation_plan.md) — Next-step in-grid evaluation plan. `EVAL_PLAN_SPECIFIED`. No in-grid numbers executed or fabricated. Smoke seeds remain `outside SCR control`. `plausibility_only`. `physics_sc_claimed=false`
34. [`kim_moriya_in_grid_samples.md`](kim_moriya_in_grid_samples.md) — Coordinate-only in-grid sample extract. `IN_GRID_SAMPLES_EXTRACTED_COORDINATES_ONLY`. No physics outputs. No residuals fabricated. Smoke seeds remain `outside SCR control`. `plausibility_only`. `physics_sc_claimed=false`
35. [`kim_moriya_in_grid_numeric_run_report.md`](kim_moriya_in_grid_numeric_run_report.md) — Numeric evaluation of the seven extracted in-grid coordinates. `NUMERIC_RUN_RECORDED`. `plausibility_only`. Residuals unmerged. Smoke seeds remain `outside SCR control`. `physics_sc_claimed=false`
36. [`kim_moriya_in_grid_physics_interpretation.md`](kim_moriya_in_grid_physics_interpretation.md) — Physical interpretation of the in-grid numeric run. `INTERPRETATION_RECORDED`. `plausibility_only`. Unscaled kernel outputs. Not Kim–Moriya agreement. Not Moriya SCR closure. `physics_sc_claimed=false`
37. [`non_physics_governance_closure_review.md`](non_physics_governance_closure_review.md) — Non-physics governance closure review. `GOVERNANCE_CLOSURE_REVIEW_RECORDED`. AUTH-K1 / AUTH-K11 closed T1 scope. AUTH-K3 deferred. T2 OPEN. T3 HELD. Physics Q-items remain OPEN. `plausibility_only`. `physics_sc_claimed=false`
38. [`kim_moriya_intersection_control_grid_convention.md`](kim_moriya_intersection_control_grid_convention.md) — Intersection SCR control-window convention. `CONVENTION_SPECIFIED`. Both species-local coordinates required. Minority remapped exits `IG-EDGE-Q` / `IG-EDGE-W` / `IG-CORNER` remain `outside SCR control`. `plausibility_only`. `physics_sc_claimed=false`
39. [`q_wt1_diagnostic_boundary_review.md`](q_wt1_diagnostic_boundary_review.md) — Q-WT1 Ward–Takahashi diagnostic boundary review. `Q_WT1_REVIEW_OPEN`. `q=0` reject, `q_floor`, and intersection labels are not Goldstone or WT closure. Q-WT1 remains OPEN. `plausibility_only`. `physics_sc_claimed=false`
40. [`q_fe1_fe3_seed_boundary_review.md`](q_fe1_fe3_seed_boundary_review.md) — Q-Fe1–Q-Fe3 polarization, mass-source, and density-seed boundary review. `Q_FE1_FE3_REVIEW_OPEN`. Q-Fe1, Q-Fe2, and Q-Fe3 remain OPEN. `plausibility_only`. `physics_sc_claimed=false`
41. [`q_n1_continuum_parquet_boundary_review.md`](q_n1_continuum_parquet_boundary_review.md) — Q-N1 continuum Parquet definition boundary review. `Q_N1_REVIEW_OPEN`. S8 algebraic residuals are not a definition close. Q-N1 remains OPEN. `plausibility_only`. `physics_sc_claimed=false`
42. [`q_ep1_migdal_dual_omega_boundary_review.md`](q_ep1_migdal_dual_omega_boundary_review.md) — Q-EP1 Migdal and dual-omega scale boundary review. `Q_EP1_REVIEW_OPEN`. `K_ep=0`. Dual-ω recorded only. Q-EP1 remains OPEN. `plausibility_only`. `physics_sc_claimed=false`
43. [`q_mu_full_low_t_ladder_boundary_review.md`](q_mu_full_low_t_ladder_boundary_review.md) — Q-μ full low-T ladder boundary review. `Q_MU_LADDER_REVIEW_HOLD`. Pre-block and `T=0` numeric run are not a full ladder pass. `plausibility_only`. `physics_sc_claimed=false`
44. [`auth_k3_rescope_review.md`](auth_k3_rescope_review.md) — AUTH-K3 re-scope review and boundary check. `AUTH_K3_REVIEW_DEFERRED`. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Not ingest. Not AUTH re-scope. `plausibility_only`. `physics_sc_claimed=false`
45. [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md) — Q-Fe2 then Q-Fe3 mass-source and density-seed confirmation. `Q_FE2_FE3_SEED_CONFIRMED_DOC_ONLY`. Mass source first, then Hodge `r_s=2.1169` density seed. Q-Fe1 remains OPEN. `plausibility_only`. `physics_sc_claimed=false`
46. [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md) — Q-Fe1 polarization, exchange-splitting, and occupancy input convention. `Q_FE1_INPUT_CONVENTION_DOC_ONLY`. `ζ`, `Δ`, and occupancy remain caller inputs. Smoke seeds are not measured Fe moments. `plausibility_only`. `physics_sc_claimed=false`
47. [`q_wt1_ward_takahashi_design_review.md`](q_wt1_ward_takahashi_design_review.md) — Q-WT1 continuum Ward–Takahashi `q→0` limit and `q_floor` design review. `Q_WT1_DESIGN_REVIEW_OPEN`. Q-WT1 remains OPEN. WT projection stays off. `plausibility_only`. `physics_sc_claimed=false`
48. [`q_n1_continuum_parquet_design_review.md`](q_n1_continuum_parquet_design_review.md) — Q-N1 continuum Parquet `s/t/u` jellium-bubble design review. `Q_N1_DESIGN_REVIEW_OPEN`. Q-N1 remains OPEN. Algebraic residuals are not a definition close. `plausibility_only`. `physics_sc_claimed=false`
49. [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md) — Q-EP1 Migdal window and dual-omega scale design review. `Q_EP1_DESIGN_REVIEW_OPEN`. Q-EP1 remains OPEN. `K_ep=0`. Dual-ω recorded only. `plausibility_only`. `physics_sc_claimed=false`
50. [`q_mu_full_low_t_ladder_audit_design_review.md`](q_mu_full_low_t_ladder_audit_design_review.md) — Q-μ full `80→0 K` low-T ladder audit and design review. `Q_MU_LADDER_AUDIT_DESIGN_HOLD`. Pre-block, `T=0` numeric run, and S6 CTest are not a full ladder pass. `plausibility_only`. `physics_sc_claimed=false`
51. [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md) — AUTH-K7 spin-degeneracy / `g_s` policy review. `AUTH_K7_REVIEW_OPEN`. First T2 sequential gate. AUTH-K7 remains OPEN and unapproved. Spin blocks do not reapply `×2`. `plausibility_only`. `physics_sc_claimed=false`
52. [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md) — AUTH-K4 `chi_spin_retarded` spin-channel ownership review. `AUTH_K4_REVIEW_OPEN`. Second T2 sequential gate. AUTH-K4 remains OPEN and unapproved. Jellium SCR / Hedin fill and Q-Fe1 smoke-seed reuse stay forbidden. `plausibility_only`. `physics_sc_claimed=false`
53. [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md) — AUTH-K5 `spin_polarized=1` and KBE `n_spin=1` ownership / enablement review. `AUTH_K5_REVIEW_OPEN`. Third and final T2 sequential gate. AUTH-K5 remains OPEN and unapproved. `spin_polarized=0` stays held. Q-Fe1 `ζ` / `Δ` / occupancy stay separate. `plausibility_only`. `physics_sc_claimed=false`
54. [`t3_hold_freeze_confirmation.md`](t3_hold_freeze_confirmation.md) — T3 `HELD` / `NON-APPROVED` freeze confirmation. `T3_HELD_NON_APPROVED_FREEZE`. AUTH-K2 / K6 / K8 / K9 / K10 / K12 remain `HELD` / `NON-APPROVED` / `OPEN`. Final unpushed audit-chain summary. `plausibility_only`. `physics_sc_claimed=false`
55. [`auth_k3_recheck_review.md`](auth_k3_recheck_review.md) — AUTH-K3 post-freeze re-check review. `AUTH_K3_RECHECK_DEFERRED`. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest. `plausibility_only`. `physics_sc_claimed=false`
56. [`m4_freeze_record.md`](m4_freeze_record.md) — M4 freeze confirmation after the public-branch hygiene audit. `M4_FREEZE_RECORDED`. S5–S8 records remain engineering holdings. Not M4 closure by themselves. Not PHYSICS / SC. `plausibility_only`. `physics_sc_claimed=false`
57. [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md) — Q-μ `80→0 K` precision / path audit scope review after the M4 freeze. `Q_MU_80_TO_0K_SCOPE_REVIEW_HOLD`. Unexecuted audit. Mandatory pre-run controls named. Q-μ remains HOLD. `allow_promote=0`. `plausibility_only`. `physics_sc_claimed=false`
58. [`t2_hold_decision_note.md`](t2_hold_decision_note.md) — T2 hold decision note after the sequential T2 reviews and the `80→0` K audit scope review. `T2_REMAINS_OPEN_UNAPPROVED`. AUTH-K7 / AUTH-K4 / AUTH-K5 remain OPEN and unapproved. `plausibility_only`. `physics_sc_claimed=false`
59. [`auth_k3_deferral_preconditions_note.md`](auth_k3_deferral_preconditions_note.md) — AUTH-K3 deferral preconditions note after the T2 hold decision. `AUTH_K3_DEFERRED_OUT_OF_SCOPE_HOLD`. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest. `plausibility_only`. `physics_sc_claimed=false`
60. [`t3_physics_preconditions_hold_note.md`](t3_physics_preconditions_hold_note.md) — T3 unmet physics-preconditions hold note after the AUTH-K3 deferral preconditions note. `T3_PHYSICS_PRECONDITIONS_UNMET_HOLD`. AUTH-K2 / K6 / K8 / K9 / K10 / K12 remain `HELD` / `NON-APPROVED` / `OPEN`. Q-μ HOLD, Q-WT1 / Q-N1 / Q-EP1 OPEN. `plausibility_only`. `physics_sc_claimed=false`
61. [`q_wt1_n1_ep1_verification_spec.md`](q_wt1_n1_ep1_verification_spec.md) — Q-WT1 / Q-N1 / Q-EP1 verification spec draft. `Q_WT1_N1_EP1_DOC_SPEC_DRAFT`. Pre-closure pass criteria only. Does not close Q-WT1 / Q-N1 / Q-EP1, lift T3 or Q-μ HOLD, authorize `physics_sc_claimed=true`, execute checks, or push. `plausibility_only`. `physics_sc_claimed=false`
62. [`q_mu_80_to_0k_pre_audit_checklist.md`](q_mu_80_to_0k_pre_audit_checklist.md) — Q-μ `80→0 K` pre-audit checklist. `Q_MU_80_TO_0K_PRE_AUDIT_CHECKLIST`. Mandatory inputs, logs, and prohibitions before any audit execution. Does not execute the `80→0` K audit, lift Q-μ HOLD, change `allow_promote=0`, lift T2 / T3 or AUTH-K3, or raise `physics_sc_claimed`. `plausibility_only`. `physics_sc_claimed=false`
63. [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md) — T2 standalone review criteria note. `T2_STANDALONE_REVIEW_CRITERIA`. AUTH-K7 → AUTH-K4 → AUTH-K5 remain OPEN and unapproved. Standalone review without Keldysh integration. Does not close AUTH-K7 / K4 / K5, lift T3 or Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, authorize `physics_sc_claimed=true`, or push. `plausibility_only`. `physics_sc_claimed=false`
64. [`cs_rg_three_sector_flow_schema.md`](cs_rg_three_sector_flow_schema.md) — CS-RG three-sector RG flow schema. `CS_RG_THREE_SECTOR_FLOW_SCHEMA`. Schema-level `∂_ℓ Γ_ee` / `∂_ℓ Γ_e-ph` / `∂_ℓ Γ_ph-ph` only. Does not execute CS-RG flow, lift Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, lift AUTH-K3 / T2 / T3, authorize `physics_sc_claimed=true`, or push. `plausibility_only`. `physics_sc_claimed=false`
65. [`k_ep_zero_regression_verification_note.md`](k_ep_zero_regression_verification_note.md) — `K_ep=0` regression verification note. `K_EP_ZERO_REGRESSION_VERIFICATION_NOTE`. Anchored to the CS-RG three-sector schema. Does not execute flow or CTest, lift Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, lift AUTH-K3 / T2 / T3, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`
66. [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) — AUTH-K7 standalone decision note. `AUTH_K7_STANDALONE_DECISION`. Holds Stage 1 `g_s` ownership. Does not close live AUTH-K7, open AUTH-K4 / AUTH-K5, close T2, lift AUTH-K3 / T3 / Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`
67. [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) — AUTH-K4 standalone decision note. `AUTH_K4_STANDALONE_DECISION`. Holds `chi_spin_retarded` ownership and fill prohibition after AUTH-K7. Does not close live AUTH-K4 or AUTH-K7, open AUTH-K5, close T2, lift AUTH-K3 / T3 / Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`
68. [`auth_k5_standalone_decision_note.md`](auth_k5_standalone_decision_note.md) — AUTH-K5 standalone decision note. `AUTH_K5_STANDALONE_DECISION`. Holds `spin_polarized{0}` and KBE `n_spin` ownership after AUTH-K7 and AUTH-K4. Does not close live AUTH-K5, AUTH-K4, or AUTH-K7, close T2, lift AUTH-K3 / T3 / Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, open `spin_polarized=1` or KBE `n_spin=1`, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`
69. [`q_n1_continuum_parquet_scope_note.md`](q_n1_continuum_parquet_scope_note.md) — Q-N1 continuum Parquet scope note. `Q_N1_CONTINUUM_PARQUET_SCOPE`. Continuum Parquet `s/t/u` definitions remain unsettled. `∂_ℓ Γ_ee` stays on `tree_level_stub`. Does not close Q-N1, lift T2 / AUTH-K3 / T3 / Q-μ HOLD, close Q-WT1 / Q-EP1, merge residuals, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`
70. [`q_wt1_ward_takahashi_scope_note.md`](q_wt1_ward_takahashi_scope_note.md) — Q-WT1 Ward–Takahashi scope note. `Q_WT1_WARD_TAKAHASHI_SCOPE`. `q_zero_reject_first=true`. `q_floor=1.0e-4`. WT projection off. Does not close Q-WT1 or Q-N1, treat reject / floor / intersection labels as continuum `q→0` or WT closure, lift T2 / AUTH-K3 / T3 / Q-μ HOLD, close Q-EP1, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`
71. [`q_ep1_migdal_dual_omega_scope_note.md`](q_ep1_migdal_dual_omega_scope_note.md) — Q-EP1 Migdal and dual-omega scope note. `Q_EP1_MIGDAL_DUAL_OMEGA_SCOPE`. `K_ep=0`. Dual-ω recorded only. Electron Migdal and ion/phonon windows stay unmixed. Does not close Q-EP1, Q-WT1, or Q-N1, mix production mass with Fe mass, lift T2 / AUTH-K3 / T3 / Q-μ HOLD, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`
72. [`q_mu_80_to_0k_audit_contract_spec.md`](q_mu_80_to_0k_audit_contract_spec.md) — Q-μ `80→0 K` audit-execution contract and report spec. `Q_MU_80_TO_0K_AUDIT_CONTRACT_SPEC`. Unexecuted. Names input ordering, precision-rung metadata, fail-closed stops, and a later report schema. Does not execute the audit, lift Q-μ HOLD, close Q-N1 / Q-WT1 / Q-EP1, lift T2 / AUTH-K3 / T3, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`
73. [`q_mu_80_to_0k_audit_run_report.md`](q_mu_80_to_0k_audit_run_report.md) — Q-μ `80→0 K` audit run report. `Q_MU_80_TO_0K_AUDIT_RUN_REPORT`. Existing runner exit `0`, 63 rows, no contract §3 stop observed. Contract conformance is partial. `mono_hold=0` on the `ion_fe` 0 K rows, and the electron rows carry no thermal response. Does not lift Q-μ HOLD, close Q-N1 / Q-WT1 / Q-EP1, lift T2 / AUTH-K3 / T3, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`
74. [`q_mu_80_to_0k_audit_followup_note.md`](q_mu_80_to_0k_audit_followup_note.md) — Q-μ `80→0 K` audit follow-up note. `Q_MU_80_TO_0K_AUDIT_FOLLOWUP_NOTE`. Runner metadata, pre-evaluation input gate, open `mono_hold=0` policy, and quadrature sensitivity. The ion reversal is a fixed-`γ` continuum feature. Surviving electron nodes do not give an accurate thermal shift. Does not lift Q-μ HOLD, close Q-N1 / Q-WT1 / Q-EP1, lift T2 / AUTH-K3 / T3, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`
75. [`q_mu_sinc_fp_audit/README.md`](q_mu_sinc_fp_audit/README.md) — Q-μ sinc / FP audit auxiliary project. `Q_MU_SINC_FP_AUDIT_AUX`. Five-stage `T_min` protocol and sinc / FP verification plan. Stage 1 executed ([run note](q_mu_sinc_fp_audit/stage1_run_note.md)), and one v5 trend-gate run executed on another sample ([run note](q_mu_sinc_fp_audit/v5_trend_gate_run_note.md)), with all three species `"not_established"` in both. High-temperature electron probe executed ([note](q_mu_sinc_fp_audit/high_t_electron_probe_note.md)), also without a floor. Stage 2 executed under v5 with a fixed-density comparison ([run note](q_mu_sinc_fp_audit/stage2_run_note.md)), again `"not_established"` for all three. One ion run executed under v6 on a new sample ([run note](q_mu_sinc_fp_audit/v6_ion_run_note.md)), also without a floor. Stage 3 closed as an audit deliverable from existing logs ([closure note](q_mu_sinc_fp_audit/stage3_closure_note.md)), with the non-promoting outcome `reversal_from_gamma_unity_holding`. Stage 4 executed at the `τ=0.02` switch ([run note](q_mu_sinc_fp_audit/stage4_run_note.md)), with result `unresolved`, then re-checked at finer steps ([note](q_mu_sinc_fp_audit/stage4_recheck_note.md)), with result `discretization`. The jump was put on `HOLD`. Stage 5 executed on a new sample ([run note](q_mu_sinc_fp_audit/stage5_run_note.md)), with all three rungs `consistent` and `"not_established"` for all three species. All five stages are summarized in one place ([summary](q_mu_sinc_fp_audit/five_stage_summary_note.md)). A production quadrature review was scoped ([scope note](q_mu_sinc_fp_audit/production_quadrature_review_scope_note.md)), and by user ruling production `Re χ` at `τ>0` then moved to F-full ([transition note](q_mu_sinc_fp_audit/f_full_production_transition_note.md)). The `τ=0.02` jump is gone from production and remains only in the frozen legacy grid. Tolerances for future runs are locked in `tolerance_draft_v6.md`, whose ion floor labels are coded as audit-only diagnostics ([note](q_mu_sinc_fp_audit/v6_floor_labels_note.md)). Stage 1 was judged under v4, the v6 ion run under v6, and the runs between them under v5. Stage 5 used the v6 limits. Q-μ remains HOLD. Does not establish `T_min`, lift Q-μ HOLD, close Q-N1 / Q-WT1 / Q-EP1, lift T2 / AUTH-K3 / T3, raise `physics_sc_claimed`, or push. `plausibility_only`. `physics_sc_claimed=false`

Stage 0 card §1, the Stage 1 `g_s` table, and Stage 2–5 Exit are cited only from the existing `docs/spin_polarization/` notes. This port does not rewrite those sections.

---

## 4. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`. Sealed Dual-Res artifacts stay read-only audit anchors.
- Two-fermion jellium is not Dual-Res and does not replace or supersede all-electron core / core-valence / valence k-mesh separation.
- `MosaiQ-Lindhard` and `MosaiQ-Keldysh` remain strictly separate. Cross-project invocation is limited to explicit external calls and contracts.
- No 676 Outer port. No `quarkyon`. No Wigner–Moyal. No `norb==8`.
- No edits to Keldysh files, history, baselines, or the sealed Dual-Res artifact.
- This document set alone does not open `src/` / `tests/` / CMake.
- The T1 packet is a draft. It does not issue AUTH-K1, AUTH-K3, or AUTH-K11.
- The T1 `jsonl_manifest_v1` dry validation is not a live AUTH-K11 exchange.
- The T2 note is a read-only audit. It does not close AUTH-K4, AUTH-K5, or AUTH-K7, and it does not authorize `src/` or `tests/` edits.
- The T2 contract draft is not a live Keldysh ingest and does not close AUTH-K4, AUTH-K5, or AUTH-K7.
- The remaining-gates checklist does not close AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, or AUTH-K12, and it does not authorize S1–S8 code work or SC closure.
- The S5–S8 regression smoke note is an engineering re-run record. It does not promote those smokes to PHYSICS / SC and does not close AUTH-K1–AUTH-K12.
- The remaining open questions ledger consolidates OPEN items. It does not close AUTH-K1–AUTH-K12, Q-μ as a full ladder pass, or §3 Q items.
- The T3 packet holds AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, and AUTH-K12 as NON-APPROVED. It does not close those tickets or AUTH-K1–AUTH-K12.
- The Kim–Moriya comparison spec is a pre-implementation map. It is not a comparison result, not Moriya SCR closure, and not AUTH close.
- The input and residual criteria note keeps named Q items OPEN and residuals unmerged. It is not SC and not a full low-T ladder pass.
- The T1 boundary approval request asks for later user approval of AUTH-K1 and AUTH-K11 only. It does not issue AUTH, ingest into Keldysh, or close AUTH-K1–AUTH-K12.
- The T1 boundary approval record captures explicit user approval of AUTH-K1 and AUTH-K11 only. It does not close those tickets, perform a live manifest exchange, ingest into Keldysh, or close AUTH-K1–AUTH-K12.
- The T1 verification and re-check procedure specifies remaining close evidence. It does not execute a live exchange, auto-close AUTH-K1 or AUTH-K11, or open AUTH-K3, T2, or T3.
- The T1 manifest verification log records a Lindhard-local `jsonl_manifest_v1` validation and post-exchange re-check. It does not auto-close AUTH-K1 or AUTH-K11, ingest into Keldysh, or open AUTH-K3, T2, or T3.
- The T1 boundary close record captures explicit user close of AUTH-K1 and AUTH-K11 only. It does not close AUTH-K3, T2, or T3, ingest into Keldysh, or claim PHYSICS / SC.
- The AUTH-K3 ingest review request asks for a later decision on AUTH-K3 only. It does not approve AUTH-K3, ingest into Keldysh, or open T2 or T3.
- The AUTH-K3 ingest deferral record removes MosaiQ-Keldysh slot linkage from current scope. AUTH-K3 remains OPEN and unapproved. AUTH-K1 / AUTH-K11 close does not authorize ingest.
- The Kim–Moriya comparison procedure is a non-executing audit map. It is not a comparison result, not Moriya SCR closure, and not AUTH close.
- The Kim–Moriya Gate 1–5 audit record walks existing specs and records only. It is not a comparison run, not Moriya SCR closure, and not AUTH close.
- The Kim–Moriya comparison run protocol specifies a future separately authorized run. It does not execute that run, claim Kim–Moriya agreement, or raise PHYSICS / SC.
- The Kim–Moriya SCR control grid spec is a draft candidate window. It does not execute a comparison, move smoke seeds inside SCR control, or claim Moriya SCR closure.
- The Kim–Moriya execution profile records a no-new-smoke policy. It does not execute a comparison, generate new smoke, waive Gate 1–5, relabel smoke seeds as SCR-controlled, or raise PHYSICS / SC.
- The Kim–Moriya comparison run report records a `plausibility_only` evaluation of existing records. It is not Kim–Moriya agreement, not Moriya SCR closure, and not PHYSICS / SC.
- The Kim–Moriya in-grid sample review approves review scope only. It does not fabricate comparison numbers, generate new smoke, evaluate remaining in-grid samples, relabel smoke seeds as SCR-controlled, or raise PHYSICS / SC.
- The Kim–Moriya in-grid evaluation plan specifies pre-run verification steps only. It does not execute or fabricate in-grid numbers, relabel smoke seeds as SCR-controlled, or raise PHYSICS / SC.
- The Kim–Moriya in-grid sample extract records coordinates only. It does not fabricate residuals, execute physics or CTest smokes, relabel smoke seeds as SCR-controlled, or raise PHYSICS / SC.
- The Kim–Moriya in-grid numeric run report records rational-unit Lindhard values at the extracted coordinates. It is not Kim–Moriya agreement, not Moriya SCR closure, and not PHYSICS / SC.
- The Kim–Moriya in-grid physics interpretation reads those unscaled kernel outputs. It is not Kim–Moriya agreement, not Moriya SCR closure, and not PHYSICS / SC.
- The non-physics governance closure review separates closed T1 scope, deferred AUTH-K3, and remaining T2 / T3 holds. It does not close AUTH tickets, physics Q-items, or PHYSICS / SC.
- The Kim–Moriya intersection SCR control-grid convention requires both species-local coordinates inside the adopted window. It does not relabel minority remapped exits or smoke seeds as SCR-controlled, close Q-Fe1 or Q-μ, or raise PHYSICS / SC.
- The Q-WT1 diagnostic boundary review records why `q=0` reject, `q_floor`, and intersection labels are not Goldstone or Ward–Takahashi closure. It does not close Q-WT1, other physics Q-items, or PHYSICS / SC.
- The Q-Fe1–Q-Fe3 seed boundary review keeps polarization, Fe mass source, and Hodge density seed as separate OPEN holdings. It does not close those tickets, other physics Q-items, or PHYSICS / SC.
- The Q-N1 continuum Parquet definition boundary review keeps S8 algebraic residuals distinct from the jellium-bubble definition ticket. It does not close Q-N1, other physics Q-items, or PHYSICS / SC.
- The Q-EP1 Migdal and dual-omega scale boundary review keeps `K_ep=0` and the recorded ion dual-ω scale distinct from Migdal or SC closure. It does not close Q-EP1, other physics Q-items, or PHYSICS / SC.
- The Q-μ full low-T ladder boundary review keeps the Q-μ1–Q-μ7 pre-block and the `T=0` numeric run distinct from a full ladder pass. It does not promote Q-μ, close other physics Q-items, or raise PHYSICS / SC.
- The AUTH-K3 re-scope review keeps AUTH-K3 OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE` after the T1 ledger sync. It does not approve, close, or re-scope AUTH-K3, ingest into Keldysh, open T2 or T3, close physics Q-items, promote Q-μ, or raise PHYSICS / SC.
- The Q-Fe2 then Q-Fe3 seed confirmation records the production / Phase 1 Fe mass single-source rule and the Hodge density seed in this document only. It does not edit the live Q ledger, close Q-Fe1, close Q-N1 / Q-WT1 / Q-EP1, promote Q-μ, or raise PHYSICS / SC.
- The Q-Fe1 polarization input convention records `ζ`, `Δ`, and occupancy as caller inputs in this document only. It does not edit the live Q ledger, plant measured Fe moments, close Q-N1 / Q-WT1 / Q-EP1, promote Q-μ, or raise PHYSICS / SC.
- The Q-WT1 Ward–Takahashi design review keeps Q-WT1 OPEN and WT projection off. It does not treat the Stage 0 `q=0` ban, `q_floor`, or `omega_near_mu_blocked` as the continuum `q→0` limit, close Q-N1 / Q-EP1, promote Q-μ, or raise PHYSICS / SC.
- The Q-N1 continuum Parquet design review keeps Q-N1 OPEN and names jellium-bubble definition prerequisites. It does not treat `SMOKE_OUTER_PARQUET` algebraic residuals as Parquet SC, open a 676 Outer port or `norb==8` lock, issue AUTH-K6, close Q-WT1 / Q-EP1, promote Q-μ, or raise PHYSICS / SC.
- The Q-EP1 Migdal dual-omega design review keeps Q-EP1 OPEN, `K_ep=0`, and dual-ω recorded only. It does not mix electron and ion ω windows, treat SCR labels or Q-μ overlap logs as the ion dual-ω window, close Q-WT1 / Q-N1, promote Q-μ, or raise PHYSICS / SC.
- The Q-μ full low-T ladder audit design review keeps the full `80→0 K` ladder on HOLD. It does not execute that audit, treat the pre-block, `T=0` numeric run, or S6 CTest as a full ladder pass, close Q-WT1 / Q-N1 / Q-EP1, or raise PHYSICS / SC.
- The AUTH-K7 spin-degeneracy review keeps AUTH-K7 OPEN and unapproved. It does not close AUTH-K7, reapply `spin_degeneracy=2` onto spin blocks, add `g_s` to `evaluate_lindhard`, open AUTH-K4 or AUTH-K5, ingest into Keldysh, close Q-WT1 / Q-N1 / Q-EP1, promote Q-μ, or raise PHYSICS / SC.
- The AUTH-K4 spin-channel ownership review keeps AUTH-K4 OPEN and unapproved after AUTH-K7. It does not close AUTH-K4, fill `chi_spin_retarded` with jellium SCR / Hedin or Q-Fe1 smoke seeds, open AUTH-K5, ingest into Keldysh, close Q-WT1 / Q-N1 / Q-EP1, promote Q-μ, or raise PHYSICS / SC.
- The AUTH-K5 spin-polarized enablement review keeps AUTH-K5 OPEN and unapproved after AUTH-K7 and AUTH-K4. It does not close AUTH-K5, open `spin_polarized=1` or KBE `n_spin=1`, treat Q-Fe1 `ζ` / `Δ` / occupancy as those flags, ingest into Keldysh, close Q-WT1 / Q-N1 / Q-EP1, promote Q-μ, or raise PHYSICS / SC.
- The T3 freeze confirmation keeps AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 `HELD` / `NON-APPROVED` / `OPEN`. It does not approve or close T3, close T2, merge residuals, fill `chi_spin_retarded`, read Dual-Res, edit Keldysh, raise PHYSICS / SC, or push this branch.
- The AUTH-K3 post-freeze re-check keeps AUTH-K3 OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE` after T2 reviews and the T3 freeze. It does not approve, close, or re-scope AUTH-K3, ingest into Keldysh, fill `chi_spin_retarded`, open `spin_polarized=1` or KBE `n_spin=1`, read Dual-Res, close T2, lift T3, close Q-WT1 / Q-N1 / Q-EP1, promote Q-μ, raise PHYSICS / SC, or push this branch.
- The M4 freeze record confirms the roadmap M4 non-promotion freeze at the audited public baseline. It does not treat S5–S8 regression smoke records as M4 closure, raise PHYSICS / SC, close remaining AUTH or Q-item tickets, merge residuals, read Dual-Res, edit Keldysh, or push this branch. Claim remains `plausibility_only`.
- The Q-μ `80→0 K` precision / path audit scope review names the unexecuted audit after the M4 freeze. It does not execute that audit, lift Q-μ HOLD, open AUTH-K3 / T2 / T3, treat the pre-block, `T=0` numeric run, S6 CTest, prior Q-μ reviews, or M4 freeze as a full ladder pass, merge residuals, or raise PHYSICS / SC. `allow_promote=0`. Claim remains `plausibility_only`.
- The T2 hold decision note keeps T2 OPEN and unapproved after the sequential T2 reviews and the `80→0` K audit scope review. It does not authorize T2 gates, promote T2 from the AUTH-K7 review, fill `chi_spin_retarded`, open `spin_polarized=1` or KBE `n_spin=1`, reapply `spin_degeneracy=2` onto spin blocks, open AUTH-K3, lift T3 or Q-μ HOLD, close Q-Fe1–Q-Fe3 / Q-WT1 / Q-N1 / Q-EP1, merge residuals, or raise PHYSICS / SC. Claim remains `plausibility_only`.
- The AUTH-K3 deferral preconditions note keeps AUTH-K3 OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE` after the T2 hold decision. It does not reopen AUTH-K3, authorize Keldysh ingest / writes / reverts / cleans, lift T2 or T3, fill `chi_spin_retarded`, open `spin_polarized=1` or KBE `n_spin=1`, read Dual-Res, close Q-WT1 / Q-N1 / Q-EP1, promote Q-μ, or raise PHYSICS / SC. Claim remains `plausibility_only`.
- The T3 unmet physics-preconditions hold note keeps AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 `HELD` / `NON-APPROVED` / `OPEN` after the AUTH-K3 deferral preconditions note. It does not lift T3 gates, authorize `physics_sc_claimed=true`, close Q-μ / Q-WT1 / Q-N1 / Q-EP1, execute or promote the `80→0` K audit, treat the pre-block / `T=0` runs / S6 CTest as full-ladder closure, ingest into Keldysh, read Dual-Res, or raise PHYSICS / SC. Claim remains `plausibility_only`.
- The Q-WT1 / Q-N1 / Q-EP1 verification spec draft names pre-closure pass criteria only. It does not close Q-WT1 / Q-N1 / Q-EP1, lift T3 or Q-μ HOLD, authorize `physics_sc_claimed=true`, execute verification, merge residuals, read Dual-Res, edit Keldysh, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The Q-μ `80→0 K` pre-audit checklist records mandatory inputs, logs, and prohibitions before any audit execution. It does not execute the `80→0` K audit, lift Q-μ HOLD, change `allow_promote=0`, lift T2 / T3 or AUTH-K3, treat the pre-block / `T=0` run / S6 CTest / prior reviews as a full-ladder pass, merge residuals, read Dual-Res, edit Keldysh, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The T2 standalone review criteria note records AUTH-K7 → AUTH-K4 → AUTH-K5 criteria without Keldysh integration. It does not close AUTH-K7 / AUTH-K4 / AUTH-K5, lift T3 or Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, authorize `physics_sc_claimed=true`, fill `chi_spin_retarded`, open `spin_polarized=1` or KBE `n_spin=1`, reapply `spin_degeneracy=2` onto spin blocks, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The CS-RG three-sector RG flow schema names `∂_ℓ Γ_ee` / `∂_ℓ Γ_e-ph` / `∂_ℓ Γ_ph-ph` at schema level only. It does not execute CS-RG flow, enable CS one-loop, mix electron Migdal and ion/phonon dual-ω windows, lift Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, lift AUTH-K3 / T2 / T3, authorize `physics_sc_claimed=true`, merge residuals, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The `K_ep=0` regression verification note records sector baselines and fail conditions against the CS-RG three-sector schema. It does not execute flow or CTest, lift Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, lift AUTH-K3 / T2 / T3, raise `physics_sc_claimed`, merge residuals, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The AUTH-K7 standalone decision note holds Stage 1 `g_s` ownership versus the production path. It does not close live AUTH-K7, open AUTH-K4 / AUTH-K5, close T2, lift AUTH-K3 / T3 / Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, reapply `spin_degeneracy=2` onto spin blocks, add `g_s` to `evaluate_lindhard`, fill `chi_spin_retarded`, open `spin_polarized=1` or KBE `n_spin=1`, raise `physics_sc_claimed`, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The AUTH-K4 standalone decision note holds `chi_spin_retarded` ownership and the fill prohibition after AUTH-K7. It does not close live AUTH-K4 or AUTH-K7, open AUTH-K5, close T2, lift AUTH-K3 / T3 / Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, fill `chi_spin_retarded`, reuse Q-Fe1 smoke seeds, open `spin_polarized=1` or KBE `n_spin=1`, raise `physics_sc_claimed`, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The AUTH-K5 standalone decision note holds `spin_polarized{0}` and KBE `n_spin` ownership after AUTH-K7 and AUTH-K4. It does not close live AUTH-K5, AUTH-K4, or AUTH-K7, close T2, lift AUTH-K3 / T3 / Q-μ HOLD, close Q-WT1 / Q-N1 / Q-EP1, open `spin_polarized=1` or KBE `n_spin=1`, treat Q-Fe1 `ζ` / `Δ` / occupancy as those flags, treat HDF5 metadata `n_spin{1}` as stepper `n_spin=1`, raise `physics_sc_claimed`, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The Q-N1 continuum Parquet scope note records that continuum Parquet `s/t/u` definitions remain unsettled and that `∂_ℓ Γ_ee` stays on `tree_level_stub`. It does not close Q-N1, treat `SMOKE_OUTER_PARQUET` or Hedin Mix residuals as a definition close, merge residuals, lift T2 / AUTH-K3 / T3 / Q-μ HOLD, close Q-WT1 / Q-EP1, raise `physics_sc_claimed`, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The Q-WT1 Ward–Takahashi scope note holds `q_zero_reject_first=true`, Stage 0 `q_floor=1.0e-4`, and WT projection off. It does not close Q-WT1 or Q-N1, treat `q=0` rejection / `q_floor` / intersection labels as continuum `q→0`, Goldstone, or Ward–Takahashi closure, lift T2 / AUTH-K3 / T3 / Q-μ HOLD, close Q-EP1, raise `physics_sc_claimed`, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The Q-EP1 Migdal and dual-omega scope note holds `K_ep=0`, `Γ_ep=g`, and dual-ω recorded only. It does not close Q-EP1, Q-WT1, or Q-N1, mix electron Migdal and ion/phonon dual-ω windows, mix production mass with Fe mass, treat `K_ep=0` or recorded dual-ω as Migdal closure or SC, lift T2 / AUTH-K3 / T3 / Q-μ HOLD, raise `physics_sc_claimed`, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The Q-μ `80→0 K` audit contract spec names unexecuted input ordering, precision-rung metadata, fail-closed stops, and a later report schema. It does not execute the audit, lift Q-μ HOLD, close Q-N1 / Q-WT1 / Q-EP1, lift T2 / AUTH-K3 / T3, raise `physics_sc_claimed`, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The Q-μ `80→0 K` audit run report records the existing ladder runner at its default sample only. Runner exit `0` is not full contract conformance or a full-ladder pass. It does not lift Q-μ HOLD, close Q-N1 / Q-WT1 / Q-EP1, lift T2 / AUTH-K3 / T3, promote binary128 / binary256, merge residuals, raise `physics_sc_claimed`, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The Q-μ `80→0 K` audit follow-up note records runner hardening and quadrature diagnostics. It does not resolve the `mono_hold=0` exception, establish an electron thermal response, change production quadrature, lift Q-μ HOLD, close Q-N1 / Q-WT1 / Q-EP1, lift T2 / AUTH-K3 / T3, promote binary128 / binary256, raise `physics_sc_claimed`, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
- The Q-μ sinc / FP audit auxiliary project has executed Stages 1, 2, 4, and 5, one v5 trend-gate audit run, one high-temperature electron probe, and one v6 ion run, and has closed Stage 3 as an audit deliverable from existing logs only. The later F-full transition changed production `Re χ` at `τ>0` under a separate user ruling. Neither establishes a `T_min`, resolves the `mono_hold=0` exception, or changes `Im χ` or `ε` assembly. The project does not lift Q-μ HOLD, close Q-N1 / Q-WT1 / Q-EP1, lift T2 / AUTH-K3 / T3, promote binary128 / binary256, raise `physics_sc_claimed`, ingest into Keldysh, read Dual-Res, raise PHYSICS / SC, or push this branch. Claim remains `plausibility_only`.
