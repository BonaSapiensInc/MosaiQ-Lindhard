# Phase 1 port — T3 unmet physics-preconditions hold note

**Status:** `T3_PHYSICS_PRECONDITIONS_UNMET_HOLD`. Physics-precondition check after the AUTH-K3 deferral preconditions note. `claim: plausibility_only`. T3 remains `HELD` / `NON-APPROVED` / `OPEN`. Not T3 lift. Not AUTH close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`t3_hold_freeze_confirmation.md`](t3_hold_freeze_confirmation.md) · [`t3_hold_non_approval_packet.md`](t3_hold_non_approval_packet.md) · [`auth_k3_deferral_preconditions_note.md`](auth_k3_deferral_preconditions_note.md) · [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md) · [`q_wt1_ward_takahashi_design_review.md`](q_wt1_ward_takahashi_design_review.md) · [`q_n1_continuum_parquet_design_review.md`](q_n1_continuum_parquet_design_review.md) · [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md) · [`t2_hold_decision_note.md`](t2_hold_decision_note.md)  
**Track:** `T3`  
**Authored:** 2026-12-21

---

## 0. Note header

| Field | Value |
|-------|-------|
| `review_id` | `T3-PHYSICS-PRECONDITIONS-HOLD-NOTE-001` |
| Live T3 set | AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, AUTH-K12 |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this note |
| Prior T3 freeze | [`t3_hold_freeze_confirmation.md`](t3_hold_freeze_confirmation.md). `T3_HELD_NON_APPROVED_FREEZE` |
| Prior AUTH-K3 deferral preconditions | [`auth_k3_deferral_preconditions_note.md`](auth_k3_deferral_preconditions_note.md) at `dfeb940915773444863ba02f3f4486bcf79abd4f`. `AUTH_K3_DEFERRED_OUT_OF_SCOPE_HOLD` |
| Prior Q-μ `80→0` K scope review | [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md). `Q_MU_80_TO_0K_SCOPE_REVIEW_HOLD`. `allow_promote=0` |
| `status` | `T3_PHYSICS_PRECONDITIONS_UNMET_HOLD` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| T3 | `HELD` / `NON-APPROVED` / `OPEN` |
| Ticket rewrite | None. This note does not lift, approve, or close T3 |

This packet records the unmet physics preconditions that still stand before any T3 lift, after the AUTH-K3 deferral preconditions note at `dfeb940915773444863ba02f3f4486bcf79abd4f`. T3 remains `HELD` / `NON-APPROVED` / `OPEN`. Live T3 text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this note | `dfeb940915773444863ba02f3f4486bcf79abd4f` |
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
| AUTH-K1 / AUTH-K11 | CLOSED within approved T1 boundary / manifest scope at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | Reviewed. Remain OPEN and unapproved. T2 remains OPEN |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res. Dual-Res verification for this note is hash and stat only.

---

## 2. Unmet physics preconditions after the AUTH-K3 deferral note

The AUTH-K3 deferral preconditions note at `dfeb940915773444863ba02f3f4486bcf79abd4f` kept AUTH-K3 OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. That note listed later AUTH-K3 re-evaluation preconditions. It did not lift T3. This check confirms the physics holdings that still stand before any T3 (AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, AUTH-K12) lift.

