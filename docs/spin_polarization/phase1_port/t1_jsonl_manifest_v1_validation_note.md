# Phase 1 port — T1 `jsonl_manifest_v1` dry validation note

**Status:** Engineering record of a dry/isolated schema check. Not an AUTH-K11 exchange. Not a PHYSICS / SC promotion.  
**Parents:** [`README.md`](README.md) · [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md) · [`open_questions.md`](open_questions.md)  
**Authored:** 2026-12-21

---

## 0. Scope

This note records the dry 62/62 validation of the §4.3 sample lines in [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md) against the §4.1 `jsonl_manifest_v1` schema.

The check was in-memory. It did not write to Keldysh, did not modify CMake or public headers, and did not perform a live AUTH-K11 manifest exchange.

`AUTH-K11` remains **OPEN**. AUTH-K1–AUTH-K12 remain **OPEN**.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this record | `2cd35c1186b92786825de4010fb4d30aa9fc1c4b` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Draft `lindhard_head` on both sample lines | `86b491991d9e0f44a22e1a71ce1ae9bc0e501086` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime | `0o444`, `2026-11-18 23:03:58 KST` |
| `dualres_reads` | `0` |
| `lindhard_jellium_dual_used` | `0` |
| `physics_sc_claimed` | `false` |
| `direct_cmake_header_linking` | `forbidden` |
| `keldysh_src_injection` | `forbidden` |
| `dual_res_equivalence_claim` | `forbidden` |
| Push | None |

The draft sample `lindhard_head` is the recorded source SHA of the draft packet. It is not the current branch HEAD.

---

## 2. Step 1 Keldysh dirty-count observation

Read-only recheck immediately before this record:

| Observation | Value |
|-------------|-------|
| Keldysh dirty porcelain | **48** |
| Earlier locked observation | **47** |
| `artifacts/22_38_d4_live_work/` | Present, untracked, mtime `2026-12-21 17:25:33 KST` |
| `src/physics/SiliconAeA5OuterLoop.hpp` | Modified, mtime `2026-12-21 17:27:00 KST` |
| `src/physics/SiliconAeA5OuterLoop.cpp` | Modified, mtime `2026-12-21 17:27:10 KST` |
| Dual-Res sha256 / mode / mtime | Match the sealed values |
| Keldysh working tree | Not reverted, cleaned, or overwritten |

This Lindhard documentation track did not write those Keldysh paths.

---

## 3. Validation result

**Overall: PASS, 62/62.**

Sample lines:

1. `HEDIN_SK_BASELINE`: Mix residuals numeric; `r_schur` and `r_parquet_axb` are the JSON string `"n/a"`.
2. `SMOKE_OUTER_PARQUET`: Mix residuals are `"n/a"`; algebraic residuals numeric, including `r_schur=0.0` and `r_parquet_axb=5.5511151231257827e-17`.

| Check | Result |
|-------|--------|
| Extract §4.3 sample lines (2 JSON objects) | PASS |
| JSON parse, both lines | PASS |
| All §4.1 required fields present; no extra fields | PASS |
| `schema=jsonl_manifest_v1`, `packet_id=T1-EXT-CONTRACT-DRAFT-001`, `track=T1`, `status=DRAFT_AWAITING_AUTH` | PASS |
| `lindhard_head=86b491991d9e0f44a22e1a71ce1ae9bc0e501086` | PASS |
| `keldysh_checkpoint_sha=b6a6be91da0430a487e3dbe306dab7888469d7fe` | PASS |
| `artifact_sha256=a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` | PASS |
| Label is `HEDIN_SK_BASELINE` or `SMOKE_OUTER_PARQUET` | PASS |
| `PHYSICS_SC` forbidden | PASS |
| `alpha` `0.35` / `1.0` | PASS |
| Residual types: number or `"n/a"` | PASS |
| Hedin Mix numeric; algebraic `"n/a"` and not numeric `0` | PASS |
| Parquet Mix `"n/a"` and not numeric `0`; algebraic numeric | PASS |
| Residuals not merged across labels | PASS |
| `physics_sc_claimed` boolean `false` | PASS |
| Parquet `r_schur=0.0` is not SC | PASS |
| `lindhard_jellium_dual_used=0`, `dualres_reads=0` | PASS |
| `production_ion_mass_ratio=1836.15267343` | PASS |
| `fe_jellium_mass_ratio_context=1.0253994604769835e+05` | PASS |
| `direct_cmake_header_linking=forbidden` | PASS |
| `dual_res_equivalence_claim=forbidden` | PASS |

`keldysh_src_injection=forbidden` is a lock, not a §4.1 sample field. It was absent from the sample lines and left untouched.

---

## 4. Fact / Inference / Proposal

**Fact.** Both draft sample lines validated 62/62 against `jsonl_manifest_v1`. `"n/a"` residual isolation held. `AUTH-K11` remains OPEN. Step 1 observed Keldysh dirty count **48**. Dual-Res seal held. `physics_sc_claimed=false`. `dualres_reads=0`.

**Inference.** The draft schema can carry Hedin Mix residuals and Parquet algebraic residuals without merging them or raising `PHYSICS_SC`. This is not a live AUTH-K11 exchange and not Keldysh ingest.

**Proposal.** Keep AUTH-K11 OPEN. Do not ingest these sample lines into Keldysh from this dry record. Do not revert or clean the Keldysh working tree from this track. Do not push this branch from this note.

---

## 5. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Not a live AUTH-K11 manifest exchange.
- Not Keldysh source injection or CMake header linking.
- This note does not close AUTH-K1–AUTH-K12.
