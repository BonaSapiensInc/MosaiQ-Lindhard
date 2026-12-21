# Phase 1 port — T1 boundary approval request

**Status:** `REQUEST_AWAITING_USER_APPROVAL`. Not an AUTH close. Not a live manifest exchange. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md) · [`t1_jsonl_manifest_v1_validation_note.md`](t1_jsonl_manifest_v1_validation_note.md) · [`open_questions.md`](open_questions.md) · [`t3_hold_non_approval_packet.md`](t3_hold_non_approval_packet.md)  
**Track:** `T1`  
**Authored:** 2026-12-21

---

## 0. Packet header

| Field | Value |
|-------|-------|
| `packet_id` | `T1-BOUNDARY-APPROVAL-REQUEST-001` |
| `track` | `T1` |
| `status` | `REQUEST_AWAITING_USER_APPROVAL` |
| Requested tickets | `AUTH-K1`, `AUTH-K11` only |
| `AUTH-K1` | OPEN. Requested. External contract and artifact boundary |
| `AUTH-K11` | OPEN. Requested. Artifact / schema manifest exchange for external contract verification |
| Close condition | Explicit user approval whose scope matches `AUTH-K1` and/or `AUTH-K11`. This request does not close a ticket |

This packet asks for a later user decision. It does not record approval, an approver, or a run ID. AUTH-K1 and AUTH-K11 remain OPEN until that explicit matching approval exists.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this request | `9f27d0d8782111b31768618e80a7e6b928dce900` |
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

---

## 2. Requested scope

If the user later approves, the requested scope is limited to:

| Ticket | Requested scope | Out of requested scope |
|--------|-----------------|------------------------|
| **AUTH-K1** | External contract and artifact **boundary** changes needed to name a Lindhard–Keldysh external call / artifact boundary | Dual-Res lifecycle, Keldysh physics-slot writes, PHYSICS stamps |
| **AUTH-K11** | Artifact / schema **manifest exchange** for external contract verification. Schema candidate: `jsonl_manifest_v1` as dry-validated in [`t1_jsonl_manifest_v1_validation_note.md`](t1_jsonl_manifest_v1_validation_note.md) | Direct CMake linking of Lindhard Phase 1 headers into Keldysh. Live ingest of smoke payloads into Keldysh slots |

AUTH-K11, even if later approved, excludes direct CMake header linking. Manifest exchange is not source injection and not a Phase 1 header export into Keldysh.

The dry 62/62 `jsonl_manifest_v1` check is supporting evidence of schema shape only. It is not a live AUTH-K11 exchange.

---

## 3. Explicit exclusions

This request does **not** ask for approval of:

| Exclusion | Status held by this request |
|-----------|-----------------------------|
| **AUTH-K3** | OPEN. Explicit external ingest of Lindhard outputs or smokes into Keldysh is excluded |
| T2 **AUTH-K4** | OPEN. `chi_spin_retarded` ownership unchanged |
| T2 **AUTH-K5** | OPEN. `spin_polarized` / KBE `n_spin` unchanged |
| T2 **AUTH-K7** | OPEN. `spin_degeneracy=2` reapplication policy unchanged |
| T3 **AUTH-K2** | `HELD` / `NON-APPROVED` / OPEN. Dual-Res lifecycle beyond read-only inspection |
| T3 **AUTH-K6** | `HELD` / `NON-APPROVED` / OPEN. `Π₄` / 676 comparison contracts |
| T3 **AUTH-K8** | `HELD` / `NON-APPROVED` / OPEN. PHYSICS PASS / SC promotion |
| T3 **AUTH-K9** | `HELD` / `NON-APPROVED` / OPEN. `src/quarkyon/` / Doc 30 |
| T3 **AUTH-K10** | `HELD` / `NON-APPROVED` / OPEN. Doc 31 transfer / Hodge embed |
| T3 **AUTH-K12** | `HELD` / `NON-APPROVED` / OPEN. New live runs past sealed `0o444` |
| `lindhard_jellium_dual_used=1` | Outside AUTH. Permanent non-equivalence guard. Held value `0` |

Approving AUTH-K1 and/or AUTH-K11 would not approve AUTH-K3, T2, or T3.

---

## 4. Forbidden actions

Until and unless a matching user approval exists, and also after any later AUTH-K1 / AUTH-K11 approval unless a further matching ticket opens:

- No Keldysh `src/` injection. `keldysh_src_injection=forbidden`
- No direct CMake linking of Lindhard Phase 1 headers into Keldysh. `direct_cmake_header_linking=forbidden`
- No Keldysh tree repair, revert, clean, or overwrite
- No Dual-Res open, copy, chmod, reseal, or production consumption. `dualres_reads=0`
- No fill of `chi_spin_retarded`
- No `spin_polarized=1` or KBE `n_spin=1` promotion
- No `lindhard_jellium_dual_used=1`
- No PHYSICS / SC promotion. `physics_sc_claimed=false`
- No push of this branch from this request
- No fabricated approver or run ID

---

## 5. Close evidence requirements

AUTH-K1 and AUTH-K11 stay OPEN until all of the following exist for the ticket being closed:

| Requirement | What must be present |
|-------------|----------------------|
| Explicit user approval | The user states approval whose scope matches `AUTH-K1` and/or `AUTH-K11` by ticket ID |
| Schema / manifest verification log | A verification log of the exchanged artifact / schema manifest. Dry 62/62 alone is not enough |
| Post-exchange re-check | After any later exchange: Dual-Res sha256 / `0o444` / mtime, Keldysh dirty porcelain count, `physics_sc_claimed=false`, `dualres_reads=0`, `lindhard_jellium_dual_used=0`, no `src/` injection, no CMake header linking |

A draft, this request, a smoke pass, or a dry schema check does not satisfy those close requirements.

---

## 6. Fact / Inference / Proposal

**Fact.** This packet requests later user approval for AUTH-K1 and AUTH-K11 only. Both tickets remain OPEN. AUTH-K3, T2, and T3 are excluded. T3 remains `HELD` / `NON-APPROVED`. `lindhard_jellium_dual_used=0`. `physics_sc_claimed=false`. `dualres_reads=0`. Keldysh dirty porcelain observed **48**. Dual-Res seal held. No approval, approver, or run ID is recorded. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** A boundary / manifest request can be narrower than the original T1 draft, which also named AUTH-K3. Keeping AUTH-K3 out of this request leaves Keldysh ingest closed even if AUTH-K1 / AUTH-K11 are later considered.

**Proposal.** Wait for explicit user approval matching AUTH-K1 and/or AUTH-K11. Do not treat this request as approval. Do not open AUTH-K3, T2, or T3 from this packet. Do not inject Keldysh `src/`, link Phase 1 headers, repair Keldysh, or push.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not AUTH issuance. AUTH-K1 and AUTH-K11 remain OPEN.
- Not a live AUTH-K11 manifest exchange.
- AUTH-K3 ingest is not requested.
- T2 and T3 are not requested.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This request does not close AUTH-K1–AUTH-K12.
- This document set alone does not open `src/` / `tests/` / CMake.
