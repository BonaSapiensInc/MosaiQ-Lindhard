# Phase 1 port — T2 spin-channel contract draft

**Status:** `DRAFT_AWAITING_AUTH`. Dry contract only. Not a live Keldysh ingest. Not an AUTH close.  
**Parents:** [`README.md`](README.md) · [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) · [`open_questions.md`](open_questions.md) · [`../00_design_plan.md`](../00_design_plan.md)  
**Track:** `T2`  
**Authored:** 2026-12-21

---

## 0. Packet header

| Field | Value |
|-------|-------|
| `packet_id` | `T2-SPIN-CHANNEL-DRAFT-001` |
| `track` | `T2` |
| `status` | `DRAFT_AWAITING_AUTH` |
| `AUTH-K4` | OPEN. `chi_spin_retarded` ownership. Jellium SCR/Hedin fill forbidden |
| `AUTH-K5` | OPEN. `spin_polarized` / KBE `n_spin`. Phase 1 smokes must not promote `spin_polarized=1` |
| `AUTH-K7` | OPEN. `spin_degeneracy=2`. Spin blocks must not reapply `×2`. `g_s` must not be added to `evaluate_lindhard` |
| Close condition | Explicit user AUTH whose scope matches the ticket ID. A draft contract does not close a ticket |

T2 is Keldysh-internal / Stage-owned spin-channel policy. Lindhard Phase 1 channels are non-owning observers at this boundary. They do not write Keldysh slots.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at draft | `5adeefee7c739c66906a77026efb41705f8e48e7` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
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
| Public bridge | `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` unchanged |
| `evaluate_lindhard` | Signature unchanged |
| Production `ion_mass_ratio` | `1836.15267343` |

---

## 2. Non-owning handoff fields

Lindhard may cite these fields. It does not own or write them.

### 2.1 AUTH-K4 — `chi_spin_retarded`

| Field | Contract |
|-------|----------|
| `owner` | Keldysh / Stage design |
| `lindhard_role` | `non_owning_observer` |
| `chi_spin_retarded_fill` | `forbidden` |
| `jellium_scr_fill` | `forbidden` |
| `jellium_hedin_fill` | `forbidden` |
| Observed checkpoint | Inspected exports are a zero matrix. Do not replace that object with continuum Fe jellium response |

### 2.2 AUTH-K5 — `spin_polarized` / KBE `n_spin`

| Field | Contract |
|-------|----------|
| `owner` | Keldysh |
| `lindhard_role` | `non_owning_observer` |
| Checkpoint defaults | `spin_polarized{0}`; HDF5 metadata `n_spin{1}` |
| Design-plan rule | `spin_polarized=0` means stepper `n_spin=2`. Lindhard has no matching flag |
| `spin_polarized_promote` | `forbidden` |
| `kbe_n_spin_1_open` | `forbidden` |
| Phase 1 smokes | Must not promote `spin_polarized=1` or open KBE `n_spin=1` |

### 2.3 AUTH-K7 — `spin_degeneracy=2`

| Field | Contract |
|-------|----------|
| `owner` | Stage 1 `g_s` table |
| `lindhard_role` | `non_owning_observer` |
| Checkpoint object | `BlochAeDualResAePi4Options::spin_degeneracy{2.0}`, applied outside `lindhard_static_divided_difference` |
| `spin_block_reapply_x2` | `forbidden` |
| `evaluate_lindhard_gs` | `forbidden` |
| Stage 1 rule | Charge / `Π₄` assembler owns `×2`. Spin blocks do not inherit `spin_degeneracy=2` |

---

## 3. JSONL-compatible boundary-check schema

Schema name: `t2_spin_boundary_v1`. Dry contract only. A sample line is not Keldysh ingest and does not close AUTH-K4 / AUTH-K5 / AUTH-K7.

Each line is one JSON object.

### 3.1 Required fields

| Field | Type | Rule |
|-------|------|------|
| `schema` | string | Always `t2_spin_boundary_v1` |
| `packet_id` | string | `T2-SPIN-CHANNEL-DRAFT-001` |
| `track` | string | `T2` |
| `status` | string | `DRAFT_AWAITING_AUTH` |
| `ticket_id` | string | One of `AUTH-K4`, `AUTH-K5`, `AUTH-K7` |
| `lindhard_head` | string | Draft source SHA |
| `keldysh_checkpoint_sha` | string | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| `lindhard_role` | string | Always `non_owning_observer` |
| `chi_spin_retarded_fill` | string | Always `forbidden` |
| `spin_polarized_promote` | string | Always `forbidden` |
| `kbe_n_spin_1_open` | string | Always `forbidden` |
| `spin_block_reapply_x2` | string | Always `forbidden` |
| `evaluate_lindhard_gs` | string | Always `forbidden` |
| `physics_sc_claimed` | boolean | Always `false` |
| `lindhard_jellium_dual_used` | integer | Always `0` |
| `dualres_reads` | integer | Always `0` |
| `direct_cmake_header_linking` | string | Always `forbidden` |
| `keldysh_src_injection` | string | Always `forbidden` |
| `dual_res_equivalence_claim` | string | Always `forbidden` |
| `live_keldysh_ingest` | boolean | Always `false` |