| Holding | Current record | Why this is not a T3 lift |
|---------|----------------|---------------------------|
| Live T3 tickets | AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, and AUTH-K12 remain `HELD` / `NON-APPROVED` / `OPEN` in [`open_questions.md`](open_questions.md) §1 | No later matching user AUTH rewrites those tickets. This note does not rewrite them |
| Close condition | [`open_questions.md`](open_questions.md) §1: the corresponding AUTH is stated explicitly by the user, and the scope matches the ticket ID | A memo, report, smoke pass, T1 close, T2 hold, AUTH-K3 deferral note, or this physics-precondition note does not close a ticket |
| Prior T3 freeze | [`t3_hold_freeze_confirmation.md`](t3_hold_freeze_confirmation.md). `T3_HELD_NON_APPROVED_FREEZE` | Restated the hold after T1 / T2 / Q-item records. Does not approve T3 |
| Prior T3 packet | [`t3_hold_non_approval_packet.md`](t3_hold_non_approval_packet.md). `HELD` / `NON-APPROVED` | Excluded T3 from the approval package. Later records do not lift that hold |
| AUTH-K3 deferral note | `AUTH_K3_DEFERRED_OUT_OF_SCOPE_HOLD` at `dfeb940915773444863ba02f3f4486bcf79abd4f` | Kept AUTH-K3 deferred. Did not issue T3 AUTH and did not raise `physics_sc_claimed` |
| Physics Q-items | Q-μ HOLD as a full ladder. Q-WT1 / Q-N1 / Q-EP1 OPEN. Q-Fe1–Q-Fe3 document-only | Those holdings are unmet physics preconditions. Recording them does not lift T3 |
| This note | `T3_PHYSICS_PRECONDITIONS_UNMET_HOLD` | Names the unmet physics preconditions. Does not issue T3 AUTH |

T3 therefore remains `HELD` / `NON-APPROVED` / `OPEN` after the AUTH-K3 deferral preconditions note. Completing T1 close, T2 reviews, Q-item document records, Q-μ HOLD, and the AUTH-K3 deferral note does not lift T3.

| ID | Item | Freeze holding after this note |
|----|------|--------------------------------|
| **AUTH-K2** | Lifecycle changes beyond read-only inspection for the sealed Dual-Res artifact | `HELD` / `NON-APPROVED` / `OPEN`. Seal stays an audit anchor. `dualres_reads=0` |
| **AUTH-K6** | Explicit external comparison or benchmark contracts between `Π₄` / 676 and Lindhard smokes | `HELD` / `NON-APPROVED` / `OPEN`. No 676 Outer port. Continuum `norb=1`. Q-N1 remains OPEN |
| **AUTH-K8** | Top-level PHYSICS PASS / `gaps_closed` / `production_d_pi_closed_claimed` promotion | `HELD` / `NON-APPROVED` / `OPEN`. `physics_sc_claimed=false` |
| **AUTH-K9** | Initiating `src/quarkyon/` or Doc 30 modules | `HELD` / `NON-APPROVED` / `OPEN`. `src/quarkyon/` stays absent |
| **AUTH-K10** | Initiating Doc 31 propagator transfer or Hodge embed | `HELD` / `NON-APPROVED` / `OPEN`. No Transfer land claim |
| **AUTH-K12** | New AUTH-gated live runs beyond the sealed `0o444` artifact | `HELD` / `NON-APPROVED` / `OPEN`. Dual-Res remains sealed. `dualres_reads=0` |

`lindhard_jellium_dual_used=1` remains outside AUTH and outside T3. Held values stay `lindhard_jellium_dual_used=0` and `dualres_reads=0`.

---

## 3. Q-μ full `80→0` K ladder HOLD

Q-μ remains HOLD as a full ladder. [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md) named the unexecuted `80→0` K precision / path audit after the M4 freeze. Pre-block passage, `T=0` runs, or S6 CTest do not substitute for full-ladder closure.

| Holding | Current record | Why this is not full-ladder closure |
|---------|----------------|-------------------------------------|
| Q-μ1–Q-μ7 pre-block | Measured and ladder-checked. `δ_μ=0.05`. `q=0` rejected first. Evaluation-point pre-block only | Engineering `ω≈μ` rule. Not a full precision / path audit |
| `T=0` in-grid numeric run | `T=0`, `τ=0`, `γ=1` kernel evaluation of seven extracted coordinates | A `T=0` Lindhard evaluation is not an `80→0` K ladder audit |
| S6 CTest | `Phase1KkPrecisionLadder` checks the pre-block rules. `allow_promote=0` | CTest passage of the pre-block is not a full low-T ladder physics pass |
| Prior `80→0` K scope review | `Q_MU_80_TO_0K_SCOPE_REVIEW_HOLD`. Unexecuted audit | Names mandatory pre-run controls. Does not execute the audit |
| Gate 5 | Pre-block PASS. Full low-T ladder HOLD | Separation labeling, not a full-ladder promotion |

