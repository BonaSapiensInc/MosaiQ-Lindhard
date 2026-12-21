# Phase 1 port — AUTH-K3 deferral preconditions note

**Status:** `AUTH_K3_DEFERRED_OUT_OF_SCOPE_HOLD`. Precondition check after the T2 hold decision note. `claim: plausibility_only`. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Not an ingest. Not AUTH close. Not AUTH re-scope. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`t1_k3_ingest_deferral_record.md`](t1_k3_ingest_deferral_record.md) · [`auth_k3_rescope_review.md`](auth_k3_rescope_review.md) · [`auth_k3_recheck_review.md`](auth_k3_recheck_review.md) · [`t2_hold_decision_note.md`](t2_hold_decision_note.md)  
**Track:** `T1`  
**Authored:** 2026-12-21

---

## 0. Note header

| Field | Value |
|-------|-------|
| `review_id` | `AUTH-K3-DEFERRAL-PRECONDITIONS-NOTE-001` |
| Live ticket | AUTH-K3. Explicit external ingest of Lindhard outputs or smokes into Keldysh |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this note |
| Prior T2 hold | [`t2_hold_decision_note.md`](t2_hold_decision_note.md) at `acceb758eeca780399044c0325b63d92c0826310`. `T2_REMAINS_OPEN_UNAPPROVED` |
| Prior AUTH-K3 re-check | [`auth_k3_recheck_review.md`](auth_k3_recheck_review.md). `AUTH_K3_RECHECK_DEFERRED` |
| Prior AUTH-K3 re-scope review | [`auth_k3_rescope_review.md`](auth_k3_rescope_review.md). `AUTH_K3_REVIEW_DEFERRED` |
| Prior AUTH-K3 deferral | [`t1_k3_ingest_deferral_record.md`](t1_k3_ingest_deferral_record.md). `DEFERRED_OUT_OF_SCOPE` |
| `status` | `AUTH_K3_DEFERRED_OUT_OF_SCOPE_HOLD` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| Ticket rewrite | None. This note does not reopen or re-scope AUTH-K3 |

This packet records the precondition check that follows the T2 hold decision note at `acceb758eeca780399044c0325b63d92c0826310`. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Live AUTH-K3 text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this note | `acceb758eeca780399044c0325b63d92c0826310` |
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

## 2. Precondition check after the T2 hold decision note

The T2 hold decision note at `acceb758eeca780399044c0325b63d92c0826310` kept T2 OPEN and unapproved. That note does not reopen AUTH-K3. This check confirms the AUTH-K3 holding after that T2 note.

| Holding | Current record | Why this is not AUTH-K3 reopen, approval, close, or re-scope |
|---------|----------------|---------------------------------------------------------------|
| Live AUTH-K3 text | Ticket remains “Explicit external ingest of Lindhard outputs or smokes into Keldysh”. AUTH-K1 / AUTH-K11 close does not approve ingest. Keldysh slot linkage remains out of current scope | No later matching user AUTH rewrites that ticket. This note does not rewrite it |
| Close condition | [`open_questions.md`](open_questions.md) §1: the corresponding AUTH is stated explicitly by the user, and the scope matches the ticket ID | A memo, report, smoke pass, T1 close, T2 hold, AUTH-K3 re-check, or this precondition note does not close a ticket |
| Prior deferral | [`t1_k3_ingest_deferral_record.md`](t1_k3_ingest_deferral_record.md). `DEFERRED_OUT_OF_SCOPE` | Deferral removes MosaiQ-Keldysh slot linkage from current scope. Deferral is not approval and not close |
| Prior re-scope review | [`auth_k3_rescope_review.md`](auth_k3_rescope_review.md). `AUTH_K3_REVIEW_DEFERRED` | Boundary check after the T1 ledger sync. Not ingest and not re-scope |
| Prior re-check | [`auth_k3_recheck_review.md`](auth_k3_recheck_review.md). `AUTH_K3_RECHECK_DEFERRED` | Restated the deferred holding after T2 reviews and the T3 freeze |
| T2 hold | [`t2_hold_decision_note.md`](t2_hold_decision_note.md) at `acceb758eeca780399044c0325b63d92c0826310`. `T2_REMAINS_OPEN_UNAPPROVED` | Spin-channel holds do not ingest Lindhard outputs into Keldysh and do not reopen AUTH-K3 |
| Named payload / contract | Not opened. Future decision | Unnamed ingest is not reviewable. The current track still has no named ingest payload, schema, unit, or verification contract |
| Lindhard-local manifest | [`t1_jsonl_manifest_v1.jsonl`](t1_jsonl_manifest_v1.jsonl) | Verification artifact only. Not ingested |
| This note | `AUTH_K3_DEFERRED_OUT_OF_SCOPE_HOLD` | Restates the holding and names later re-evaluation preconditions. Does not issue AUTH-K3 |

