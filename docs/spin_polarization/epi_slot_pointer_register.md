# EPI slot pointer register

**Status:** `SCHEMA_PASS_ONLY` / `NON_PROMOTING`. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. `auth_k6_evidence=false`. `epi_coupled=false`.<br>
**Channel:** Oculus.<br>
**Base:** `257e49ae70ccaf3bd55c34b90d080012770b4b7e`<br>
**Authored:** 2026-12-29

This document registers off-repository seals. It does not release `HOLD_UNRESOLVED`, couple EPI, or promote a baseline.

## Archive chain

Archives sit under `MosaiQ-Lindhard-archive/num_r0_h1_h3_integration/`.

| Archive | `SHA256SUMS` sha256 |
|---------|---------------------|
| `two_fermion_plasma_memo_rev6/` | `beb5110d35cf0f876069c1e273b4b694dcc6a631f9325753f1608bc8ae01d636` |
| `moriya_scr_mode_coupling_diag_v1/` | `05ee97d789d8ee79e8db96d98dda1e5f2a778fed8f4d1f6d0a01b5759b1964e7` |
| `moriya_scr_mode_coupling_diag_v2/` | `e5e4e37cbff55128239cbe00fbe06a6423236e763f4f979cb9187823c2b67d4b` |
| `moriya_scr_diag_v2_root_cause/` | `64a717a9e5630c1ea7fd40353c188e7089ad6a470631808ef4365025571ebe6a` |
| `moriya_scr_diag_v3_ab_audit/` | `8593dea1b96ff2615a90b3627363f51d967f1243b58b9fa3e1b1f45227a24c83` |
| `moriya_scr_diag_v3_fp256_oracle/` | `970b92c898013d4d1788bde40bd5ecbcde0ff9d93b725de534a1c63e9d0656e1` |
| `moriya_scr_diag_v3_fp256_oracle_v2/` | `e29b85da9b0716aa5cdcfe98da4e2f3f43af8c8e5b94c846a58455c72031e230` |
| `moriya_scr_diag_v3_redef_audit/` | `dab1af0a84c4ab8d7b13efa6ea66b09dfececa7f8b6c3d781406c9101b5a3fff` |
| `epi_parquet_kbe_offline_diag/` | `49a90ce02437708d3994369356ebeb263b61f91d91812fddd6adba042da8f795` |
| `epi_slot_evidence_audit/` | `eb6bd15b86ea544b44e4f7ca6172789841782917fe33249ed7c6e1d170a02e71` |
| `epi_slot_chain_audit/` | `d37802e06d2598191a32883c0b5288d6775dad139348bcaaa61970c8bbe9b052` |
| `epi_slot_evidence_audit_v2/` | `ed031d60c908037448819483c15ad9f57fca353352558bf760a7181eb4d6f172` |

Code commit `98e2524d1d6f7e14b0283093c918aaf3c62337aa`. Baseline `standard_rpa_baseline_v1` `11369ccf80efb5f75e6067aab4d1be62b0e7913f50119008fa0bbb39d64005f3`, H4 `FIXED`.

## Register

- The v2 schema check is `SCHEMA_PASS_ONLY` / `NON_PROMOTING`.
- Original `epi_slot_evidence_audit` `eb6bd15b86ea544b44e4f7ca6172789841782917fe33249ed7c6e1d170a02e71` is unmodified.
- Chain audit `epi_slot_chain_audit` `d37802e06d2598191a32883c0b5288d6775dad139348bcaaa61970c8bbe9b052` is unmodified.
- Emergent Phonon Candidate remains `HOLD_UNRESOLVED`.
- Absence of `previous_sha256sums` on the seven SCR `report.json` files is `SCHEMA_KEY_ABSENT(NOT_DRIFT)`.

## Held states

P3 `EMPTY(BLOCKED)`. P6-3 and P6-4 `BLOCKED`. P5-8 `"n/a"`. MosaiQ-Keldysh `EXCLUDED`. `dualres_reads=0`. Locks: `FP256=OPT_IN_ALLOWED`, `review=LIFTED`, `allow_promote=0`, `B_res=UNADOPTED`, `Q-mu=HOLD`, `physics_sc_claimed=false`.

## Revert pointer

- `revert_commit_sha`: `PENDING_NOT_EXECUTED`
- Rollback command for `263824d4439f76beaeaf1fd8bfbb983d7f064fd5`: `git revert --no-edit 263824d4439f76beaeaf1fd8bfbb983d7f064fd5`

## Lindhard.cpp blobs

`simulator/src/engine/Lindhard.cpp` blob on main `257e49a` is `5ddd33d81c7df8a9183e31074fe3b4a0c4dbf9c2`. The same path on `f5246d9` and `98e2524` is `3dd8d9ef4212905025e6f9395e40f34132a50156`. The diff is `+127/-0`. The added path is cancellation-avoidance only. Sign and normalization are unchanged.

## KbeBoundary Phase 1 lock

`simulator/include/mosaiq/lindhard/phase1/KbeBoundary.hpp` refuses the `TwoTimeContour` stepper with `Phase 1 disallows the TwoTimeContour stepper`. This Phase 1 lock is separate from unimplemented FDT, `Phi_rem`, and causality.
