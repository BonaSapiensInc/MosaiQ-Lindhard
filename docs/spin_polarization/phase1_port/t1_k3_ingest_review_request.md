# Phase 1 port — T1 AUTH-K3 ingest review request

**Status:** `REVIEW_AWAITING_DECISION`. Separate review request for `AUTH-K3` only. OPEN. Unapproved. Not an ingest. Not AUTH close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`t1_boundary_close_record.md`](t1_boundary_close_record.md) · [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md) · [`t1_jsonl_manifest_v1.jsonl`](t1_jsonl_manifest_v1.jsonl) · [`t3_hold_non_approval_packet.md`](t3_hold_non_approval_packet.md)  
**Track:** `T1`  
**Authored:** 2026-12-21

---

## 0. Packet header

| Field | Value |
|-------|-------|
| `packet_id` | `T1-K3-INGEST-REVIEW-REQUEST-001` |
| `track` | `T1` |
| `status` | `REVIEW_AWAITING_DECISION` |
| Requested ticket | `AUTH-K3` only |
| `AUTH-K3` | OPEN. Unapproved. Review requested. Explicit external ingest of Lindhard outputs or smokes into Keldysh |
| Prior T1 close | AUTH-K1 and AUTH-K11 closed at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` |
| Close effect on AUTH-K3 | None. That close does **not** approve or open AUTH-K3 |
| Decision condition | Explicit user decision matching `AUTH-K3`. This request does not decide, approve, or ingest |

This packet asks for a later AUTH-K3 review decision. It does not record approval, an approver, a run ID, or an ingest.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this request | `38101b7dea95bafeace9f45f2ab838b4ad80de2b` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Previously recorded local Keldysh `origin/main` / HEAD | `c661a8c6450a693f4c5ffe38c21665b7ed9866da` |
| Current observed local Keldysh `origin/main` / HEAD | `a33c7584ffd1bf0162f5ebee86f7081a70d04d45` |
| Keldysh dirty porcelain | **48**. Read-only. Not reverted, cleaned, or overwritten |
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
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Local `c661a8c` and the later observed `a33c7584` do not replace that checkpoint. This Lindhard track did not write, revert, clean, or repair Keldysh.

---

## 2. Requested review scope

If a later decision considers AUTH-K3, the review is limited to:

| Ticket | Review scope | Out of review scope |
|--------|--------------|---------------------|
| **AUTH-K3** | Explicit external ingest of Lindhard outputs or smokes into a named Keldysh slot / artifact contract | Direct source injection into Keldysh `src/`. Direct CMake header linking. Fill of `chi_spin_retarded`. Dual-Res lifecycle. PHYSICS stamps |

AUTH-K1 and AUTH-K11 close at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` authorized boundary naming and manifest / schema exchange only. That close does not approve AUTH-K3 and does not open ingest.

The Lindhard-local artifact [`t1_jsonl_manifest_v1.jsonl`](t1_jsonl_manifest_v1.jsonl) remains a verification artifact. It is not ingested by this request.

---

## 3. Required review conditions before any ingest decision

No ingest decision may be taken until a later review records all of the following:

