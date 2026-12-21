# Phase 1 port — AUTH-K3 post-freeze re-check review

**Status:** `AUTH_K3_RECHECK_DEFERRED`. Re-check of AUTH-K3 after T2 reviews and the T3 freeze confirmation. `claim: plausibility_only`. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Not an ingest. Not AUTH close. Not AUTH re-scope. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`auth_k3_rescope_review.md`](auth_k3_rescope_review.md) · [`t1_k3_ingest_deferral_record.md`](t1_k3_ingest_deferral_record.md) · [`t3_hold_freeze_confirmation.md`](t3_hold_freeze_confirmation.md) · [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md) · [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md) · [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md)  
**Track:** `T1`  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `AUTH-K3-POST-FREEZE-RECHECK-001` |
| Live ticket | AUTH-K3. Explicit external ingest of Lindhard outputs or smokes into Keldysh |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this review |
| Prior AUTH-K3 review | [`auth_k3_rescope_review.md`](auth_k3_rescope_review.md). `AUTH_K3_REVIEW_DEFERRED` |
| Prior freeze | [`t3_hold_freeze_confirmation.md`](t3_hold_freeze_confirmation.md) at `1b647ec75e8170309dccdc0e2e0be60a220db8a7`. `T3_HELD_NON_APPROVED_FREEZE` |
| `status` | `AUTH_K3_RECHECK_DEFERRED` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| Ticket rewrite | None. This re-check does not re-scope AUTH-K3 |

This packet re-checks AUTH-K3 after the T2 sequential reviews and the T3 freeze confirmation at `1b647ec75e8170309dccdc0e2e0be60a220db8a7`. It confirms that AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Live AUTH-K3 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `1b647ec75e8170309dccdc0e2e0be60a220db8a7` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Upstream | None. `NO_UPSTREAM` |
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
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | Reviewed. Still OPEN. T2 remains OPEN |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Re-check: AUTH-K3 remains OPEN, unapproved, and deferred

| Holding | Current record | Why this is not AUTH-K3 approval, close, or re-scope |
|---------|----------------|------------------------------------------------------|
| Live AUTH-K3 text | Ticket remains “Explicit external ingest of Lindhard outputs or smokes into Keldysh”. AUTH-K1 / AUTH-K11 close does not approve ingest. Keldysh slot linkage remains out of current scope | No later matching user AUTH rewrites that ticket. This re-check does not rewrite it |
| Close condition | [`open_questions.md`](open_questions.md) §1: the corresponding AUTH is stated explicitly by the user, and the scope matches the ticket ID | A memo, report, smoke pass, T1 close, T2 review, T3 freeze, or this re-check does not close a ticket |
| Prior deferral | [`t1_k3_ingest_deferral_record.md`](t1_k3_ingest_deferral_record.md). `DEFERRED_OUT_OF_SCOPE` | Deferral removes MosaiQ-Keldysh slot linkage from current scope. Deferral is not approval and not close |
| Prior re-scope review | [`auth_k3_rescope_review.md`](auth_k3_rescope_review.md). `AUTH_K3_REVIEW_DEFERRED` | Boundary check after the T1 ledger sync. Not ingest and not re-scope |
| T2 reviews | AUTH-K7 / AUTH-K4 / AUTH-K5 reviewed and still OPEN | Spin-channel reviews do not ingest Lindhard outputs into Keldysh |
| T3 freeze | [`t3_hold_freeze_confirmation.md`](t3_hold_freeze_confirmation.md) at `1b647ec75e8170309dccdc0e2e0be60a220db8a7` | Freeze restates holds. It does not open AUTH-K3 |
| Named payload | Not opened. Future decision | Unnamed ingest is not reviewable. The current track still has no named ingest payload or Keldysh slot |
| Lindhard-local manifest | [`t1_jsonl_manifest_v1.jsonl`](t1_jsonl_manifest_v1.jsonl) | Verification artifact only. Not ingested |
| This re-check | `AUTH_K3_RECHECK_DEFERRED` | Restates the holding. Does not issue AUTH-K3 |

AUTH-K3 therefore remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE` after T2 reviews and the T3 freeze. T1 close of AUTH-K1 and AUTH-K11 does not open AUTH-K3.

---

## 3. External slot decoupling

External slots stay decoupled from this Lindhard track.

| Slot / action | Holding |
|---------------|---------|
| Keldysh ingest | None. `live_keldysh_ingest=false`. AUTH-K3 remains deferred |
| `keldysh_src_injection` | `forbidden` |
| `direct_cmake_header_linking` | `forbidden` |
| `chi_spin_retarded` fill | Forbidden. AUTH-K4 remains OPEN. Jellium SCR / Hedin fill stays forbidden |
| `spin_polarized=1` | Unopened. AUTH-K5 currently 0 |
| KBE `n_spin=1` | Unopened. Stepper `n_spin` remains `2` while `spin_polarized=0` |
| Dual-Res reads | `dualres_reads=0`. Sealed artifact untouched |
| `lindhard_jellium_dual_used` | `0`. Two-fermion jellium is not Dual-Res |
| Keldysh writes | None. Dirty porcelain **49** left unrepaired |

Phase 1 smokes, document-only Q records, T2 reviews, and the T3 freeze do not write those Keldysh slots.

---

## 4. Prerequisites before any future AUTH-K3 re-evaluation

A later AUTH-K3 re-evaluation, if ever considered, would still need all of the following. Listing them here does not open AUTH-K3 and does not execute ingest.

| Prerequisite | Requirement | Current holding |
|--------------|-------------|-----------------|
| Named payload | Name the Lindhard payload and the Keldysh slot or artifact that would receive it. Unnamed ingest is not reviewable | Not opened. Slot linkage remains out of current scope |
| Matching user AUTH | Explicit user AUTH whose scope matches AUTH-K3 | Not issued |
| No `src/` injection | `keldysh_src_injection=forbidden` | Held |
| No CMake header linking | `direct_cmake_header_linking=forbidden` | Held |
| Keldysh slot isolation | Future ingest stays on an explicit external call / artifact contract. `chi_spin_retarded`, `spin_polarized`, and KBE `n_spin` stay isolated until matching tickets open them | Held. AUTH-K4 / AUTH-K5 remain OPEN |
| Dual-Res untouched | `dualres_reads=0`. Seal held | Held |
| Residual non-merging | Hedin Mix and Parquet algebraic residuals stay unmerged. `"n/a"` stays a string | Held |
| T2 / T3 untouched by ingest | AUTH-K3 re-evaluation does not close T2 or lift T3 | Held |
| Guards | `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. Keldysh dirty porcelain observed and unrepaired | Held |

