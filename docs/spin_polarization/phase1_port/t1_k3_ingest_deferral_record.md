# Phase 1 port — T1 AUTH-K3 ingest deferral record

**Status:** `DEFERRED_OUT_OF_SCOPE`. AUTH-K3 remains OPEN and unapproved. MosaiQ-Keldysh slot linkage is removed from current scope. Not an ingest. Not AUTH close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`t1_k3_ingest_review_request.md`](t1_k3_ingest_review_request.md) · [`t1_boundary_close_record.md`](t1_boundary_close_record.md) · [`t3_hold_non_approval_packet.md`](t3_hold_non_approval_packet.md)  
**Track:** `T1`  
**Authored:** 2026-12-21

---

## 0. Deferral header

| Field | Value |
|-------|-------|
| `record_id` | `T1-K3-INGEST-DEFERRAL-RECORD-001` |
| Matching review request | `T1-K3-INGEST-REVIEW-REQUEST-001` |
| Review request date | `2026-12-21` |
| `track` | `T1` |
| `status` | `DEFERRED_OUT_OF_SCOPE` |
| Ticket | `AUTH-K3` only |
| `AUTH-K3` | OPEN. Unapproved. Deferred. MosaiQ-Keldysh slot linkage removed from current scope |
| Decision source | User decision matching `AUTH-K3` and `T1-K3-INGEST-REVIEW-REQUEST-001`: exclude Keldysh slot linkage from current scope and defer AUTH-K3 |
| Prior T1 close | AUTH-K1 and AUTH-K11 closed at `38101b7dea95bafeace9f45f2ab838b4ad80de2b`. Untouched. Does not authorize ingest |

This record captures the user's decision to defer AUTH-K3. It does not approve AUTH-K3, close AUTH-K3, or ingest into Keldysh.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this record | `3304d1c64a5c212f3ec1610f577b14868349adfa` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Prior observed local Keldysh `origin/main` / HEAD | `c661a8c6450a693f4c5ffe38c21665b7ed9866da` |
| Previously recorded local Keldysh `origin/main` / HEAD | `a33c7584ffd1bf0162f5ebee86f7081a70d04d45` |
| Current observed local Keldysh `origin/main` / HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Local `c661a8c`, `a33c7584`, and the later observed `eed78b8c` do not replace that checkpoint. This Lindhard track did not write, revert, clean, or repair Keldysh.

Live AUTH ticket text stays owned by [`open_questions.md`](open_questions.md). This deferral record does not edit that ledger.

---

## 2. Decision

MosaiQ-Keldysh slot linkage is deferred to a future decision and removed from current scope.

| Item | Current-scope result |
|------|----------------------|
| AUTH-K3 ingest of Lindhard outputs or smokes into Keldysh slots | Deferred. Out of current scope |
| Named target slot / artifact contract | Not opened. Future decision |
| AUTH-K1 / AUTH-K11 close at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` | Untouched. Boundary / manifest scope only. Does not authorize ingest |
| Lindhard-local `t1_jsonl_manifest_v1.jsonl` | Remains a verification artifact. Not ingested |

Deferral is not approval and not ticket close. AUTH-K3 stays OPEN and unapproved until a later matching decision.

---

## 3. Remaining OPEN / HELD tickets

| Item | Status after this deferral |
|------|----------------------------|
| **AUTH-K1** | CLOSED at `38101b7`. Untouched by this deferral |
| **AUTH-K11** | CLOSED at `38101b7`. Untouched by this deferral |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 **AUTH-K4** | OPEN. `chi_spin_retarded` ownership unchanged |
| T2 **AUTH-K5** | OPEN. `spin_polarized` / KBE `n_spin` unchanged |
| T2 **AUTH-K7** | OPEN. `spin_degeneracy=2` reapplication policy unchanged |
| T3 **AUTH-K2** | `HELD` / `NON-APPROVED` / OPEN |
| T3 **AUTH-K6** | `HELD` / `NON-APPROVED` / OPEN |
| T3 **AUTH-K8** | `HELD` / `NON-APPROVED` / OPEN |
| T3 **AUTH-K9** | `HELD` / `NON-APPROVED` / OPEN |
| T3 **AUTH-K10** | `HELD` / `NON-APPROVED` / OPEN |
| T3 **AUTH-K12** | `HELD` / `NON-APPROVED` / OPEN |
| `lindhard_jellium_dual_used=1` | Outside AUTH. Held value `0` |

---

## 4. Forbidden actions that remain in force

- No live ingest of Lindhard outputs or smokes into Keldysh slots
- No Keldysh `src/` injection. `keldysh_src_injection=forbidden`
- No direct CMake linking of Lindhard Phase 1 headers into Keldysh. `direct_cmake_header_linking=forbidden`
- No fill of `chi_spin_retarded`
- No `spin_polarized=1` or KBE `n_spin=1` promotion
- No Keldysh tree repair, revert, clean, or overwrite
- No Dual-Res open, copy, chmod, reseal, or production consumption. `dualres_reads=0`
- No `lindhard_jellium_dual_used=1`
- No PHYSICS / SC promotion. `physics_sc_claimed=false`
- No push of this branch from this deferral record

---

## 5. Fact / Inference / Proposal

**Fact.** This record captures the user decision matching `T1-K3-INGEST-REVIEW-REQUEST-001` on `2026-12-21`: MosaiQ-Keldysh slot linkage is deferred to a future decision and removed from current scope. Status `DEFERRED_OUT_OF_SCOPE`. AUTH-K3 remains OPEN and unapproved. AUTH-K1 / AUTH-K11 close at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` remains untouched and does not authorize ingest. T2 AUTH-K4 / K5 / K7 remain OPEN. T3 remains `HELD` / `NON-APPROVED`. `lindhard_jellium_dual_used=0`. `physics_sc_claimed=false`. `dualres_reads=0`. Keldysh dirty porcelain observed **48**. Current observed Keldysh HEAD / `origin/main` is `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6`. Dual-Res seal held. No ingest was performed. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** Deferring AUTH-K3 keeps ingest out of the current T1 scope after AUTH-K1 / AUTH-K11 close. An OPEN deferred ticket is distinct from approval and from close. Local Keldysh HEAD drift from `a33c7584` to `eed78b8c` is an external observation; checkpoint truth remains `b6a6be91`.

**Proposal.** Keep AUTH-K3 OPEN, unapproved, and deferred. Keep T2 OPEN and T3 held. Do not ingest into Keldysh, inject Keldysh `src/`, link Phase 1 headers, fill `chi_spin_retarded`, repair Keldysh, or push. Revisit Keldysh slot linkage only on a later explicit user decision matching AUTH-K3.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- AUTH-K3 remains OPEN and unapproved. Deferral is not approval and not close.
- AUTH-K1 and AUTH-K11 close does not authorize ingest.
- Not a live Keldysh ingest.
- T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This record does not close AUTH-K3 or AUTH-K2–AUTH-K10 / AUTH-K12.
- This document set alone does not open `src/` / `tests/` / CMake.
