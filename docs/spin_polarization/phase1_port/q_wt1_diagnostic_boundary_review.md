# Phase 1 port — Q-WT1 Ward–Takahashi diagnostic boundary review

**Status:** `Q_WT1_REVIEW_OPEN`. Diagnostic-boundary review of continuum WT `q=0` / `q_floor`. `claim: plausibility_only`. Q-WT1 remains OPEN. Not Goldstone closure. Not Ward–Takahashi closure. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`kim_moriya_intersection_control_grid_convention.md`](kim_moriya_intersection_control_grid_convention.md) · [`kim_moriya_gate_audit_record.md`](kim_moriya_gate_audit_record.md) · [`../02_stage0_spec_card.md`](../02_stage0_spec_card.md) · [`../00_design_plan.md`](../00_design_plan.md)  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `Q-WT1-DIAGNOSTIC-BOUNDARY-REVIEW-001` |
| Live ticket | Q-WT1. Continuum WT `q=0` limit and `q_floor` |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited |
| `status` | `Q_WT1_REVIEW_OPEN` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-WT1 | OPEN |

This packet records why the current `q=0` reject, Stage 0 floor, and intersection SCR labels are not a Q-WT1 close. Live Q-WT1 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `9b72bbd9e707743ae625ef17fc20b5b2206648bf` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Keldysh dirty porcelain | **49**. Untracked `artifacts/22_38_d5_live_work/`. Read-only. Not reverted, cleaned, or overwritten |
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime | `0o444`, `2026-11-18 23:03:58 KST` |
| `dualres_reads` | `0` |
| `lindhard_jellium_dual_used` | `0` |
| `physics_sc_claimed` | `false` |
| `direct_cmake_header_linking` | `forbidden` |
| `keldysh_src_injection` | `forbidden` |
| `dual_res_equivalence_claim` | `forbidden` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Production `ion_mass_ratio` | `1836.15267343` |
| Public bridge | `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` unchanged |
| `evaluate_lindhard` | Four-argument signature unchanged |
| AUTH-K1 / AUTH-K11 | CLOSED within approved T1 boundary / manifest scope |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K4 / K5 / K7 | OPEN |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Why reject / floor / intersection labels are not closure

Held discipline on this track:

| Holding | Current rule | Why this is not Q-WT1 / Goldstone / WT closure |
|---------|--------------|------------------------------------------------|
| `q=0` | Reject first. `q=0` is not a sample. Stage 0 card: a value computed at `q=0` is not card state because the kernel divides by `q` | Rejection avoids an undefined kernel evaluation. It does not construct the continuum WT `q→0` limit |
| `q_floor` | Stage 0 `kk_q_floor_stage0=1.0e-4`, applied after rejection | Flooring keeps later samples off the singular point. Flooring is not Goldstone closure and not a Ward identity |
| Intersection SCR labeling | Both species-local coordinates must satisfy `0 < q_bar_σ <= 0.25` and `0 <= omega_bar_σ <= 0.15` after `|ζ| <= 0.2` | Window membership is a Moriya-control label. It is not a WT identity, not current conservation, and not a transverse Goldstone gap probe |
| `IG-FLOOR-00` / `IG-FLOOR-05` | Coordinates at `q_bar=1.0e-4`, `omega_bar=0` | Floor samples remain plausibility kernel records. They are not the Stage 0 `q→0` card and not Q-WT1 close |
| Gate 2 PASS | `q=0` reject and `q_floor` held | Gate 2 PASS is rejection / floor discipline. It does not close Q-WT1 |
| Stage 3 Goldstone Exit | Locked static transverse test: `q→0`, `ω=0`, transverse gap `0` | That Exit is a separate Stage 3 path. Phase 1 WT projection off and Kim–Moriya floor labels do not reopen or close it |

Longitudinal-only SCR does not restore spin-rotation Goldstone. The design plan records that the transverse Goldstone window is `q→0`, `ω=0`, transverse gap `0`, and that the present one-surface Lindhard path has no `Δ` and no `f↑−f↓`. Intersection labeling of longitudinal same-spin bubbles does not enforce that window.