A later full-ladder close, if ever considered, still requires all of the following. Listing them here does not execute the audit, lift Q-μ HOLD, or lift T3.

| Control | Must hold | Current holding |
|---------|-----------|-----------------|
| Per-species windows | Q-μ1 reduced predicate stays per species. Absolute `ω` and `μ` stay species-local. One absolute window does not cover electrons and ions | Held by the pre-block. A later audit must keep that split |
| Q-μ5 overlap logs | Ion `μ_i` and electron `μ_e` overlap is logged only. Per-species windows stay unmerged | Held. Overlap log is not a merged window |
| Grand-canonical vs fixed-`ζ` non-defaulting | Grand-canonical `μ_↑ = μ_↓` / exchange-field stays distinct from the fixed-`ζ` remap. A later audit must not default onto the grand-canonical map | Held. Q-Fe1 occupancy remains a caller input |
| Stage 0 edge non-repair | Do not repair the card edge NaN in order to pass. Do not adopt `sinc` of production Im as the real-part card. Do not widen `δ_μ` after the fact | Held |
| Intersection SCR control separation | Intersection SCR labels are window membership only. Both species-local coordinates must satisfy `0 < q_bar_σ <= 0.25` and `0 <= omega_bar_σ <= 0.15`. Intersection does not promote Q-μ | Held |
| `allow_promote=0` audit completion | A full-ladder pass still requires a later directed declaration. Auto-promote stays blocked. `allow_promote=0` | Unexecuted. Audit not completed |

---

## 4. Remaining physics Q-item holdings

| ID | Status | Holding after this note |
|----|--------|-------------------------|
| **Q-WT1** | OPEN | WT diagnostics only. Projection off by default. Flooring, `q=0` reject, and intersection labels are not Goldstone or Ward–Takahashi closure. [`q_wt1_ward_takahashi_design_review.md`](q_wt1_ward_takahashi_design_review.md) |
| **Q-N1** | OPEN | Continuum Parquet definition unsettled. S8 algebraic residuals are not a definition close. Residuals unmerged. `"n/a"` preserved. [`q_n1_continuum_parquet_design_review.md`](q_n1_continuum_parquet_design_review.md) |
| **Q-EP1** | OPEN | `K_ep=0`. Dual-ω recorded only. Electron and ion ω windows stay unmixed. [`q_ep1_migdal_dual_omega_design_review.md`](q_ep1_migdal_dual_omega_design_review.md) |
| **Q-Fe1**–**Q-Fe3** | Document-only records. Live ledger unedited | `ζ`, `Δ`, occupancy, Fe mass source, and Hodge density seed stay caller / document holdings. Document-only records do not close the live Q ledger |

---

## 5. Coupled holds

These holdings remain coupled to the T3 freeze. None of them is a T3 lift.

