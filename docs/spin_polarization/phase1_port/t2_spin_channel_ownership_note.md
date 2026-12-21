# Phase 1 port — T2 spin/channel ownership audit note

**Status:** Read-only audit memo. Not an AUTH close. Not a `src/` / `tests/` authorization.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`../00_design_plan.md`](../00_design_plan.md)  
**Track:** `T2`  
**Authored:** 2026-12-21

---

## 0. Scope

This note records the read-only T2 audit of spin/channel ownership tickets `AUTH-K4`, `AUTH-K5`, and `AUTH-K7` at Lindhard HEAD `267e3ddf0847317954d6d8ae2367ef972a8fa0f7`.

T2 is Keldysh-internal / Stage-owned spin-channel policy. It is separate from T1 (`AUTH-K1` / `AUTH-K3` / `AUTH-K11`). A memo or smoke pass does not close a ticket.

---

## 1. Branch and checkpoint anchors

| Anchor | Value |
|--------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at audit | `267e3ddf0847317954d6d8ae2367ef972a8fa0f7` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` | `ba90e76d2c3f5735cab541086a2921644c13361f` |
| Keldysh dirty count | **47**. Read-only |
| Push | None |
| Merge into `main` | None |

Reference truth for Keldysh remains **`b6a6be91` plus the sealed Dual-Res**. Local `ba90e76` and the dirty tree do not replace that checkpoint.

---

## 2. Isolation guards

| Guard | Value |
|-------|-------|
| `project_separation` | `strict_external_only` |
| `direct_cmake_header_linking` | `forbidden` |
| `keldysh_src_injection` | `forbidden` |
| `dual_res_equivalence_claim` | `forbidden` |
| `lindhard_jellium_dual_used` | `0` |
| `dualres_reads` | `0` |
| `physics_sc_claimed` | `false` |
| `production_ion_mass_ratio` | `1836.15267343` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Public bridge | `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` unchanged |
| `evaluate_lindhard` | Signature unchanged |

---

## 3. Sealed Dual-Res audit anchor

| Item | Value |
|------|-------|
| File | `MosaiQ-Keldysh/artifacts/22_38_qft_dualres_8x8x8_sealed.h5` |
| sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| mode | `0o444` |
| mtime | `2026-11-18 23:03:58 KST` |
| Access | Read-only citation. `dualres_reads=0` |

This audit does not open, copy, reseal, or consume Dual-Res. Dual-Res remains Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 4. Audit coverage

| Surface | Result |
|---------|--------|
| `docs/spin_polarization/phase1_port/` | AUTH-K4 / K5 / K7 cited. Port docs forbid filling `chi_spin_retarded`, opening `spin_polarized=1`, and promoting Phase 1 smokes into those Keldysh slots |
| `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` | Public bridge exposes Fermi–Dirac, `η≡0` divided difference, CPV, and sinc Hilbert only |
| Public-bridge symbols | `chi_spin_retarded`, `spin_polarized`, `n_spin`, and `spin_degeneracy` are **absent** |
| Keldysh `b6a6be91` headers | Read-only. `MosaiqHdf5Io.hpp` and `BlochAePi.hpp` hold the Keldysh-owned spin objects |
| Phase 1 headers | No `chi_spin_retarded` / `spin_polarized` / `n_spin` / `spin_degeneracy` |

Stage 0 card §1, the Stage 1 `g_s` table, and Stage 2–5 Exit remain in `docs/spin_polarization/`. This note cites them. It does not rewrite them.

---

## 5. Per-ticket findings

### 5.1 AUTH-K4 — `chi_spin_retarded`

| Item | Finding |
|------|---------|
| Status | **OPEN** |
| Owner | Keldysh / Stage design |
| Ticket text | Spin-channel ownership changes for Keldysh `chi_spin_retarded`. Jellium fill remains forbidden |
| Port docs | `README.md`, `governance_lock.md`, `roadmap.md` §7.2, `grok_port_report.md` forbid filling with jellium SCR/Hedin |
| Public bridge | Symbol absent |
| Keldysh checkpoint | `src/io/MosaiqHdf5Io.hpp` holds `chi_spin_retarded`. Stage design records inspected exports as a zero matrix |
| `src/` / `tests/` | This OPEN ticket does **not** authorize edits |

### 5.2 AUTH-K5 — `spin_polarized=1` and KBE `n_spin=1`

| Item | Finding |
|------|---------|
| Status | **OPEN** |
| Owner | Keldysh |
| Ticket text | Opening Keldysh `spin_polarized=1` and KBE `n_spin=1`. Currently 0 |
| Checkpoint defaults | `MosaiqHdf5Io.hpp`: `spin_polarized{0}`, HDF5 metadata `n_spin{1}` |
| Design-plan rule | `spin_polarized=0` means stepper `n_spin=2`. Lindhard has no matching flag |
| Port docs | `roadmap.md` §7.2: Phase 1 smokes must not raise `spin_polarized=1` |
| Public bridge | Symbols absent |
| `src/` / `tests/` | This OPEN ticket does **not** authorize edits |

Phase 1 Fe jellium majority/minority channels do not open Keldysh `spin_polarized=1` or KBE `n_spin=1`.

### 5.3 AUTH-K7 — `spin_degeneracy=2` reapplication

| Item | Finding |
|------|---------|
| Status | **OPEN** |
| Owner | Stage 1 `g_s` table |
| Ticket text | Spin-block `spin_degeneracy=2` reapplication policy changes |
| Checkpoint object | `BlochAeDualResAePi4Options::spin_degeneracy{2.0}` in `src/physics/BlochAePi.hpp`, applied outside `lindhard_static_divided_difference` |
| Stage 1 rule | Charge / `Π₄` assembler owns `×2`. Spin blocks must not inherit `spin_degeneracy=2`. Do not add `g_s` to `evaluate_lindhard` |
| Port docs | AUTH-K7 cited in `open_questions.md`, `m1_ctest_gates_record.md`, `grok_port_report.md` |
| Public bridge | `spin_degeneracy` absent |
| `src/` / `tests/` | This OPEN ticket does **not** authorize edits |

---

## 6. OPEN confirmation

`AUTH-K4`, `AUTH-K5`, and `AUTH-K7` remain **OPEN**.

They do not authorize:

- `src/` edits
- `tests/` edits
- public-bridge or `evaluate_lindhard` changes
- Keldysh writes
- filling `chi_spin_retarded`
- opening `spin_polarized=1` or KBE `n_spin=1`
- reapplying `spin_degeneracy=2` onto spin blocks

AUTH-K1–AUTH-K12 remain OPEN. This memo does not close any ticket.

---

## 7. Fact / Inference / Proposal

**Fact.** The read-only T2 audit at HEAD `267e3ddf0847317954d6d8ae2367ef972a8fa0f7` found AUTH-K4, AUTH-K5, and AUTH-K7 OPEN. The four spin symbols are absent from `CausalPrimitives.hpp`. Checkpoint headers keep those objects Keldysh-owned. Guards held: `lindhard_jellium_dual_used=0`, `dualres_reads=0`, `physics_sc_claimed=false`.

**Inference.** Phase 1 continuum Fe channels remain Lindhard-local. They do not own Keldysh spin metadata, KBE `n_spin`, `Π₄` `spin_degeneracy`, or `chi_spin_retarded`.

**Proposal.** Keep T2 tickets OPEN. Do not edit `src/`, `tests/`, public headers, or Keldysh from this note. Do not push this branch from this memo.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No `chi_spin_retarded` fill.
- No `spin_polarized=1` or KBE `n_spin=1` open.
- No `spin_degeneracy=2` reapplication onto spin blocks.
- This note does not close AUTH-K4, AUTH-K5, AUTH-K7, or AUTH-K1–AUTH-K12.
