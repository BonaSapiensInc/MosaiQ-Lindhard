# Phase 1 port — remaining gates and pre-implementation checklist

**Status:** Boundary summary. Not an AUTH close. Not an implementation authorization. Not PHYSICS / SC closure.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`roadmap.md`](roadmap.md)  
**Authored:** 2026-12-21

---

## 0. Scope

This note records remaining OPEN gates that are out of scope for Lindhard `src/` / `tests/` work and for SC closure, plus the lock checklist that must hold before any further S1–S8 code work.

AUTH-K1–AUTH-K12 remain **OPEN**. Live definitions are owned by [`open_questions.md`](open_questions.md). T1 (`AUTH-K1` / `AUTH-K3` / `AUTH-K11`) and T2 (`AUTH-K4` / `AUTH-K5` / `AUTH-K7`) are recorded separately and are also still OPEN.

This checklist does not open CMake, CTest, or code work by itself.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this record | `91d11315a336afb2786042f463b061209738f5f0` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` | `ba90e76d2c3f5735cab541086a2921644c13361f` |
| Keldysh dirty porcelain | **48** (earlier lock observation was **47**) |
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
| `evaluate_lindhard` | Signature unchanged |
| Push | None |

Keldysh working tree is read-only. This track does not revert, clean, or overwrite it.

---

## 2. Remaining OPEN gates

These tickets remain OPEN. None of them authorizes Lindhard `src/` or `tests/` edits, and none of them is SC closure.

| ID | Item | Why out of scope / non-authorizing |
|----|------|-------------------------------------|
| **AUTH-K6** | Explicit external comparison or benchmark contracts between `Π₄` / 676 and Lindhard smokes | Separate from the 676 / Dual-Res `Π₄` porting prohibition. Opening a comparison contract would still not port Device Outer, `norb==8`, or Dual-Res `Π₄` into Lindhard. Phase 1 smokes stay continuum. |
| **AUTH-K8** | Top-level PHYSICS PASS / `gaps_closed` / `production_d_pi_closed_claimed` promotion | Checkpoint stamps. `physics_sc_claimed=false`. Smoke residuals, including `r_schur`, are not PHYSICS PASS or SC. |
| **AUTH-K9** | Initiating `src/quarkyon/` or Doc 30 modules | Design-Only. `src/quarkyon/` creation and dependence remain forbidden. |
| **AUTH-K10** | Initiating Doc 31 propagator transfer or Hodge embed | Design-Only. Transfer land / Hodge embed is not a Phase 1 smoke result. |
| **AUTH-K12** | New AUTH-gated live runs beyond the sealed `0o444` artifact | After the deadline, AUTH=NONE. The sealed Dual-Res artifact stays read-only. `dualres_reads=0`. |

AUTH-K2 also remains OPEN and keeps Dual-Res lifecycle changes beyond read-only inspection out of scope.

---

## 3. Pre-implementation checklist before S1–S8 code work

Before any further S1–S8 code work, reconfirm:

| Check | Required observation |
|-------|----------------------|
| Branch | `feat/lindhard-phase1-port` |
| HEAD | Current branch HEAD recorded; no amend / rebase / `reset --hard` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | Default **OFF**. ON is local verification only |
| `evaluate_lindhard` | Signature locked. No spin / `I` / `λ` widening |
| Public bridge | `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` unchanged |
| Mass-ratio separation | Production `ion_mass_ratio=1836.15267343`. Fe mass lives only in the Phase 1 context (`M_Fe/m_e ≈ 1.0253994604769835e+05`) |
| `jsonl_manifest_v1` | Hedin Mix residuals and Parquet algebraic residuals stay isolated. `"n/a"` is not numeric `0`. `PHYSICS_SC` forbidden. Dry 62/62 record: [`t1_jsonl_manifest_v1_validation_note.md`](t1_jsonl_manifest_v1_validation_note.md) |
| Label firewall | `HEDIN_SK_BASELINE` vs `SMOKE_OUTER_PARQUET`. `physics_sc_claimed=false` |
| Keldysh RO | Checkpoint `b6a6be91`. Latest observed dirty porcelain **48**, versus the earlier lock observation **47**. Do not revert, clean, or overwrite Keldysh from this track |
| Dual-Res seal | sha256 `a72071c7…8f3b6`, mode `0o444`, mtime `2026-11-18 23:03:58 KST`. `dualres_reads=0` |
| Dual-Res meaning | All-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res |
| Isolation | `direct_cmake_header_linking=forbidden`. `keldysh_src_injection=forbidden`. `lindhard_jellium_dual_used=0` |
| Excluded paths | `cspell.json`, `scripts/__pycache__/`, `simulator/output/` |
| AUTH | AUTH-K1–AUTH-K12 remain OPEN until a matching ticket is explicitly opened |

S1–S8 passage, if later authorized, is still not PHYSICS / SC promotion.

---

## 4. Fact / Inference / Proposal

**Fact.** AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, and AUTH-K12 remain OPEN, as do AUTH-K1–AUTH-K12. Latest Keldysh dirty porcelain is **48**. Dual-Res seal held. `physics_sc_claimed=false`. `dualres_reads=0`. This note does not edit `src/`, `tests/`, `open_questions.md`, `governance_lock.md`, or Keldysh.

**Inference.** Remaining gates block 676 / `Π₄` comparison contracts, PHYSICS stamps, quarkyon / Doc 30, Doc 31 transfer, and new Dual-Res live runs. They do not convert Phase 1 smokes into SC closure. The Keldysh dirty-count change from 47 to 48 is an observation, not a Lindhard write.

**Proposal.** Keep remaining AUTH tickets OPEN. Reconfirm this checklist before any further S1–S8 code work. Do not repair Keldysh from this track. Do not push this branch from this note.

---

## 5. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No 676 Outer port. No `quarkyon`. No Doc 31 transfer.
- No Keldysh writes, reverts, or cleans.
- This checklist does not close AUTH-K1–AUTH-K12.
- This document set alone does not open `src/` / `tests/` / CMake.