### 3.2 Draft sample lines

```json
{"schema":"t2_spin_boundary_v1","packet_id":"T2-SPIN-CHANNEL-DRAFT-001","track":"T2","status":"DRAFT_AWAITING_AUTH","ticket_id":"AUTH-K4","lindhard_head":"5adeefee7c739c66906a77026efb41705f8e48e7","keldysh_checkpoint_sha":"b6a6be91da0430a487e3dbe306dab7888469d7fe","lindhard_role":"non_owning_observer","chi_spin_retarded_fill":"forbidden","spin_polarized_promote":"forbidden","kbe_n_spin_1_open":"forbidden","spin_block_reapply_x2":"forbidden","evaluate_lindhard_gs":"forbidden","physics_sc_claimed":false,"lindhard_jellium_dual_used":0,"dualres_reads":0,"direct_cmake_header_linking":"forbidden","keldysh_src_injection":"forbidden","dual_res_equivalence_claim":"forbidden","live_keldysh_ingest":false}
{"schema":"t2_spin_boundary_v1","packet_id":"T2-SPIN-CHANNEL-DRAFT-001","track":"T2","status":"DRAFT_AWAITING_AUTH","ticket_id":"AUTH-K5","lindhard_head":"5adeefee7c739c66906a77026efb41705f8e48e7","keldysh_checkpoint_sha":"b6a6be91da0430a487e3dbe306dab7888469d7fe","lindhard_role":"non_owning_observer","chi_spin_retarded_fill":"forbidden","spin_polarized_promote":"forbidden","kbe_n_spin_1_open":"forbidden","spin_block_reapply_x2":"forbidden","evaluate_lindhard_gs":"forbidden","physics_sc_claimed":false,"lindhard_jellium_dual_used":0,"dualres_reads":0,"direct_cmake_header_linking":"forbidden","keldysh_src_injection":"forbidden","dual_res_equivalence_claim":"forbidden","live_keldysh_ingest":false}
{"schema":"t2_spin_boundary_v1","packet_id":"T2-SPIN-CHANNEL-DRAFT-001","track":"T2","status":"DRAFT_AWAITING_AUTH","ticket_id":"AUTH-K7","lindhard_head":"5adeefee7c739c66906a77026efb41705f8e48e7","keldysh_checkpoint_sha":"b6a6be91da0430a487e3dbe306dab7888469d7fe","lindhard_role":"non_owning_observer","chi_spin_retarded_fill":"forbidden","spin_polarized_promote":"forbidden","kbe_n_spin_1_open":"forbidden","spin_block_reapply_x2":"forbidden","evaluate_lindhard_gs":"forbidden","physics_sc_claimed":false,"lindhard_jellium_dual_used":0,"dualres_reads":0,"direct_cmake_header_linking":"forbidden","keldysh_src_injection":"forbidden","dual_res_equivalence_claim":"forbidden","live_keldysh_ingest":false}
```

---

## 4. Isolated check requirements

A dry check of this draft must confirm:

- sample lines parse and match §3.1
- AUTH-K4 / AUTH-K5 / AUTH-K7 each appear once
- all forbidden handoff fields stay `forbidden`
- `physics_sc_claimed=false`
- `live_keldysh_ingest=false`
- zero writes to Keldysh
- zero edits to `src/`, `tests/`, and public headers

---

## 5. Fact / Inference / Proposal

**Fact.** This draft defines non-owning T2 handoff fields and a dry `t2_spin_boundary_v1` fixture. AUTH-K4, AUTH-K5, and AUTH-K7 remain OPEN. `physics_sc_claimed=false`. `dualres_reads=0`.

**Inference.** A later T2 contract, if AUTH opens, would still leave Keldysh as owner of `chi_spin_retarded`, `spin_polarized` / `n_spin`, and `Π₄` `spin_degeneracy`. This draft does not perform that handoff.

**Proposal.** Keep T2 tickets OPEN. Do not ingest these sample lines into Keldysh. Do not edit `src/`, `tests/`, public headers, or Keldysh from this draft. Do not push this branch from this draft.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- No `chi_spin_retarded` fill.
- No `spin_polarized=1` or KBE `n_spin=1` promotion.
- No `spin_degeneracy=2` reapplication and no `g_s` on `evaluate_lindhard`.
- Not a live Keldysh ingest.
- This draft does not close AUTH-K4, AUTH-K5, AUTH-K7, or AUTH-K1–AUTH-K12.
