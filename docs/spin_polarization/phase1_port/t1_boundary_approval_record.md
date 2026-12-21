# Phase 1 port — T1 boundary approval record

**Status:** `USER_APPROVED_PENDING_CLOSE_EVIDENCE`. Approval recorded for `AUTH-K1` and `AUTH-K11` only. Tickets remain OPEN until close evidence. Not a live manifest exchange. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`t1_boundary_approval_request.md`](t1_boundary_approval_request.md) · [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md) · [`t1_jsonl_manifest_v1_validation_note.md`](t1_jsonl_manifest_v1_validation_note.md) · [`t3_hold_non_approval_packet.md`](t3_hold_non_approval_packet.md)  
**Track:** `T1`  
**Authored:** 2026-12-21

---

## 0. Record header

| Field | Value |
|-------|-------|
| `record_id` | `T1-BOUNDARY-APPROVAL-RECORD-001` |
| Matching request | `T1-BOUNDARY-APPROVAL-REQUEST-001` |
| Request date | `2026-12-21` |
| `track` | `T1` |
| `status` | `USER_APPROVED_PENDING_CLOSE_EVIDENCE` |
| Approved tickets | `AUTH-K1`, `AUTH-K11` only |
| Approval source | Explicit user approval matching `AUTH-K1` and `AUTH-K11` by ticket ID, matching `t1_boundary_approval_request.md` |
| `AUTH-K1` | User-approved scope recorded. Ticket remains OPEN pending close evidence |
| `AUTH-K11` | User-approved scope recorded. Ticket remains OPEN pending close evidence |
| Close condition | Schema / manifest verification log and post-exchange re-check, after this recorded approval. This record does not mark either ticket closed |

This record captures the user's explicit approval of the requested T1 boundary scope. It does not invent a separate run ID. It does not perform a live exchange. It does not close AUTH.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this record | `6ccab2fa1e781c0b441f7fe9ef8ac67b48f4913d` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `c661a8c6450a693f4c5ffe38c21665b7ed9866da` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Local `c661a8c` and the dirty working tree do not replace that checkpoint.

Live AUTH ticket text stays owned by [`open_questions.md`](open_questions.md). This record does not edit that ledger. AUTH-K1–AUTH-K12 remain listed OPEN there.

---

## 2. What is approved

The user's approval matches `T1-BOUNDARY-APPROVAL-REQUEST-001` and is limited to:

| Ticket | Approved scope | Still excluded |
|--------|----------------|----------------|
| **AUTH-K1** | External contract and artifact **boundary** changes needed to name a Lindhard–Keldysh external call / artifact boundary | Dual-Res lifecycle, Keldysh physics-slot writes, PHYSICS stamps, `src/` injection |
| **AUTH-K11** | Artifact / schema **manifest exchange** for external contract verification. Schema candidate: `jsonl_manifest_v1` as dry-validated in [`t1_jsonl_manifest_v1_validation_note.md`](t1_jsonl_manifest_v1_validation_note.md) | Direct CMake linking of Lindhard Phase 1 headers into Keldysh. Live ingest of smoke payloads into Keldysh slots |

AUTH-K11 approval excludes direct CMake header linking. Manifest exchange is not source injection and not a Phase 1 header export into Keldysh.

The dry 62/62 `jsonl_manifest_v1` check remains supporting evidence of schema shape only. It is not a live AUTH-K11 exchange and is not the pending schema / manifest verification log.

Approval of AUTH-K1 and AUTH-K11 does not itself execute the boundary change or the manifest exchange. Those actions, if later performed, still require the close evidence in §4.

---

## 3. What remains CLOSED / OPEN / HELD

No AUTH-K ticket is marked CLOSED by this record.

