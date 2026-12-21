# Phase 1 port — AUTH-K3 re-scope review and boundary check

**Status:** `AUTH_K3_REVIEW_DEFERRED`. Boundary review of AUTH-K3 after the T1 ledger sync. `claim: plausibility_only`. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Not an ingest. Not AUTH close. Not AUTH re-scope. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`t1_boundary_close_record.md`](t1_boundary_close_record.md) · [`t1_k3_ingest_review_request.md`](t1_k3_ingest_review_request.md) · [`t1_k3_ingest_deferral_record.md`](t1_k3_ingest_deferral_record.md)  
**Track:** `T1`  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `AUTH-K3-RESCOPE-REVIEW-001` |
| Live ticket | AUTH-K3. Explicit external ingest of Lindhard outputs or smokes into Keldysh |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this review |
| `status` | `AUTH_K3_REVIEW_DEFERRED` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| Ticket rewrite | None. This review does not re-scope AUTH-K3 |

This packet records why the Step 1 T1 ledger sync does not open, approve, close, or re-scope AUTH-K3. Live AUTH-K3 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `94a30b42bdd3549b2a8feb84e5bed1d85822c59e` |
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
| Ledger sync of that close | `94a30b42bdd3549b2a8feb84e5bed1d85822c59e`. AUTH-K3 left OPEN / unapproved / `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K4 / K5 / K7 | OPEN |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Why AUTH-K3 remains OPEN after the T1 ledger sync

| Holding | Current record | Why this is not AUTH-K3 approval, close, or re-scope |
|---------|----------------|------------------------------------------------------|
| T1 close | AUTH-K1 and AUTH-K11 CLOSED at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` | Closed scope is boundary naming and `jsonl_manifest_v1` verification only. Live ingest of smoke payloads stays excluded |
| Step 1 ledger sync | [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) now record that T1 close | Ledger sync copies an already-recorded close. It is not a new AUTH and not an ingest decision |
| Prior AUTH-K3 request | [`t1_k3_ingest_review_request.md`](t1_k3_ingest_review_request.md). `REVIEW_AWAITING_DECISION` | A review request is not a decision |
| Prior AUTH-K3 deferral | [`t1_k3_ingest_deferral_record.md`](t1_k3_ingest_deferral_record.md). `DEFERRED_OUT_OF_SCOPE` | Deferral removes MosaiQ-Keldysh slot linkage from current scope. Deferral is not approval and not close |
| Live AUTH-K3 text | Ticket remains “Explicit external ingest of Lindhard outputs or smokes into Keldysh” | No later matching user decision rewrites that ticket. This review does not rewrite it |
| Named payload | Not opened. Future decision | Unnamed ingest is not reviewable. The current track has no named ingest payload or Keldysh slot |
| Lindhard-local manifest | [`t1_jsonl_manifest_v1.jsonl`](t1_jsonl_manifest_v1.jsonl) | Verification artifact only. Not ingested |

Close condition in [`open_questions.md`](open_questions.md): the corresponding AUTH is stated explicitly by the user, and the scope matches the ticket ID. A memo, report, smoke pass, T1 close, or ledger sync does not close a ticket. AUTH-K3 therefore stays OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`.

This review is a boundary check of that holding. It is not a re-scope of the AUTH-K3 ticket text.

---

## 3. Minimal prerequisites before any future ingest AUTH

A later AUTH-K3 decision, if ever considered, would still need all of the following. Listing them here does not open AUTH-K3 and does not execute ingest.

| Prerequisite | Requirement | Current holding |
|--------------|-------------|-----------------|
| Named payload | Name the Lindhard payload and the Keldysh slot or artifact that would receive it. Unnamed ingest is not reviewable | Not opened. MosaiQ-Keldysh slot linkage remains out of current scope |
| No `src/` injection | `keldysh_src_injection=forbidden`. Ingest is not a Keldysh `src/` write | Held. Forbidden |
| No CMake header linking | `direct_cmake_header_linking=forbidden`. Lindhard Phase 1 headers stay unlinked from Keldysh CMake | Held. AUTH-K11 close already excludes that linking |
| Keldysh slot isolation | Any future ingest stays on an explicit external call / artifact contract. Keldysh physics slots, including `chi_spin_retarded`, stay isolated until a matching ticket opens them | Held. AUTH-K4 remains OPEN. Jellium fill remains forbidden |
| Residual non-merging | Hedin Mix `r_mix_G` / `r_mix_D` and Parquet algebraic `r_schur` / `r_parquet_axb` stay unmerged | Held |
| `"n/a"` preservation | Residuals that do not belong to the stamped label remain the JSON string `"n/a"`, never numeric `0` | Held |
| T2 / T3 untouched | AUTH-K3 does not open T2 ownership or T3 holds | Held |
| Guards | `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. `dualres_reads=0`. Dual-Res seal held. Keldysh dirty porcelain observed and unrepaired | Held |