| Hold | Status |
|------|--------|
| Q-Fe1–Q-Fe3 | Document-only records. Live ledger unedited |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest. Deferral preconditions note at `dfeb940915773444863ba02f3f4486bcf79abd4f` |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | Reviewed. Remain OPEN and unapproved. T2 remains OPEN. [`t2_hold_decision_note.md`](t2_hold_decision_note.md) |
| Keldysh | Read-only. Dirty porcelain observed **49**. Untracked `artifacts/22_38_d5_live_work/` preserved. Not reverted, cleaned, or overwritten |
| Dual-Res | Sealed `0o444`. sha256 `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`. mtime `2026-11-18 23:03:58 KST`. `dualres_reads=0` |
| Residuals | Unmerged. Hedin Mix `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Parquet algebraic `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. This-run in-grid residuals `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| `open_questions.md` | Unedited by this note |
| `governance_lock.md` | Unedited by this note |
| `physics_sc_claimed` | `false` |
| Push | None |

This note does not open `src/` / `tests/` / CMake.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records a T3 unmet physics-preconditions hold note. Status is `T3_PHYSICS_PRECONDITIONS_UNMET_HOLD`. Claim is `plausibility_only`. The check follows the AUTH-K3 deferral preconditions note at `dfeb940915773444863ba02f3f4486bcf79abd4f`. AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, and AUTH-K12 remain `HELD` / `NON-APPROVED` / `OPEN`. Q-μ remains HOLD as a full `80→0` K ladder. Pre-block passage, `T=0` runs, and S6 CTest do not substitute for full-ladder closure. A later full-ladder close still requires per-species windows, Q-μ5 overlap logs, grand-canonical versus fixed-`ζ` non-defaulting, Stage 0 edge non-repair, intersection SCR control separation, and `allow_promote=0` audit completion. Q-WT1 remains OPEN with WT diagnostics only and projection off. Q-N1 remains OPEN with the continuum Parquet definition unsettled and residuals unmerged, `"n/a"` preserved. Q-EP1 remains OPEN with `K_ep=0` and dual-ω recorded only. Q-Fe1–Q-Fe3 remain document-only records. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. T2 AUTH-K7 / AUTH-K4 / AUTH-K5 remain OPEN and unapproved. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held by hash and stat: sha256 `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, mode `0o444`, mtime `2026-11-18 23:03:58 KST`. `dualres_reads=0`. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This note does not open `src/` / `tests/` / CMake. No push.

**Inference.** The AUTH-K3 deferral note restated ingest holds without closing the physics Q-items that still sit in front of T3. Recording those unmet preconditions keeps Q-μ HOLD, Q-WT1 / Q-N1 / Q-EP1 OPEN, and Q-Fe1–Q-Fe3 document-only holdings from being read as a T3 lift or as `physics_sc_claimed=true`.

**Proposal.** Keep T3 `HELD` / `NON-APPROVED` / `OPEN`. Do not lift T3 gates from this note. Do not authorize `physics_sc_claimed=true`. Do not close Q-μ, Q-WT1, Q-N1, or Q-EP1. Do not execute or promote the `80→0` K audit. Keep Q-Fe1–Q-Fe3 as document-only records. Keep AUTH-K3 deferred. Keep T2 OPEN and unapproved. Do not merge residuals. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not write, revert, or clean Keldysh. Do not edit `open_questions.md` or `governance_lock.md` from this note. Do not push this branch from this note.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- This note does not lift T3 gates. AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, and AUTH-K12 remain `HELD` / `NON-APPROVED` / `OPEN`.
- This note does not authorize `physics_sc_claimed=true`.
- This note does not close Q-μ. Q-μ remains HOLD as a full ladder.
- This note does not close Q-WT1, Q-N1, or Q-EP1. Those tickets remain OPEN.
- This note does not trigger execution or promotion. The `80→0` K audit remains unexecuted. `allow_promote=0`.
- Q-μ1–Q-μ7 pre-block passage is not a full `80→0` K ladder close.
- The `T=0` in-grid numeric run is not a full-ladder audit.
- S6 CTest passage is not a full-ladder promotion.
- Q-WT1 remains WT diagnostics only. Projection stays off.
- Q-N1 continuum Parquet definition remains unsettled. Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Q-EP1 remains `K_ep=0`. Dual-ω remains recorded only.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`.
- T2 remains OPEN and unapproved. AUTH-K7 / AUTH-K4 / AUTH-K5 remain OPEN after review.
- AUTH-K1 / AUTH-K11 close does not open or close T3.
- Completing the AUTH-K3 deferral preconditions note does not lift T3.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- No push.
- This document set alone does not open `src/` / `tests/` / CMake.
