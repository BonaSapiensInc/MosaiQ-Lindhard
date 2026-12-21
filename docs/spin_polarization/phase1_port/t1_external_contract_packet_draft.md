# Phase 1 port — T1 external contract packet draft

**Status:** `DRAFT_AWAITING_AUTH`. This packet does not issue AUTH, open Dual-Res, ingest Lindhard outputs into Keldysh, or authorize PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`governance_lock.md`](governance_lock.md) · [`open_questions.md`](open_questions.md) · [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md)  
**Authored:** 2026-12-21

---

## 0. Packet header

| Field | Value |
|-------|-------|
| `packet_id` | `T1-EXT-CONTRACT-DRAFT-001` |
| `track` | `T1` |
| `status` | `DRAFT_AWAITING_AUTH` |
| `AUTH-K1` | OPEN. External contract and artifact boundary changes |
| `AUTH-K3` | OPEN. Explicit external ingest of Lindhard outputs or smokes into Keldysh. No direct source injection |
| `AUTH-K11` | OPEN. Artifact / schema manifest exchange for external contract verification. Direct CMake linking of Lindhard Phase 1 headers into Keldysh is excluded |
| Other AUTH-K tickets | Remain OPEN. This draft does not close them |
| Close condition | Explicit user AUTH plus a filled approval record from [`open_questions.md`](open_questions.md) §1.2. A draft packet is not that record |

This file is a **T1 draft packet**. It records the intended external-contract shape. It does not perform the contract, the ingest, or the manifest exchange.

---

## 1. Branch and checkpoint anchors

