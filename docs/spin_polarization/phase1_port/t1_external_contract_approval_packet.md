# Phase 1 port — T1 external contract approval packet

**Status:** `PENDING_SIGN_OFF`. This packet is the T1 approval-record template filled with known anchors. It does not issue AUTH, does not close tickets, and does not authorize PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md)  
**Draft predecessor:** [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md) (`T1-EXT-CONTRACT-DRAFT-001`)  
**Authored:** 2026-12-21

---

## 0. Packet header

| Field | Value |
|-------|-------|
| `packet_id` | `T1-EXT-CONTRACT-AUTH-001` |
| `track` | `T1` |
| `status` | `PENDING_SIGN_OFF` |
| Draft predecessor | `T1-EXT-CONTRACT-DRAFT-001` |
| Sign-off tickets | `AUTH-K1`, `AUTH-K3`, `AUTH-K11` — all still **OPEN** |
| Close condition | Explicit user AUTH plus completed `approved_by`, `run_id_or_expiry`, and `date_kst`. Placeholders are not sign-off |

This file is an **actual approval packet template**. Approver names, signatures, and run IDs are not fabricated. `approved_by` and `run_id_or_expiry` stay explicit placeholders until a human signs off.

---

## 1. Branch and checkpoint anchors

| Anchor | Value |
|--------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this packet | `bbd81f28609971f3fd257a31b25f810a9da2b93f` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` | `ba90e76d2c3f5735cab541086a2921644c13361f` |
| Keldysh dirty count | **47**. Read-only |
| Push | None |
| Merge into `main` | None |

Reference truth for Keldysh remains **`b6a6be91` plus the sealed Dual-Res**. Local `ba90e76` and the dirty tree do not replace that checkpoint.

---

## 2. Mandatory non-equivalence and isolation guards

| Guard | Value |
|-------|-------|
| `project_separation` | `strict_external_only` |
| `direct_cmake_header_linking` | `forbidden` |
| `dual_res_equivalence_claim` | `forbidden` |
| `lindhard_jellium_dual_used` | `0` |
| `dualres_reads` | `0` |
| `physics_sc_claimed` | `false` |
| `production_ion_mass_ratio` | `1836.15267343` |
| `fe_jellium_mass_ratio_context` | `1.0253994604769835e+05` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |

Binding notes:

- `MosaiQ-Lindhard` and `MosaiQ-Keldysh` remain strictly separate. Cross-project invocation is limited to explicit external calls and contracts.
- Dual-Res is Keldysh all-electron **core** / **core-valence** / **valence** k-mesh separation. Two-fermion jellium is not Dual-Res and is not a substitute.
- `lindhard_jellium_dual_used=1` is a permanent non-equivalence guard, not an AUTH ticket.
- Direct CMake linking of Lindhard Phase 1 headers into Keldysh is forbidden. AUTH-K11 covers artifact / schema manifest exchange only.
- Public `include/mosaiq_lindhard/` and `evaluate_lindhard` stay unchanged.

---

## 3. Sealed Dual-Res audit anchor

| Item | Value |
|------|-------|
| File | `MosaiQ-Keldysh/artifacts/22_38_qft_dualres_8x8x8_sealed.h5` |
| sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| mode | `0o444` |
| mtime | `2026-11-18 23:03:58 KST` |
| Access on this packet | Read-only audit citation |
| `dualres_reads` | `0` |

This packet does not open, copy, reseal, or consume Dual-Res.

---

## 4. AUTH-K1 / AUTH-K3 / AUTH-K11 sign-off table

Template fields follow [`open_questions.md`](open_questions.md) §1.2. Placeholders remain until signed off.

| Field | AUTH-K1 | AUTH-K3 | AUTH-K11 |
|-------|---------|---------|----------|
| `ticket_id` | `AUTH-K1` | `AUTH-K3` | `AUTH-K11` |
| `track` | `T1` | `T1` | `T1` |
| `scope` | External contract and artifact boundary for packet `T1-EXT-CONTRACT-AUTH-001` | Explicit external ingest of Lindhard outputs or smokes. No direct source injection into Keldysh `src/` | Artifact / schema manifest exchange using `jsonl_manifest_v1`. Direct CMake header linking excluded |
| `checkpoint_sha` | `b6a6be91da0430a487e3dbe306dab7888469d7fe` | same | same |
| `artifact_sha256` | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` | same, citation only | same, citation only |
| `run_id_or_expiry` | `<PENDING_SIGN_OFF_RUN_ID_OR_EXPIRY>` | `<PENDING_SIGN_OFF_RUN_ID_OR_EXPIRY>` | `<PENDING_SIGN_OFF_RUN_ID_OR_EXPIRY>` |
| `approved_by` | `<PENDING_SIGN_OFF_APPROVER>` | `<PENDING_SIGN_OFF_APPROVER>` | `<PENDING_SIGN_OFF_APPROVER>` |
| `date_kst` | `<PENDING_SIGN_OFF_DATE_KST>` | `<PENDING_SIGN_OFF_DATE_KST>` | `<PENDING_SIGN_OFF_DATE_KST>` |
| `physics_sc_claimed` | `false` | `false` | `false` |
| `status` | OPEN | OPEN | OPEN |
| `notes` | Does not set `lindhard_jellium_dual_used=1`. `dualres_reads=0` | Does not write Keldysh `src/` | Does not link Phase 1 headers into Keldysh CMake |

