# Phase 1 port — T1 verification and re-check procedure

**Status:** `PROCEDURE_SPECIFIED`. Close-evidence procedure for `AUTH-K1` and `AUTH-K11`. Not a live exchange. Not an AUTH close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`t1_boundary_approval_record.md`](t1_boundary_approval_record.md) · [`t1_boundary_approval_request.md`](t1_boundary_approval_request.md) · [`t1_jsonl_manifest_v1_validation_note.md`](t1_jsonl_manifest_v1_validation_note.md) · [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md)  
**Track:** `T1`  
**Authored:** 2026-12-21

---

## 0. Procedure header

| Field | Value |
|-------|-------|
| `procedure_id` | `T1-VERIFICATION-RECHECK-PROCEDURE-001` |
| Matching approval record | `T1-BOUNDARY-APPROVAL-RECORD-001` |
| Matching request | `T1-BOUNDARY-APPROVAL-REQUEST-001` |
| `track` | `T1` |
| `status` | `PROCEDURE_SPECIFIED` |
| Covered tickets | `AUTH-K1`, `AUTH-K11` only |
| `AUTH-K1` | User-approved scope recorded. Ticket remains OPEN |
| `AUTH-K11` | User-approved scope recorded. Ticket remains OPEN |
| Auto-close | Forbidden. This procedure does not mark either ticket closed |

This file specifies the remaining close-evidence steps. It does not execute a live manifest exchange. It does not record a verification log of an exchanged artifact. It does not close AUTH.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this procedure | `83d8cbb4bc8d218eab540d07c9f5e1439b9fbd6c` |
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

The dry 62/62 `jsonl_manifest_v1` check in [`t1_jsonl_manifest_v1_validation_note.md`](t1_jsonl_manifest_v1_validation_note.md) remains schema-shape evidence only. It is not the required exchanged-artifact verification log.

---

## 2. Manifest / schema verification log requirements

The required log is for a later live exchange under approved AUTH-K1 / AUTH-K11 scope. Dry 62/62 alone does not satisfy it.

| Requirement | What the log must record |
|-------------|--------------------------|
| Exchanged artifact digest | sha256 of the artifact or manifest file that was actually exchanged. A draft sample line digest is not enough |
| Schema version | The exchanged schema identity. Current candidate: `jsonl_manifest_v1` |
| Validation command / output | The exact validation command and its captured stdout / stderr / exit status against the exchanged artifact |
| Schema field checks | Required `jsonl_manifest_v1` fields present. `"n/a"` residuals remain the JSON string `"n/a"`, never numeric `0`. Mix and algebraic residuals stay unmerged. `PHYSICS_SC` remains forbidden |
| Non-injection check | Confirmation that the exchange did not inject Lindhard sources or Phase 1 headers into Keldysh `src/`, and did not add direct CMake linking of Lindhard Phase 1 headers into Keldysh |
| Ticket scope | The log names `AUTH-K1` and/or `AUTH-K11`. It does not name AUTH-K3 ingest |
| Guard stamps | `physics_sc_claimed=false`, `lindhard_jellium_dual_used=0`, `dualres_reads=0`, `direct_cmake_header_linking=forbidden`, `keldysh_src_injection=forbidden`, `dual_res_equivalence_claim=forbidden` |

Until that log exists, AUTH-K11 remains OPEN even after the recorded user approval.

A verification log is not Keldysh ingest. AUTH-K3 remains OPEN and unapproved.

---

## 3. Post-exchange re-check checklist

After any later exchange, re-check all of the following and record the observations. Failure of any item keeps AUTH-K1 and AUTH-K11 OPEN.

| Check | Required observation |
|-------|----------------------|
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode | `0o444` |
| Dual-Res mtime | `2026-11-18 23:03:58 KST` |
| Keldysh dirty porcelain | Observed count **48**. Record the count. Do not treat a count change as permission to repair |
| Keldysh tree repair | None. No revert, clean, or overwrite of the Keldysh working tree |
| `physics_sc_claimed` | `false` |
| `dualres_reads` | `0` |
| `lindhard_jellium_dual_used` | `0` |
| Direct CMake header linking | `forbidden`. No Lindhard Phase 1 header linking into Keldysh CMake |
| Keldysh `src/` injection | `forbidden`. No Lindhard source or header injection into Keldysh `src/` |
| Public Lindhard locks | `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` default held. `CausalPrimitives.hpp` unchanged. Four-argument `evaluate_lindhard` unchanged. Production `ion_mass_ratio=1836.15267343` |
| Dual-Res access | Existence / `stat` / `shasum` only. No Dual-Res open, copy, chmod, reseal, or production consumption |
| Push | None from this track unless a later explicit user instruction says otherwise |

The re-check is read-only against Keldysh. Observation of dirty count 48 is a lock, not a repair target.

---

## 4. Non-auto-close and non-opening rule

This procedure does **not** auto-close `AUTH-K1` or `AUTH-K11`.

Even after a later verification log and post-exchange re-check exist, ticket close still requires an explicit user close decision that names the ticket ID. Specifying the procedure, completing a checklist, or passing a schema check does not itself close AUTH.

This procedure does **not** open:

| Item | Held status |
|------|-------------|
| **AUTH-K3** | OPEN. Unapproved. No Keldysh ingest |
| T2 **AUTH-K4** / **AUTH-K5** / **AUTH-K7** | OPEN. Unapproved |
| T3 **AUTH-K2** / **AUTH-K6** / **AUTH-K8** / **AUTH-K9** / **AUTH-K10** / **AUTH-K12** | `HELD` / `NON-APPROVED` / OPEN |
| `lindhard_jellium_dual_used=1` | Outside AUTH. Held value `0` |

---

## 5. Fact / Inference / Proposal

**Fact.** This file specifies the remaining close-evidence procedure for AUTH-K1 and AUTH-K11 under `T1-BOUNDARY-APPROVAL-RECORD-001`. It requires a manifest / schema verification log beyond dry 62/62, covering exchanged artifact digest, schema version, validation command / output, and a non-injection check. It requires a post-exchange re-check of Dual-Res sha256 / `0o444` / mtime, Keldysh dirty porcelain count 48 with no tree repair, `physics_sc_claimed=false`, `dualres_reads=0`, `lindhard_jellium_dual_used=0`, no direct CMake header linking, and no `src/` injection. AUTH-K1 and AUTH-K11 remain OPEN. This procedure does not auto-close those tickets and does not open AUTH-K3, T2, or T3. Keldysh dirty porcelain observed **48**. Dual-Res seal held. No live exchange was performed. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** Specifying close evidence is distinct from producing that evidence. A procedure file cannot substitute for an exchanged-artifact digest, a captured validation command / output, or a post-exchange re-check.

**Proposal.** Keep AUTH-K1 and AUTH-K11 OPEN until the required verification log and post-exchange re-check exist and the user explicitly closes the named ticket. Do not treat this procedure as AUTH close, as a live AUTH-K11 exchange, or as approval of AUTH-K3, T2, or T3. Do not inject Keldysh `src/`, link Phase 1 headers, repair Keldysh, or push.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- AUTH-K1 and AUTH-K11 remain OPEN. This procedure does not auto-close them.
- Not a live AUTH-K11 manifest exchange. Not the required verification log.
- AUTH-K3 ingest is not opened.
- T2 and T3 are not opened.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This procedure does not close AUTH-K1–AUTH-K12.
- This document set alone does not open `src/` / `tests/` / CMake.