| Item | Status after this record |
|------|--------------------------|
| **AUTH-K1** | User-approved scope recorded. **OPEN** pending close evidence |
| **AUTH-K11** | User-approved scope recorded. **OPEN** pending close evidence |
| **AUTH-K3** | **OPEN**. Not approved. Explicit external ingest of Lindhard outputs or smokes into Keldysh remains excluded |
| T2 **AUTH-K4** | **OPEN**. Not approved. `chi_spin_retarded` ownership unchanged |
| T2 **AUTH-K5** | **OPEN**. Not approved. `spin_polarized` / KBE `n_spin` unchanged |
| T2 **AUTH-K7** | **OPEN**. Not approved. `spin_degeneracy=2` reapplication policy unchanged |
| T3 **AUTH-K2** | **HELD** / **NON-APPROVED** / **OPEN**. Dual-Res lifecycle beyond read-only inspection |
| T3 **AUTH-K6** | **HELD** / **NON-APPROVED** / **OPEN**. `Π₄` / 676 comparison contracts |
| T3 **AUTH-K8** | **HELD** / **NON-APPROVED** / **OPEN**. PHYSICS PASS / SC promotion |
| T3 **AUTH-K9** | **HELD** / **NON-APPROVED** / **OPEN**. `src/quarkyon/` / Doc 30 |
| T3 **AUTH-K10** | **HELD** / **NON-APPROVED** / **OPEN**. Doc 31 transfer / Hodge embed |
| T3 **AUTH-K12** | **HELD** / **NON-APPROVED** / **OPEN**. New live runs past sealed `0o444` |
| `lindhard_jellium_dual_used=1` | Outside AUTH. Permanent non-equivalence guard. Held value `0` |

This approval does not approve AUTH-K3, T2, or T3.

---

## 4. Pending close evidence

AUTH-K1 and AUTH-K11 stay OPEN until the remaining close evidence exists for the ticket being closed:

| Requirement | Status |
|-------------|--------|
| Explicit user approval matching ticket IDs | Recorded in this file for `AUTH-K1` and `AUTH-K11` |
| Schema / manifest verification log | **Pending**. A verification log of the exchanged artifact / schema manifest. Dry 62/62 alone is not enough |
| Post-exchange re-check | **Pending**. After any later exchange: Dual-Res sha256 / `0o444` / mtime, Keldysh dirty porcelain count, `physics_sc_claimed=false`, `dualres_reads=0`, `lindhard_jellium_dual_used=0`, no `src/` injection, no CMake header linking |

Do not mark AUTH-K1 or AUTH-K11 closed until the schema / manifest verification log and the post-exchange re-check exist.

A draft, the approval request, this approval record, a smoke pass, or a dry schema check does not satisfy the remaining close requirements.

---

## 5. Forbidden actions that remain in force

Approval of AUTH-K1 and AUTH-K11 does not lift these guards:

- No Keldysh `src/` injection. `keldysh_src_injection=forbidden`
- No direct CMake linking of Lindhard Phase 1 headers into Keldysh. `direct_cmake_header_linking=forbidden`
- No Keldysh tree repair, revert, clean, or overwrite
- No Dual-Res open, copy, chmod, reseal, or production consumption. `dualres_reads=0`
- No fill of `chi_spin_retarded`
- No `spin_polarized=1` or KBE `n_spin=1` promotion
- No `lindhard_jellium_dual_used=1`
- No PHYSICS / SC promotion. `physics_sc_claimed=false`
- No push of this branch from this record

---

## 6. Fact / Inference / Proposal

**Fact.** This record captures explicit user approval scoped to AUTH-K1 and AUTH-K11, matching `T1-BOUNDARY-APPROVAL-REQUEST-001` on `2026-12-21`. Approved scope is AUTH-K1 boundary changes and AUTH-K11 manifest / schema exchange excluding direct CMake header linking. Both tickets remain OPEN pending close evidence. AUTH-K3 remains OPEN and unapproved. T2 AUTH-K4 / K5 / K7 remain OPEN. T3 remains `HELD` / `NON-APPROVED` / OPEN. `lindhard_jellium_dual_used=0`. `physics_sc_claimed=false`. `dualres_reads=0`. Keldysh dirty porcelain observed **48**. Dual-Res seal held. Schema / manifest verification log and post-exchange re-check are pending. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No live exchange was performed. No push.

**Inference.** Recording matching user approval satisfies the first close-evidence requirement without closing either ticket, because the request packet still requires a schema / manifest verification log and a post-exchange re-check. Keeping AUTH-K3 unapproved leaves Keldysh ingest closed after this narrower T1 approval.

**Proposal.** Keep AUTH-K1 and AUTH-K11 OPEN until the pending schema / manifest verification log and post-exchange re-check exist. Do not treat this record as AUTH close, as a live AUTH-K11 exchange, or as approval of AUTH-K3, T2, or T3. Do not inject Keldysh `src/`, link Phase 1 headers, repair Keldysh, or push.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- AUTH-K1 and AUTH-K11 remain OPEN pending close evidence.
- Not a live AUTH-K11 manifest exchange.
- AUTH-K3 ingest is not approved.
- T2 and T3 are not approved.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This record does not close AUTH-K1–AUTH-K12.
- This document set alone does not open `src/` / `tests/` / CMake.
