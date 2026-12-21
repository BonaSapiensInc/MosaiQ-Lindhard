# Phase 1 port — remaining open questions ledger

**Status:** Consolidation of remaining OPEN items from [`open_questions.md`](open_questions.md). Not an AUTH close. Not a PHYSICS / SC promotion.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`remaining_gates_and_preimpl_checklist.md`](remaining_gates_and_preimpl_checklist.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md)  
**Branch:** `feat/lindhard-phase1-port`  
**HEAD at this record:** `c5e89034925f3f7799b21a61f0efd9670f2523cc`  
**Anchor:** `ddcc132c37b9970d01c8409964bb3873f8cb06cd`  
**Authored:** 2026-12-21

---

## 0. Scope

This ledger consolidates what remains open after the T1 / T2 drafts, the Q-μ pre-block record, and the S5–S8 regression smoke note.

Live AUTH definitions stay owned by [`open_questions.md`](open_questions.md). This file does not edit that ledger, `governance_lock.md`, `src/`, `tests/`, or Keldysh.

A draft, dry validation, smoke pass, or this consolidation does not close a ticket.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this record | `c5e89034925f3f7799b21a61f0efd9670f2523cc` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Earlier local observed Keldysh `origin/main` | `ba90e76d2c3f5735cab541086a2921644c13361f` |
| Current local observed Keldysh `origin/main` / HEAD | `c661a8c6450a693f4c5ffe38c21665b7ed9866da` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Later local `origin/main` values and the dirty working tree do not replace that checkpoint.

`MosaiQ-Lindhard` and `MosaiQ-Keldysh` stay strictly separate. Cross-project invocation is limited to explicit external calls and contracts. Dual-Res means all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. AUTH tickets — all OPEN

Checkpoint `b6a6be91`: `authorized=0`, AUTH=NONE.

| Track | ID | Item | Status |
|-------|----|------|--------|
| T1 | **AUTH-K1** | External contract and artifact boundary changes | OPEN |
| Remaining | **AUTH-K2** | Lifecycle changes beyond read-only inspection for the sealed Dual-Res artifact | OPEN |
| T1 | **AUTH-K3** | Explicit external ingest of Lindhard outputs or smokes into Keldysh. No direct source injection | OPEN |
| T2 | **AUTH-K4** | Spin-channel ownership changes for Keldysh `chi_spin_retarded`. Jellium fill forbidden | OPEN |
| T2 | **AUTH-K5** | Opening Keldysh `spin_polarized=1` and KBE `n_spin=1` | OPEN |
| Remaining | **AUTH-K6** | Explicit external comparison or benchmark contracts between `Π₄` / 676 and Lindhard smokes | OPEN |
| T2 | **AUTH-K7** | Spin-block `spin_degeneracy=2` reapplication policy changes | OPEN |
| Remaining | **AUTH-K8** | Top-level PHYSICS PASS / `gaps_closed` / `production_d_pi_closed_claimed` promotion | OPEN |
| Remaining | **AUTH-K9** | Initiating `src/quarkyon/` or Doc 30 modules | OPEN |
| Remaining | **AUTH-K10** | Initiating Doc 31 propagator transfer or Hodge embed | OPEN |
| T1 | **AUTH-K11** | Artifact / schema manifest exchange for external contract verification. Excludes direct CMake linking of Phase 1 headers into Keldysh | OPEN |
| Remaining | **AUTH-K12** | New AUTH-gated live runs beyond the sealed `0o444` artifact | OPEN |

Recorded but non-closing:

| Track | Record | Ticket effect |
|-------|--------|---------------|
| T1 | [`t1_external_contract_packet_draft.md`](t1_external_contract_packet_draft.md) | AUTH-K1 / K3 / K11 remain OPEN |
| T1 | [`t1_jsonl_manifest_v1_validation_note.md`](t1_jsonl_manifest_v1_validation_note.md) | Dry 62/62. AUTH-K11 remains OPEN |
| T2 | [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) | AUTH-K4 / K5 / K7 remain OPEN |
| T2 | [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md) | `DRAFT_AWAITING_AUTH`. AUTH-K4 / K5 / K7 remain OPEN |
| Remaining | [`remaining_gates_and_preimpl_checklist.md`](remaining_gates_and_preimpl_checklist.md) | AUTH-K6 / K8 / K9 / K10 / K12 remain OPEN. AUTH-K2 also OPEN |

`lindhard_jellium_dual_used=1` sits **outside** the AUTH table. It remains a permanent non-equivalence guard. Held values stay `lindhard_jellium_dual_used=0` and `dualres_reads=0`.

Close condition: the user states the matching AUTH explicitly, and the scope matches the ticket ID.

---

