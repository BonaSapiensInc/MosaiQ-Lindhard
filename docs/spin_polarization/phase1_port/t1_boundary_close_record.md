# Phase 1 port — T1 boundary close record

**Status:** `USER_CLOSED`. Explicit user close recorded for `AUTH-K1` and `AUTH-K11` only, within approved boundary scope. Not Keldysh ingest. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`t1_boundary_approval_record.md`](t1_boundary_approval_record.md) · [`t1_verification_and_recheck_procedure.md`](t1_verification_and_recheck_procedure.md) · [`t1_manifest_verification_log.md`](t1_manifest_verification_log.md) · [`t1_jsonl_manifest_v1.jsonl`](t1_jsonl_manifest_v1.jsonl)  
**Track:** `T1`  
**Authored:** 2026-12-21

---

## 0. Close header

| Field | Value |
|-------|-------|
| `record_id` | `T1-BOUNDARY-CLOSE-RECORD-001` |
| Matching approval record | `T1-BOUNDARY-APPROVAL-RECORD-001` |
| Matching procedure | `T1-VERIFICATION-RECHECK-PROCEDURE-001` |
| Matching verification log | [`t1_manifest_verification_log.md`](t1_manifest_verification_log.md) / `T1-MANIFEST-VERIFICATION-LOG-001` |
| `track` | `T1` |
| `status` | `USER_CLOSED` |
| Closed tickets | `AUTH-K1`, `AUTH-K11` only |
| Close source | Explicit user close matching `AUTH-K1` and `AUTH-K11` by ticket ID |
| `AUTH-K1` | CLOSED within approved boundary scope |
| `AUTH-K11` | CLOSED within approved manifest / schema exchange scope |

This record captures the user's explicit close of AUTH-K1 and AUTH-K11 after the recorded approval, procedure, verification log, and post-exchange re-check. It does not invent a separate run ID.

Live AUTH ticket text stays owned by [`open_questions.md`](open_questions.md). This close record does not edit that ledger.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this close record | `85bf23296e13cd22fb4d07ebddc29bfd060a7cb0` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**.

---

## 2. Closed tickets and scope

| Ticket | Closed scope | Still excluded after close |
|--------|--------------|----------------------------|
| **AUTH-K1** | External contract and artifact **boundary** naming a Lindhard–Keldysh external call / artifact boundary | Dual-Res lifecycle, Keldysh physics-slot writes, PHYSICS stamps, `src/` injection |
| **AUTH-K11** | Artifact / schema **manifest exchange** for external contract verification, using `jsonl_manifest_v1` | Direct CMake linking of Lindhard Phase 1 headers into Keldysh. Live ingest of smoke payloads into Keldysh slots |

AUTH-K11 close excludes direct CMake header linking. Manifest exchange is not source injection, not a Phase 1 header export into Keldysh, and not live Keldysh slot ingest.

---

## 3. Close evidence matched by this record

| Requirement | Matched evidence |
|-------------|------------------|
| Explicit user approval | [`t1_boundary_approval_record.md`](t1_boundary_approval_record.md) / `T1-BOUNDARY-APPROVAL-RECORD-001` |
| Schema / manifest verification log | [`t1_manifest_verification_log.md`](t1_manifest_verification_log.md). Artifact [`t1_jsonl_manifest_v1.jsonl`](t1_jsonl_manifest_v1.jsonl), sha256 `e0747021a8b6b4a3286cb82823d7a105c6861e6b2bf258f6d4a42c2c92753a85`, exit `0`, `RESULT PASS` 73/73, stderr empty |
| Post-exchange re-check | Dual-Res sha256 / `0o444` / mtime held. Keldysh dirty porcelain **48**. No tree repair. `physics_sc_claimed=false`. `dualres_reads=0`. `lindhard_jellium_dual_used=0`. No `src/` injection. No CMake header linking |
| Explicit user close | This record. Ticket IDs `AUTH-K1` and `AUTH-K11` |

The dry 62/62 note remains prior schema-shape evidence. The close evidence used here is the file-backed verification log.

---

## 4. Remaining unclosed / held tickets

| Item | Status after this close |
|------|-------------------------|
| **AUTH-K1** | CLOSED within approved boundary scope |
| **AUTH-K11** | CLOSED within approved manifest / schema exchange scope |
| **AUTH-K3** | OPEN. Unapproved. Explicit external ingest of Lindhard outputs or smokes into Keldysh remains excluded |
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

Closing AUTH-K1 and AUTH-K11 does not close AUTH-K3, T2, or T3.

---

## 5. Guards that remain in force

- No Keldysh `src/` injection. `keldysh_src_injection=forbidden`
- No direct CMake linking of Lindhard Phase 1 headers into Keldysh. `direct_cmake_header_linking=forbidden`
- No live Keldysh slot ingest
- No Keldysh tree repair, revert, clean, or overwrite
- No Dual-Res open, copy, chmod, reseal, or production consumption. `dualres_reads=0`
- No fill of `chi_spin_retarded`
- No `spin_polarized=1` or KBE `n_spin=1` promotion
- No `lindhard_jellium_dual_used=1`
- No PHYSICS / SC promotion. `physics_sc_claimed=false`
- No push of this branch from this close record

---

## 6. Fact / Inference / Proposal

**Fact.** This record captures explicit user close of AUTH-K1 and AUTH-K11 only, matching `T1-BOUNDARY-APPROVAL-RECORD-001`, `T1-VERIFICATION-RECHECK-PROCEDURE-001`, and [`t1_manifest_verification_log.md`](t1_manifest_verification_log.md). Artifact `docs/spin_polarization/phase1_port/t1_jsonl_manifest_v1.jsonl` sha256 `e0747021a8b6b4a3286cb82823d7a105c6861e6b2bf258f6d4a42c2c92753a85`, exit `0`, `RESULT PASS` 73/73. Closed scope is AUTH-K1 boundary changes and AUTH-K11 manifest / schema exchange, excluding direct CMake header linking and live Keldysh slot ingest. AUTH-K3 remains OPEN and unapproved. T2 AUTH-K4 / K5 / K7 remain OPEN. T3 remains `HELD` / `NON-APPROVED` / OPEN. `lindhard_jellium_dual_used=0`. `physics_sc_claimed=false`. `dualres_reads=0`. Keldysh dirty porcelain observed **48**. Dual-Res seal held. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** AUTH-K1 and AUTH-K11 can close inside the approved T1 boundary / manifest scope without opening ingest, spin-channel ownership, Dual-Res lifecycle, or PHYSICS / SC. The unedited `open_questions.md` ledger remains the live AUTH table; this close record is the T1 track close note.

**Proposal.** Keep AUTH-K3, T2, and T3 unclosed. Hold `lindhard_jellium_dual_used=0`. Do not ingest into Keldysh, inject Keldysh `src/`, link Phase 1 headers, repair Keldysh, or push.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- AUTH-K1 and AUTH-K11 are closed only within approved boundary / manifest scope.
- AUTH-K3 ingest is not closed and not approved.
- T2 and T3 are not closed.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This record does not close AUTH-K2–AUTH-K10 or AUTH-K12.
- This document set alone does not open `src/` / `tests/` / CMake.
