# Phase 1 port — T3 hold / non-approval packet

**Status:** `HELD` / `NON-APPROVED`. T3 tickets remain OPEN. Not an AUTH close. Not a PHYSICS / SC promotion.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`remaining_open_questions_ledger.md`](remaining_open_questions_ledger.md) · [`remaining_gates_and_preimpl_checklist.md`](remaining_gates_and_preimpl_checklist.md)  
**Track:** `T3`  
**Authored:** 2026-12-21

---

## 0. Packet header

| Field | Value |
|-------|-------|
| `packet_id` | `T3-HOLD-NON-APPROVAL-001` |
| `track` | `T3` |
| `status` | `HELD` / `NON-APPROVED` |
| `AUTH-K2` | OPEN. Dual-Res lifecycle beyond read-only inspection. HELD |
| `AUTH-K6` | OPEN. `Π₄` / 676 comparison or benchmark contracts. HELD |
| `AUTH-K8` | OPEN. PHYSICS PASS / SC promotion. HELD |
| `AUTH-K9` | OPEN. `src/quarkyon/` / Doc 30. HELD |
| `AUTH-K10` | OPEN. Doc 31 transfer / Hodge embed. HELD |
| `AUTH-K12` | OPEN. New live runs past sealed `0o444`. HELD |
| Close condition | Explicit user AUTH whose scope matches the ticket ID. This packet does not close a ticket |

T1 is `AUTH-K1` / `AUTH-K3` / `AUTH-K11`. T2 is `AUTH-K4` / `AUTH-K5` / `AUTH-K7`. T3 is the remaining hold set: `AUTH-K2`, `AUTH-K6`, `AUTH-K8`, `AUTH-K9`, `AUTH-K10`, `AUTH-K12`.

This packet is a non-approval determination. It excludes T3 from the current approval package. It does not issue AUTH and does not record an approver.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this record | `9d53a1de66a70d4d582ba17ffb6616dc077a0a7d` |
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

Checkpoint `b6a6be91`: `authorized=0`, AUTH=NONE.

---

## 2. Why each T3 ticket is excluded

| ID | Exclusion from the current approval package | Held lock |
|----|-----------------------------------------------|-----------|
| **AUTH-K2** | Dual-Res lifecycle beyond read-only inspection. The sealed artifact stays an audit anchor. Opening, rewriting, chmod, reseal, or production consumption is outside this package | sha256 `a72071c7…8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. `dualres_reads=0` |
| **AUTH-K6** | Explicit external comparison or benchmark contracts between `Π₄` / 676 and Lindhard smokes. Continuum Phase 1 smokes are not a 676 / Dual-Res `Π₄` contract. Device Outer, `norb==8`, and Dual-Res `Π₄` stay unported | No 676 Outer port. Continuum `norb=1` |
| **AUTH-K8** | Top-level PHYSICS PASS / `gaps_closed` / `production_d_pi_closed_claimed` promotion. Smoke residuals, including `r_schur`, are engineering records | `physics_sc_claimed=false`. Checkpoint stamps stay unpromoted |
| **AUTH-K9** | Initiating `src/quarkyon/` or Doc 30 modules. Design-Only. Creation and dependence remain forbidden | `src/quarkyon/` stays absent |
| **AUTH-K10** | Initiating Doc 31 propagator transfer or Hodge embed. Transfer land / Hodge embed is not a Phase 1 smoke result | No Transfer land claim |
| **AUTH-K12** | New AUTH-gated live runs beyond the sealed `0o444` artifact. After the deadline, AUTH=NONE. The sealed Dual-Res stays read-only | `dualres_reads=0`. No new live Dual-Res run |

S5–S8 smoke passage does not move any T3 ticket. T1 / T2 drafts also leave T3 untouched.

---

## 3. Non-equivalence guard outside AUTH

`lindhard_jellium_dual_used=1` is **not** an AUTH ticket and is **not** part of T3.

It remains a permanent non-equivalence guard: two-fermion jellium is not Dual-Res and is not a substitute for all-electron core / core-valence / valence k-mesh separation.

Held values:

| Guard | Held value |
|-------|------------|
| `lindhard_jellium_dual_used` | `0` |
| `dualres_reads` | `0` |
| `dual_res_equivalence_claim` | `forbidden` |

AUTH-K1 covers external contract and artifact boundary changes. AUTH-K2 covers Dual-Res lifecycle beyond read-only inspection. Neither ticket is closed by this hold packet.

---

## 4. Fact / Inference / Proposal

**Fact.** T3 tickets AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, and AUTH-K12 remain OPEN, HELD, and NON-APPROVED. This packet excludes them from the current approval package. `lindhard_jellium_dual_used=1` stays outside AUTH, with held value `0`. Keldysh dirty porcelain observed **48**. Dual-Res seal held. `physics_sc_claimed=false`. `dualres_reads=0`. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh.

**Inference.** Holding T3 keeps Dual-Res lifecycle, 676 / `Π₄` comparison contracts, PHYSICS stamps, quarkyon / Doc 30, Doc 31 transfer, and new Dual-Res live runs outside the current package. T1 / T2 drafts and S5–S8 smokes do not convert those holds into approval.

**Proposal.** Keep T3 HELD / NON-APPROVED / OPEN. Do not issue AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, or AUTH-K12 from this packet. Do not set `lindhard_jellium_dual_used=1`. Do not repair Keldysh. Do not push this branch from this packet.

---

## 5. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No 676 Outer port. No `quarkyon`. No Doc 31 transfer.
- T3 is not approved.
- This packet does not close AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, AUTH-K12, or AUTH-K1–AUTH-K12.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