---

## 3. Diagnostic-only WT scope versus remaining Q-WT1 closure prerequisites

Phase 1 Hedin default keeps WT projection off. M3 throws if `wt_projection` is requested. Recorded S7 stamps hold `wt_projection=0`. WT remains diagnostic. Projection is off.

| Scope | Holding |
|-------|---------|
| Allowed now | Record WT as diagnostic. Keep projection off. Reject `q=0`. Apply `q_floor=1.0e-4` after rejection. Label SCR-window membership separately |
| Forbidden reading | A decrease of WT `residual_after` is not Ward-identity closure and not a current-conservation proof. Roadmap §7.2 holds that promotion ban |
| Q-WT1 question | Continuum WT `q=0` limit and `q_floor`, designed together with the Stage 0 `q=0` ban |
| Remaining close prerequisites | An explicit later directive that designs the continuum WT `q=0` limit together with the Stage 0 ban; a named `q_floor` relation beyond numerical avoidance; and an explicit Q-WT1 close that names the ticket. Diagnostic residual drop, Gate 2 PASS, floor samples, and intersection labels do not meet that condition |

This review does not write that design and does not close Q-WT1.

---

## 4. Non-claims and remaining holds

| ID / hold | Status |
|-----------|--------|
| **Q-WT1** | OPEN. Diagnostic WT. Flooring is not Goldstone or Ward–Takahashi closure |
| **Q-Fe1** | OPEN. `ζ` / `Δ` / occupancy remain parameters |
| **Q-Fe2** | OPEN. Mass-source ticket |
| **Q-Fe3** | OPEN. Hodge `r_s` is density only |
| **Q-N1** | OPEN. Continuum Parquet definition |
| **Q-EP1** | OPEN. Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. HOLD as a full low-T ladder pass |
| Residuals | Unmerged. Hedin `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Parquet `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. This-run in-grid residuals remain `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |

`physics_sc_claimed` stays `false`. This review does not open `src/` / `tests/` / CMake and does not edit `open_questions.md` or `governance_lock.md`.

---

## 5. Fact / Inference / Proposal

**Fact.** This file records a Q-WT1 diagnostic boundary review. Status is `Q_WT1_REVIEW_OPEN`. Claim is `plausibility_only`. Q-WT1 remains OPEN. Current discipline rejects `q=0` first, applies `q_floor=1.0e-4` after rejection, and uses intersection SCR labels for window membership. Those holdings are not Goldstone closure and not Ward–Takahashi closure. Phase 1 Hedin default keeps WT projection off. A WT residual drop is not a Ward-identity close. Q-Fe1–Q-Fe3, Q-N1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full low-T ladder pass. Residuals stay unmerged. `"n/a"` strings stay strings. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. `physics_sc_claimed=false`. [`open_questions.md`](open_questions.md) was not edited. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** Rejecting `q=0` and applying a Stage 0 floor keeps the kernel off a singular point. Intersection labeling keeps Moriya-window membership separate from out-of-window samples. Neither operation supplies the continuum WT `q=0` limit named by Q-WT1, and neither substitutes for the locked Stage 3 Goldstone Exit.

**Proposal.** Keep Q-WT1 OPEN. Keep WT diagnostic and projection off. Do not treat Gate 2 PASS, floor samples, intersection labels, or a WT residual drop as Goldstone or Ward–Takahashi closure. Do not close Q-Fe1–Q-Fe3, Q-N1, Q-EP1, or Q-μ from this review. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this review.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Q-WT1 close. Not Goldstone closure. Not Ward–Takahashi closure.
- `q=0` first reject, `q_floor=1.0e-4`, and intersection SCR labeling are not current-conservation proofs.
- Output claim remains `plausibility_only`.
- Q-Fe1–Q-Fe3, Q-N1, and Q-EP1 remain OPEN. Q-μ pre-block is not a full low-T ladder pass.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