| Anchor | Value |
|--------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at draft | `86b491991d9e0f44a22e1a71ce1ae9bc0e501086` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` | `ba90e76d2c3f5735cab541086a2921644c13361f` |
| Keldysh dirty count | **47**. Read-only |
| Push | None |
| Merge into `main` | None |

Reference truth for Keldysh remains **`b6a6be91` plus the sealed Dual-Res**. Local `ba90e76` and the dirty tree do not replace that checkpoint.

---

## 2. Permanent non-equivalence and isolation guards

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
- In `MosaiQ-Keldysh`, Dual-Res is separate k-mesh resolution across all-electron **core**, **core-valence**, and **valence** states. Two-fermion jellium is not Dual-Res and is not a substitute.
- `lindhard_jellium_dual_used=1` is a permanent non-equivalence guard, not an AUTH ticket.
- Direct CMake linking of Lindhard Phase 1 headers into Keldysh is forbidden. AUTH-K11, if later issued, covers artifact / schema manifest exchange only.
- Public `include/mosaiq_lindhard/` and `evaluate_lindhard` stay unchanged. Fe mass is owned only by the Phase 1 context.

---

## 3. Sealed Dual-Res audit anchor

| Item | Value |
|------|-------|
| File | `MosaiQ-Keldysh/artifacts/22_38_qft_dualres_8x8x8_sealed.h5` |
| sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| mode | `0o444` |
| mtime | `2026-11-18 23:03:58 KST` |
| Access in this draft | Read-only audit citation. Existence / `stat` / `shasum` only |
| `dualres_reads` | `0` |

This packet does not open, copy, reseal, or consume Dual-Res. AUTH-K2 remains OPEN. Dual-Res provenance is all-electron core / core-valence / valence k-mesh separation, owned by Keldysh.

---

## 4. `jsonl_manifest_v1` exchange schema

AUTH-K11, if later issued, would exchange this schema. Until then the schema is a draft only. Direct CMake linking of Phase 1 headers into Keldysh is outside AUTH-K11.

Each line is one JSON object. Numeric residuals that do not belong to the stamped label are the JSON string `"n/a"`, never `0` and never a merged residual.

### 4.1 Required fields

| Field | Type | Rule |
|-------|------|------|
| `schema` | string | Always `jsonl_manifest_v1` |
| `packet_id` | string | `T1-EXT-CONTRACT-DRAFT-001` |
| `track` | string | `T1` |
| `status` | string | `DRAFT_AWAITING_AUTH` until AUTH is issued |
| `lindhard_head` | string | Commit SHA of the Lindhard source of the record |
| `keldysh_checkpoint_sha` | string | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| `artifact_sha256` | string | Sealed Dual-Res hash when the record cites the seal; otherwise `"n/a"` |
| `label` | string | One of `HEDIN_SK_BASELINE`, `SMOKE_OUTER_PARQUET`. `PHYSICS_SC` is forbidden |
| `alpha` | number | `0.35` for Hedin baseline; `1.0` for Parquet smoke |
| `r_mix_G` | number or `"n/a"` | Hedin Mix residual. `"n/a"` on `SMOKE_OUTER_PARQUET` |
| `r_mix_D` | number or `"n/a"` | Hedin Mix residual. `"n/a"` on `SMOKE_OUTER_PARQUET` |
| `r_schur` | number or `"n/a"` | Algebraic residual. `"n/a"` on `HEDIN_SK_BASELINE` |
| `r_parquet_axb` | number or `"n/a"` | Algebraic residual. `"n/a"` on `HEDIN_SK_BASELINE` |
| `physics_sc_claimed` | boolean | Always `false` |
| `lindhard_jellium_dual_used` | integer | Always `0` |
| `dualres_reads` | integer | Always `0` |
| `production_ion_mass_ratio` | number | `1836.15267343` |
| `fe_jellium_mass_ratio_context` | number | `1.0253994604769835e+05` |
| `direct_cmake_header_linking` | string | Always `forbidden` |
| `dual_res_equivalence_claim` | string | Always `forbidden` |

### 4.2 Label firewall

1. `HEDIN_SK_BASELINE` records Mix `r_mix_G` / `r_mix_D`. `r_schur` and `r_parquet_axb` are `"n/a"`.
2. `SMOKE_OUTER_PARQUET` records algebraic `r_schur` / `r_parquet_axb`. `r_mix_G` and `r_mix_D` are `"n/a"`.
3. Do not merge Mix and algebraic residuals into one number.
4. `r_schur < 1e-8` is a smoke algebraic gate. It is not SC success.
5. `physics_sc_claimed` stays `false` on every line.
6. A draft manifest line is not Keldysh ingest. AUTH-K3 stays OPEN.

### 4.3 Draft sample lines

These lines reuse M3 smoke measurements as a schema illustration. They are not a live AUTH-K11 exchange.

```json
{"schema":"jsonl_manifest_v1","packet_id":"T1-EXT-CONTRACT-DRAFT-001","track":"T1","status":"DRAFT_AWAITING_AUTH","lindhard_head":"86b491991d9e0f44a22e1a71ce1ae9bc0e501086","keldysh_checkpoint_sha":"b6a6be91da0430a487e3dbe306dab7888469d7fe","artifact_sha256":"a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6","label":"HEDIN_SK_BASELINE","alpha":0.35,"r_mix_G":0.15449111937785096,"r_mix_D":0.33011115084062448,"r_schur":"n/a","r_parquet_axb":"n/a","physics_sc_claimed":false,"lindhard_jellium_dual_used":0,"dualres_reads":0,"production_ion_mass_ratio":1836.15267343,"fe_jellium_mass_ratio_context":1.0253994604769835e+05,"direct_cmake_header_linking":"forbidden","dual_res_equivalence_claim":"forbidden"}
{"schema":"jsonl_manifest_v1","packet_id":"T1-EXT-CONTRACT-DRAFT-001","track":"T1","status":"DRAFT_AWAITING_AUTH","lindhard_head":"86b491991d9e0f44a22e1a71ce1ae9bc0e501086","keldysh_checkpoint_sha":"b6a6be91da0430a487e3dbe306dab7888469d7fe","artifact_sha256":"a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6","label":"SMOKE_OUTER_PARQUET","alpha":1.0,"r_mix_G":"n/a","r_mix_D":"n/a","r_schur":0.0,"r_parquet_axb":5.5511151231257827e-17,"physics_sc_claimed":false,"lindhard_jellium_dual_used":0,"dualres_reads":0,"production_ion_mass_ratio":1836.15267343,"fe_jellium_mass_ratio_context":1.0253994604769835e+05,"direct_cmake_header_linking":"forbidden","dual_res_equivalence_claim":"forbidden"}
```

---

## 5. T1 approval record mapping

The live template is [`open_questions.md`](open_questions.md) §1.2. This draft maps the T1 tickets onto that template. Blank approver fields mean AUTH is not issued.

| Field | AUTH-K1 draft | AUTH-K3 draft | AUTH-K11 draft |
|-------|---------------|---------------|----------------|
| `ticket_id` | `AUTH-K1` | `AUTH-K3` | `AUTH-K11` |
| `track` | `T1` | `T1` | `T1` |
| `scope` | External contract and artifact boundary for packet `T1-EXT-CONTRACT-DRAFT-001` | Explicit external ingest of Lindhard outputs or smokes. No direct source injection | Artifact / schema manifest exchange using `jsonl_manifest_v1`. Direct CMake header linking excluded |
| `checkpoint_sha` | `b6a6be91da0430a487e3dbe306dab7888469d7fe` | same | same |
| `artifact_sha256` | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` | same, citation only | same, citation only |
| `run_id_or_expiry` | `n/a` on this draft | `n/a` on this draft | `n/a` on this draft |
| `approved_by` | *(blank — AUTH not issued)* | *(blank — AUTH not issued)* | *(blank — AUTH not issued)* |
| `date_kst` | *(blank — AUTH not issued)* | *(blank — AUTH not issued)* | *(blank — AUTH not issued)* |
| `physics_sc_claimed` | `false` | `false` | `false` |
| `notes` | Does not set `lindhard_jellium_dual_used=1`. `dualres_reads=0` | Does not write Keldysh `src/` | Does not link Phase 1 headers into Keldysh CMake |

A filled mapping table is still a draft until the user states AUTH and the approval record is completed.

---

## 6. Fact / Inference / Proposal

**Fact.** This packet is `DRAFT_AWAITING_AUTH`. AUTH-K1, AUTH-K3, and AUTH-K11 remain OPEN. Guards held: `lindhard_jellium_dual_used=0`, `dualres_reads=0`, `physics_sc_claimed=false`. Dual-Res seal is cited read-only.

**Inference.** A later T1 exchange would use `jsonl_manifest_v1` and keep Mix and algebraic residuals on separate fields. That exchange is not authorized by this file.

**Proposal.** Do not execute AUTH-K1 / AUTH-K3 / AUTH-K11 until a separate approval record is issued. Do not push this branch from this draft.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No direct CMake linking of Phase 1 headers into Keldysh.
- No source injection into Keldysh.
- This draft does not close AUTH-K1–AUTH-K12.