Placeholder rule: `<PENDING_SIGN_OFF_APPROVER>`, `<PENDING_SIGN_OFF_RUN_ID_OR_EXPIRY>`, and `<PENDING_SIGN_OFF_DATE_KST>` are not names, signatures, or run IDs. They must be replaced only by an explicit human sign-off.

---

## 5. Excluded AUTH tickets

This packet does not sign off the tickets below. They remain **OPEN** and out of `T1-EXT-CONTRACT-AUTH-001` scope.

| ID | Item | Why excluded from this packet |
|----|------|-------------------------------|
| **AUTH-K2** | Dual-Res lifecycle beyond read-only inspection | Seal stays `0o444` audit citation. `dualres_reads=0` |
| **AUTH-K4** | `chi_spin_retarded` ownership | Keldysh / Stage design. Jellium fill remains forbidden |
| **AUTH-K5** | `spin_polarized=1` and KBE `n_spin=1` | Owned by Keldysh. Currently 0 |
| **AUTH-K6** | `Π₄` / 676 comparison or benchmark contracts | Separate from T1 AUTH-K1 / K3 / K11. Porting remains forbidden |
| **AUTH-K7** | `spin_degeneracy=2` reapplication | Stage 1 `g_s` ownership |
| **AUTH-K8** | PHYSICS PASS / `gaps_closed` / `production_d_pi_closed_claimed` | `physics_sc_claimed=false` |
| **AUTH-K9** | `src/quarkyon/` or Doc 30 | Design-Only |
| **AUTH-K10** | Doc 31 propagator transfer / Hodge embed | Design-Only |
| **AUTH-K12** | New AUTH-gated live runs beyond the sealed artifact | No run ID is issued by this packet |

---

## 6. Fact / Inference / Proposal

**Fact.** Packet `T1-EXT-CONTRACT-AUTH-001` is `PENDING_SIGN_OFF`. AUTH-K1, AUTH-K3, and AUTH-K11 remain OPEN. `approved_by` and `run_id_or_expiry` are placeholders. Guards held: `lindhard_jellium_dual_used=0`, `dualres_reads=0`, `physics_sc_claimed=false`. Dual-Res seal is cited read-only at HEAD `bbd81f28609971f3fd257a31b25f810a9da2b93f`.

**Inference.** A completed sign-off could later authorize a T1 external contract, ingest, or `jsonl_manifest_v1` exchange. This unsigned packet does not grant that authorization.

**Proposal.** Leave the placeholders unsigned until an explicit human AUTH. Do not execute AUTH-K1 / AUTH-K3 / AUTH-K11, and do not push this branch, from this packet.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No direct CMake linking of Phase 1 headers into Keldysh.
- No source injection into Keldysh.
- This pending packet does not close AUTH-K1–AUTH-K12.