| Condition | Requirement |
|-----------|-------------|
| Target slot / artifact contract | Name the Keldysh slot or artifact that would receive Lindhard outputs or smokes. Unnamed ingest is not reviewable |
| `"n/a"` preservation | Residuals that do not belong to the stamped label remain the JSON string `"n/a"`, never numeric `0` |
| Residual non-merging | Hedin Mix `r_mix_G` / `r_mix_D` and Parquet algebraic `r_schur` / `r_parquet_axb` stay unmerged |
| No `src/` injection | `keldysh_src_injection=forbidden`. Ingest is not a Keldysh `src/` write |
| No CMake direct header linking | `direct_cmake_header_linking=forbidden`. Lindhard Phase 1 headers stay unlinked from Keldysh CMake |
| No `chi_spin_retarded` fill | AUTH-K4 remains OPEN. Jellium fill of `chi_spin_retarded` stays forbidden |
| T2 untouched | AUTH-K4 / AUTH-K5 / AUTH-K7 remain OPEN |
| T3 untouched | AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 remain `HELD` / `NON-APPROVED` |
| Guards | `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. `dualres_reads=0`. Dual-Res seal held. Keldysh dirty porcelain observed and unrepaired |

A request, an AUTH-K1 / AUTH-K11 close, or a Lindhard-local manifest validation does not satisfy these conditions.

---

## 4. Held and unapproved tickets

| Item | Status held by this request |
|------|-----------------------------|
| **AUTH-K3** | OPEN. Unapproved. `REVIEW_AWAITING_DECISION` |
| T2 **AUTH-K4** | OPEN. Held. `chi_spin_retarded` ownership unchanged |
| T2 **AUTH-K5** | OPEN. Held. `spin_polarized` / KBE `n_spin` unchanged |
| T2 **AUTH-K7** | OPEN. Held. `spin_degeneracy=2` reapplication policy unchanged |
| T3 **AUTH-K2** | `HELD` / `NON-APPROVED` / OPEN |
| T3 **AUTH-K6** | `HELD` / `NON-APPROVED` / OPEN |
| T3 **AUTH-K8** | `HELD` / `NON-APPROVED` / OPEN |
| T3 **AUTH-K9** | `HELD` / `NON-APPROVED` / OPEN |
| T3 **AUTH-K10** | `HELD` / `NON-APPROVED` / OPEN |
| T3 **AUTH-K12** | `HELD` / `NON-APPROVED` / OPEN |
| `lindhard_jellium_dual_used=1` | Outside AUTH. Held value `0` |

This review request does not open T2 or T3.

---

## 5. Forbidden actions

Until and unless a matching AUTH-K3 decision exists:

- No live ingest of Lindhard outputs or smokes into Keldysh slots
- No Keldysh `src/` injection. `keldysh_src_injection=forbidden`
- No direct CMake linking of Lindhard Phase 1 headers into Keldysh. `direct_cmake_header_linking=forbidden`
- No fill of `chi_spin_retarded`
- No `spin_polarized=1` or KBE `n_spin=1` promotion
- No Keldysh tree repair, revert, clean, or overwrite
- No Dual-Res open, copy, chmod, reseal, or production consumption. `dualres_reads=0`
- No `lindhard_jellium_dual_used=1`
- No PHYSICS / SC promotion. `physics_sc_claimed=false`
- No push of this branch from this request
- No fabricated approver or run ID

---

## 6. Fact / Inference / Proposal

**Fact.** This packet records a separate AUTH-K3 ingest review request. Status `REVIEW_AWAITING_DECISION`. AUTH-K3 remains OPEN and unapproved. AUTH-K1 and AUTH-K11 close at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` does not approve or open AUTH-K3. Required review conditions include a named target slot / artifact contract, `"n/a"` preservation, residual non-merging, no `src/` injection, no CMake direct header linking, no `chi_spin_retarded` fill, and T2 / T3 held untouched. T2 AUTH-K4 / K5 / K7 remain OPEN. T3 remains `HELD` / `NON-APPROVED`. `lindhard_jellium_dual_used=0`. `physics_sc_claimed=false`. `dualres_reads=0`. Keldysh dirty porcelain observed **48**. Current observed Keldysh HEAD / `origin/main` is `a33c7584ffd1bf0162f5ebee86f7081a70d04d45`. Dual-Res seal held. No ingest was performed. This request does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** Closing AUTH-K1 and AUTH-K11 leaves ingest as a separate ticket. A review request can name AUTH-K3 without deciding it. Local Keldysh HEAD drift from `c661a8c` to `a33c7584` is an external observation; checkpoint truth remains `b6a6be91`.

**Proposal.** Wait for an explicit user decision matching AUTH-K3. Do not treat this request as approval or as ingest. Do not open T2 or T3. Do not inject Keldysh `src/`, link Phase 1 headers, fill `chi_spin_retarded`, repair Keldysh, or push.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not AUTH-K3 approval. AUTH-K3 remains OPEN and unapproved.
- AUTH-K1 and AUTH-K11 close does not open AUTH-K3.
- Not a live Keldysh ingest.
- T2 and T3 are not opened.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This request does not close AUTH-K3 or AUTH-K2–AUTH-K10 / AUTH-K12.
- This document set alone does not open `src/` / `tests/` / CMake.