A T1 close, a ledger sync, a Kim–Moriya plausibility record, or this review does not satisfy these prerequisites.

---

## 4. Separation from remaining tickets

| ID | Status | Separation from AUTH-K3 |
|----|--------|-------------------------|
| **AUTH-K1** | CLOSED within approved T1 boundary scope | Boundary naming is not ingest |
| **AUTH-K11** | CLOSED within approved T1 manifest / schema scope | Manifest / schema verification is not live ingest |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | This review leaves that holding unchanged |
| T2 **AUTH-K4** | OPEN | `chi_spin_retarded` ownership unchanged. Jellium fill forbidden |
| T2 **AUTH-K5** | OPEN | `spin_polarized` / KBE `n_spin` unchanged |
| T2 **AUTH-K7** | OPEN | `spin_degeneracy=2` reapplication policy unchanged |
| T3 **AUTH-K2** | `HELD` / `NON-APPROVED` / OPEN | Dual-Res lifecycle beyond read-only inspection |
| T3 **AUTH-K6** | `HELD` / `NON-APPROVED` / OPEN | `Π₄` / 676 comparison contracts |
| T3 **AUTH-K8** | `HELD` / `NON-APPROVED` / OPEN | PHYSICS PASS / SC promotion |
| T3 **AUTH-K9** | `HELD` / `NON-APPROVED` / OPEN | `src/quarkyon/` / Doc 30 |
| T3 **AUTH-K10** | `HELD` / `NON-APPROVED` / OPEN | Doc 31 transfer / Hodge embed |
| T3 **AUTH-K12** | `HELD` / `NON-APPROVED` / OPEN | New live runs past sealed `0o444` |
| **Q-Fe1** | OPEN | `ζ` / occupancy remain parameters |
| **Q-Fe2** | OPEN | Mass-source ticket. Production mass stays `1836.15267343` |
| **Q-Fe3** | OPEN | Hodge `r_s` is density only |
| **Q-N1** | OPEN | Continuum Parquet definition |
| **Q-WT1** | OPEN | WT diagnostic. Flooring is not Goldstone closure |
| **Q-EP1** | OPEN | Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD | Pre-block is not a full ladder pass |

AUTH-K3 stays independent of those tickets. Closing or reviewing ingest does not close T2, T3, or physics Q-items.

---

## 5. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| Physics Q-items | OPEN |
| Q-μ full ladder | HOLD |
| `open_questions.md` | Unedited by this review. Live AUTH-K3 text remains there |
| `governance_lock.md` | Unedited by this review |
| `physics_sc_claimed` | `false` |

This review does not open `src/` / `tests/` / CMake.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records an AUTH-K3 re-scope review and boundary check. Status is `AUTH_K3_REVIEW_DEFERRED`. Claim is `plausibility_only`. AUTH-K1 and AUTH-K11 remain CLOSED within approved T1 boundary / manifest scope at `38101b7dea95bafeace9f45f2ab838b4ad80de2b`, as synced into the ledgers at `94a30b42bdd3549b2a8feb84e5bed1d85822c59e`. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. This review does not re-scope the AUTH-K3 ticket text. Minimal future ingest prerequisites remain a named payload, no `src/` injection, no CMake header linking, and Keldysh slot isolation, plus residual non-merging and `"n/a"` preservation. T2 AUTH-K4 / K5 / K7 remain OPEN. T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 remain `HELD` / `NON-APPROVED`. Physics Q-Fe1–Q-Fe3, Q-N1, Q-WT1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full low-T ladder pass. Residuals stay unmerged. `"n/a"` strings stay strings. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited by this review. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No ingest. No push.

**Inference.** Step 1 ledger sync aligns the live AUTH table with the already-recorded T1 close of AUTH-K1 and AUTH-K11. That alignment does not convert AUTH-K3 from a deferred ingest ticket into an approved or closed ticket. Listing future ingest prerequisites names what a later matching AUTH would still need, without opening that AUTH.

**Proposal.** Keep AUTH-K3 OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Do not re-scope or close AUTH-K3 from this review. Do not ingest into Keldysh. Do not inject Keldysh `src/` or link Phase 1 headers. Keep T2 OPEN, T3 held, physics Q-items OPEN, and Q-μ HOLD as a full ladder. Do not merge residuals. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not edit `open_questions.md` or `governance_lock.md` from this review. Do not push this branch from this review.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not AUTH-K3 approval. Not AUTH-K3 close. Not AUTH-K3 re-scope.
- AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`.
- AUTH-K1 / AUTH-K11 close and the Step 1 ledger sync do not authorize ingest.
- T2 AUTH-K4 / AUTH-K5 / AUTH-K7 remain OPEN.
- T3 AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 remain `HELD` / `NON-APPROVED`.
- Physics Q-Fe1–Q-Fe3, Q-N1, Q-WT1, and Q-EP1 remain OPEN.
- Q-μ pre-block is not a full low-T ladder pass. Q-μ remains HOLD as a full ladder.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