T2 reviews, the T3 freeze, and this re-check do not satisfy these prerequisites.

---

## 5. Non-claim separation from remaining tickets

| ID | Status | Separation from this AUTH-K3 re-check |
|----|--------|---------------------------------------|
| **AUTH-K1** | CLOSED within approved T1 boundary scope | Boundary naming is not ingest. T1 close does not open AUTH-K3 |
| **AUTH-K11** | CLOSED within approved T1 manifest / schema scope | Manifest / schema verification is not live ingest. T1 close does not open AUTH-K3 |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | This re-check leaves that holding unchanged |
| T2 **AUTH-K7** | Reviewed. Remains OPEN | `g_s` / `spin_degeneracy=2` ownership unchanged |
| T2 **AUTH-K4** | Reviewed. Remains OPEN | `chi_spin_retarded` ownership unchanged. Jellium fill forbidden |
| T2 **AUTH-K5** | Reviewed. Remains OPEN | `spin_polarized` / KBE `n_spin` unchanged. Currently 0 |
| T2 | OPEN | Sequential reviews do not close T2 |
| T3 **AUTH-K2** / **K6** / **K8** / **K9** / **K10** / **K12** | `HELD` / `NON-APPROVED` / OPEN | Freeze unchanged |
| **Q-Fe1**–**Q-Fe3** | Document-only records. Live ledger unedited | Caller inputs, mass source, and density seed stay separate from ingest |
| **Q-WT1** | OPEN | WT diagnostic. Flooring is not Goldstone closure |
| **Q-N1** | OPEN | Continuum Parquet definition |
| **Q-EP1** | OPEN | Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD | Pre-block is not a full ladder pass |

---

## 6. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| Q-Fe1–Q-Fe3 | Document-only records. Live ledger unedited |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| Q-μ full ladder | HOLD |
| `open_questions.md` | Unedited by this review. Live AUTH-K3 text remains there |
| `governance_lock.md` | Unedited by this review |
| `physics_sc_claimed` | `false` |

This review does not open `src/` / `tests/` / CMake.

---

## 7. Fact / Inference / Proposal

**Fact.** This file records an AUTH-K3 post-freeze re-check review. Status is `AUTH_K3_RECHECK_DEFERRED`. Claim is `plausibility_only`. The re-check follows T2 reviews and the T3 freeze confirmation at `1b647ec75e8170309dccdc0e2e0be60a220db8a7`. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. T1 close of AUTH-K1 and AUTH-K11 does not open AUTH-K3. External slots stay decoupled: no Keldysh ingest, no `chi_spin_retarded` fill, no `spin_polarized=1` / KBE `n_spin=1`, and `dualres_reads=0`. Future re-evaluation still requires a named payload, matching user AUTH, no `src/` injection, no CMake header linking, and Keldysh slot isolation. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED` / OPEN. Q-Fe1–Q-Fe3 remain document-only records with ledgers unedited. Q-WT1, Q-N1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full ladder. Residuals stay unmerged. `"n/a"` strings stay strings. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `NO_UPSTREAM`. No ingest. No push.

**Inference.** T2 reviews and the T3 freeze restated spin-channel and hold tickets without creating a named Keldysh ingest payload. AUTH-K3 therefore stays deferred. Listing future re-evaluation prerequisites names what a later matching AUTH would still need, without opening that AUTH.

**Proposal.** Keep AUTH-K3 OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Do not re-scope or close AUTH-K3 from this re-check. Do not ingest into Keldysh. Do not fill `chi_spin_retarded`. Do not open `spin_polarized=1` or KBE `n_spin=1`. Do not read Dual-Res. Keep T2 OPEN and T3 held. Keep Q-Fe1–Q-Fe3 as document-only records. Keep Q-WT1, Q-N1, and Q-EP1 OPEN. Keep Q-μ HOLD as a full ladder. Do not merge residuals. Do not repair Keldysh. Do not edit `open_questions.md` or `governance_lock.md` from this review. Do not push this branch from this review.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not AUTH-K3 approval. Not AUTH-K3 close. Not AUTH-K3 re-scope.
- AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`.
- T1 AUTH-K1 / AUTH-K11 close does not open AUTH-K3.
- T2 remains OPEN. AUTH-K7 / AUTH-K4 / AUTH-K5 remain OPEN after review.
- T3 AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 remain `HELD` / `NON-APPROVED` / OPEN.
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