AUTH-K3 therefore remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE` after the T2 hold decision note. T1 close of AUTH-K1 and AUTH-K11, T2 reviews, the T2 hold, and this note do not open AUTH-K3.

---

## 3. Required preconditions before any future re-evaluation

A later AUTH-K3 re-evaluation, if ever considered, would still need all of the following. Listing them here does not reopen AUTH-K3 and does not execute ingest.

| Precondition | Requirement | Current holding |
|--------------|-------------|-----------------|
| Separate explicit user AUTH | Explicit user AUTH whose scope matches AUTH-K3. A memo, T1 close, T2 hold, AUTH-K3 re-check, or this note is not that AUTH | Not issued |
| Named Keldysh ingest contract | Name the Lindhard payload and the Keldysh slot or artifact that would receive it, together with schema, unit, and verification contract. Unnamed ingest is not reviewable | Not opened. Slot linkage remains out of current scope |
| Non-coupling to T2 | AUTH-K3 re-evaluation stays independent of T2. AUTH-K4 `chi_spin_retarded` fill remains forbidden. No `spin_polarized=1` / KBE `n_spin=1` | Held. AUTH-K4 / AUTH-K5 remain OPEN. T2 remains OPEN |
| Preserved external anchors | Keldysh remains read-only. Dirty porcelain observed **49** and unrepaired. Dual-Res remains sealed `0o444`. `dualres_reads=0` | Held |
| Physics boundary check | Q-Fe1–Q-Fe3 remain document-only. Q-WT1 / Q-N1 / Q-EP1 remain OPEN. Q-μ remains HOLD as a full ladder. Residuals stay unmerged. `"n/a"` stays a string | Held |
| Code / ledger isolation | No `src/` injection. No CMake header linking. `open_questions.md` and `governance_lock.md` stay unedited by this note. Public bridge and four-argument `evaluate_lindhard` stay unchanged | Held |
| Guards | `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. `keldysh_src_injection=forbidden`. `direct_cmake_header_linking=forbidden` | Held |

The T2 hold decision note and this precondition check do not satisfy these preconditions.

---

## 4. Non-coupling to remaining tickets

| ID | Status | Separation from this AUTH-K3 precondition hold |
|----|--------|------------------------------------------------|
| **AUTH-K1** | CLOSED within approved T1 boundary scope | Boundary naming is not ingest. T1 close does not open AUTH-K3 |
| **AUTH-K11** | CLOSED within approved T1 manifest / schema scope | Manifest / schema verification is not live ingest. T1 close does not open AUTH-K3 |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | This note leaves that holding unchanged |
| T2 **AUTH-K7** | Reviewed. Remains OPEN | `g_s` / `spin_degeneracy=2` ownership unchanged |
| T2 **AUTH-K4** | Reviewed. Remains OPEN | `chi_spin_retarded` ownership unchanged. Jellium fill forbidden |
| T2 **AUTH-K5** | Reviewed. Remains OPEN | `spin_polarized` / KBE `n_spin` unchanged. Currently 0 |
| T2 | OPEN | The T2 hold decision does not close T2 and does not reopen AUTH-K3 |
| T3 **AUTH-K2** / **K6** / **K8** / **K9** / **K10** / **K12** | `HELD` / `NON-APPROVED` / OPEN | Freeze unchanged |
| **Q-Fe1**–**Q-Fe3** | Document-only records. Live ledger unedited | Caller inputs, mass source, and density seed stay separate from ingest |
| **Q-WT1** | OPEN | WT diagnostic. Flooring is not Goldstone closure |
| **Q-N1** | OPEN | Continuum Parquet definition |
| **Q-EP1** | OPEN | Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD | Pre-block is not a full ladder pass |