## 3. Q-μ1–Q-μ7 — recorded, not a full ladder pass

Q-μ1–Q-μ7 are measured in [`q_mu_preblock_record.md`](q_mu_preblock_record.md). `Phase1KkPrecisionLadder` checks those rules in code. The S5–S8 re-run kept that gate passing.

| ID | Measured rule | Status |
|----|---------------|--------|
| **Q-μ1** | Per-species reduced `|ξ_±² − γ|`. Absolute `ω` / `μ` logged from that species `E_F` | Recorded and ladder-checked |
| **Q-μ2** | `δ_μ = 0.05` on `|ξ_±² − γ|`, independent of `T` | Recorded and ladder-checked |
| **Q-μ3** | Reject `q=0` first, then apply `δ_μ` | Recorded and ladder-checked |
| **Q-μ4** | Two absolute windows at `ζ=0.05`. One window at `ζ=0` | Recorded and ladder-checked |
| **Q-μ5** | Keep per-species windows. Default electron `ω` on the ion reduced axis is unblocked. Overlap logged | Recorded and ladder-checked |
| **Q-μ6** | Evaluation-point pre-block. KK nodes retained | Recorded and ladder-checked |
| **Q-μ7** | Same `δ_μ=0.05` predicate on `T=0` `pole_only` | Recorded and ladder-checked |

This is an engineering pre-block record. It is not a full low-T ladder physics pass and not PHYSICS / SC. AUTH-K1–AUTH-K12 remain OPEN.

---

## 4. §3 open items

These items remain listed in [`open_questions.md`](open_questions.md) §3.

| ID | Question | Current held note |
|----|----------|-------------------|
| **Q-Fe1** | Input values for polarization `ζ`, exchange splitting `Δ`, and majority/minority occupancy | Keep as input parameters. Do not plant measured or literature numbers as closed physics. Hodge MH-06 is unpolarized 4s `Z=2` |
| **Q-Fe2** | Fe atomic-mass constant | Report calculation `55.845 × 1836.15267343`. Phase 1 headers currently hold `fe_atomic_mass_u=55.845` beside production `1836.15267343`. This ledger does not close the constant-source ticket |
| **Q-Fe3** | Whether to use Hodge `r_s≈2.1169` as a density seed | Held as density only. Separate from spin occupancy |
| **Q-N1** | Jellium-bubble definition of continuum Parquet `s/t/u` | 676 channel names only. Device GE forbidden. Continuum smoke passage does not close the definition ticket |
| **Q-WT1** | Continuum WT `q=0` limit and `q_floor` | Design together with the Stage 0 `q=0` ban. WT remains diagnostic / projection off in Phase 1 smokes |
| **Q-EP1** | Fe ion dual-ω window | Phase 1 default remains Migdal on the electron window. dual-ω is recorded only |
| **Q-BR1** | Local Keldysh `origin/main` versus checkpoint `b6a6be91` | Reference stays `b6a6be91`. Earlier local observation was `ba90e76`. Current local observation is `c661a8c`. Dirty tree is ignored as reference truth |
| **Q-DR1** | Whether a two-fermion jellium port can stand in for Dual-Res | Locked no. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation |

---

## 5. Fact / Inference / Proposal

**Fact.** AUTH-K1–AUTH-K12 remain OPEN. `lindhard_jellium_dual_used=1` remains outside AUTH as a permanent non-equivalence guard, with held value `0`. Q-μ1–Q-μ7 are recorded and ladder-checked. §3 items Q-Fe1, Q-Fe2, Q-Fe3, Q-N1, Q-WT1, Q-EP1, Q-BR1, and Q-DR1 remain listed. Keldysh dirty porcelain observed **48**. Dual-Res seal held. `physics_sc_claimed=false`. `dualres_reads=0`. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh.

**Inference.** T1 / T2 drafts and S5–S8 smokes document Lindhard-internal boundaries. They do not move any AUTH ticket, and they do not convert Q-μ or §3 items into SC closure. Local Keldysh `origin/main` moving from `ba90e76` to `c661a8c` is an observation. The checkpoint remains `b6a6be91`.

**Proposal.** Keep AUTH-K1–AUTH-K12 OPEN. Keep §3 items open until a separate directive records them. Do not treat Q-μ as a full low-T ladder pass. Do not repair Keldysh from this track. Do not push this branch from this ledger.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- Q-μ pre-block is not a full low-T ladder physics pass.
- T1 / T2 drafts are not AUTH issuance or Keldysh ingest.
- No `quarkyon`. No Doc 31 transfer. No 676 Outer port.
- No Keldysh writes, reverts, or cleans.
- This ledger does not close AUTH-K1–AUTH-K12 or §3 Q items.
- This document set alone does not open `src/` / `tests/` / CMake.