AUTH-K3 stays independent of those tickets. Recording AUTH-K3 deferral preconditions does not close T2, lift T3, or close physics Q-items.

---

## 5. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN. Unapproved |
| T3 | HELD / NON-APPROVED |
| Q-Fe1–Q-Fe3 | Document-only records. Live ledger unedited |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| Q-μ full ladder | HOLD |
| `open_questions.md` | Unedited by this note. Live AUTH-K3 text remains there |
| `governance_lock.md` | Unedited by this note |
| `physics_sc_claimed` | `false` |

This note does not open `src/` / `tests/` / CMake.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records an AUTH-K3 deferral preconditions note. Status is `AUTH_K3_DEFERRED_OUT_OF_SCOPE_HOLD`. Claim is `plausibility_only`. The check follows the T2 hold decision note at `acceb758eeca780399044c0325b63d92c0826310`. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Future re-evaluation still requires a separate explicit user AUTH, a named Keldysh ingest payload / schema / unit / verification contract, non-coupling to T2 with AUTH-K4 `chi_spin_retarded` fill forbidden and no `spin_polarized=1` / KBE `n_spin=1`, preserved external anchors (Keldysh read-only dirty porcelain **49**, Dual-Res sealed `0o444` with `dualres_reads=0`), a physics boundary check (Q-Fe1–Q-Fe3 document-only, Q-WT1 / Q-N1 / Q-EP1 OPEN, Q-μ HOLD, residuals unmerged with `"n/a"` preserved), and code / ledger isolation. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED` / OPEN. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This note does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held by hash and stat. `dualres_reads=0`. No ingest. No push.

**Inference.** The T2 hold decision restated spin-channel holds without creating a named Keldysh ingest contract or a matching AUTH-K3 AUTH. AUTH-K3 therefore stays deferred. Listing future re-evaluation preconditions names what a later matching AUTH would still need, without reopening that AUTH.

**Proposal.** Keep AUTH-K3 OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Do not reopen, re-scope, or close AUTH-K3 from this note. Do not ingest into Keldysh. Do not write, revert, or clean Keldysh. Do not fill `chi_spin_retarded`. Do not open `spin_polarized=1` or KBE `n_spin=1`. Do not read Dual-Res. Keep T2 OPEN and T3 held. Keep Q-Fe1–Q-Fe3 as document-only records. Keep Q-WT1, Q-N1, and Q-EP1 OPEN. Keep Q-μ HOLD as a full ladder. Do not merge residuals. Do not repair Keldysh. Do not edit `open_questions.md` or `governance_lock.md` from this note. Do not raise `physics_sc_claimed`. Do not push this branch from this note.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- This note does not reopen AUTH-K3. Not AUTH-K3 approval. Not AUTH-K3 close. Not AUTH-K3 re-scope.
- AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`.
- This note does not authorize Keldysh ingest, writes, reverts, or cleans.
- This note does not lift T2. T2 remains OPEN and unapproved. AUTH-K7 / AUTH-K4 / AUTH-K5 remain OPEN after review.
- This note does not lift T3. T3 AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 remain `HELD` / `NON-APPROVED` / OPEN.
- This note does not raise `physics_sc_claimed`.
- T1 AUTH-K1 / AUTH-K11 close does not open AUTH-K3.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Q-WT1, Q-N1, and Q-EP1 remain OPEN.
- Q-μ remains HOLD as a full ladder.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- No Keldysh ingest. No `chi_spin_retarded` fill. No `spin_polarized=1` or KBE `n_spin=1` open.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- No push.
- This document set alone does not open `src/` / `tests/` / CMake.
