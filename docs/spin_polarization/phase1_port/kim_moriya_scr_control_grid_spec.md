# Phase 1 port — Kim–Moriya SCR control grid specification

**Status:** `DRAFT_GRID_SPEC`. Candidate SCR control grid for `KM-COMPARISON-RUN-PROTOCOL-001`. Not a comparison result. Not Moriya SCR closure. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_comparison_run_protocol.md`](kim_moriya_comparison_run_protocol.md) · [`kim_moriya_comparison_spec.md`](kim_moriya_comparison_spec.md) · [`../00_design_plan.md`](../00_design_plan.md)  
**Authored:** 2026-12-21

---

## 0. Spec header

| Field | Value |
|-------|-------|
| `spec_id` | `KM-SCR-CONTROL-GRID-SPEC-001` |
| Matching protocol | `KM-COMPARISON-RUN-PROTOCOL-001` |
| `status` | `DRAFT_GRID_SPEC` |
| Comparison run | Not executed by this document |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |

This file names a candidate SCR control grid for a later separately authorized Kim–Moriya comparison. It does not execute that comparison. Candidate numbers are cited from existing Stage 5 `ScrControlWindow` defaults and `Stage5ScrTest` conventions. They are not a Phase 1 run result.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this spec | `fd5932d8891a518d39b75c8204064461d9a6b34c` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Keldysh dirty porcelain | **49**. Untracked `artifacts/22_38_d5_live_work/`. Read-only. Not reverted, cleaned, or overwritten |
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
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN |
| T3 | `HELD` / `NON-APPROVED` |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Dimensionless units

Phase 1 comparison samples use reduced coordinates already used by the continuum smokes and the KK ladder:

| Quantity | Reduced unit | Notes |
|----------|--------------|-------|
| Momentum | `q_bar = q / k_{Fσ}` | Species-local `k_{Fσ}` from spin density. Not `fermi_wavevector_from_rs` |
| Frequency | `omega_bar = ω / E_{Fσ}` | Species-local `E_{Fσ}`. Electron and ion windows stay separate |
| Magnetization | `|ζ|` | Input parameter. Not a measured Fe moment |
| Floor | `q_floor` | Stage 0 floor `q_bar_floor = 1.0e-4` |

Absolute cutoffs used by Stage 5 tests remain caller-consistent: `q_c = 0.25 k_F` and `ω_c = 0.15 E_{F,min}` on the longitudinal path. This draft records the reduced form of those conventions.

---

## 3. Candidate SCR control grid

| Field | Candidate value | Source / rule |
|-------|-----------------|---------------|
| `q_c` | `q_bar_c = 0.25` | Stage 5 longitudinal test convention `q_c = 0.25 k_F`, reduced by `k_F` |
| `q_bar_max` | `1.0` | `ScrControlWindow` default. `O(1)` upper bound. Charge mesh to `50` is not SCR |
| `ω_c` | `omega_bar_c = 0.15` | Stage 5 longitudinal test convention `ω_c = 0.15 E_{F,min}`, reduced by `E_F` |
| `omega_bar_max` | `1.0` | `ScrControlWindow` default. Charge mesh `~30` is not SCR |
| `|ζ|` bound | `zeta_abs_max = 0.2` | `ScrControlWindow` default small-magnetization ceiling |
| Required cutoffs | `q_c > 0` and `ω_c > 0` | Omitting either forbids an SCR-control label |

A sample may carry an SCR-window label only if all of the following hold:

1. `q=0` was rejected first.
2. `q_bar >= q_floor`.
3. `q_floor <= q_bar <= q_c`.
4. `0 <= omega_bar <= ω_c`.
5. `|ζ| <= zeta_abs_max`.
6. `q_c <= q_bar_max` and `ω_c <= omega_bar_max`.

Otherwise the sample is labeled `outside SCR control`.

---

## 4. `q_floor` relation

| Rule | Value / holding |
|------|-----------------|
| `q=0` | Reject first. Not a grid point |
| `q_floor` | Stage 0 `1.0e-4`. Applied after rejection |
| Relation to `q_c` | `q_floor < q_c`. The candidate `q_bar_c=0.25` sits above the floor |
| Q-WT1 | Remains OPEN. Flooring is not Goldstone closure |

---

## 5. Smoke seeds and charge defaults

| Sample | Relation to candidate grid | Required label |
|--------|----------------------------|----------------|
| `q_bar=0.50`, `omega_bar=0.30` | `0.50 > 0.25` and `0.30 > 0.15` | `outside SCR control` |
| Smoke `|ζ|=0` or `0.05` | Inside `|ζ| <= 0.2`, but `q` / `ω` already breach the candidate cutoffs | Still `outside SCR control` |
| Charge defaults `q̄~50` / `ω̄~30` | Far above `q_bar_max=1.0` / `omega_bar_max=1.0` | Not Moriya. Not this grid. Label `outside SCR control` if evaluated |

Current Phase 1 smoke seeds are continuum engineering points. Naming this candidate grid does not move those seeds inside SCR control.

---

## 6. Non-claim

Every later output that uses this draft grid remains `plausibility_only`. A candidate SCR window is not Moriya SCR closure, not Kim–Moriya agreement, and not PHYSICS / SC. `physics_sc_claimed` stays `false`. `scr_lambda_default()` stays `0`.

This draft does not fill `chi_spin_retarded`, read Dual-Res, ingest into Keldysh, or repair Keldysh.

---

## 7. Fact / Inference / Proposal

**Fact.** This file records a draft candidate SCR control grid for `KM-COMPARISON-RUN-PROTOCOL-001`. Candidate reduced cutoffs are `q_bar_c=0.25`, `omega_bar_c=0.15`, `|ζ|` bound `0.2`, with `q_bar_max=1.0` and `omega_bar_max=1.0`. `q_floor=1.0e-4` applies after `q=0` rejection and sits below `q_c`. Smoke seeds `q_bar=0.50` / `omega_bar=0.30` are labeled `outside SCR control`. Charge defaults `q̄~50` / `ω̄~30` are not this grid. Output claim remains `plausibility_only`. No comparison run was executed. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. `physics_sc_claimed=false`. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** Citing Stage 5 conventions gives the later run protocol an explicit `q_c` / `ω_c` / `|ζ|` candidate without treating current smokes as SCR-controlled. Because `0.50 > 0.25` and `0.30 > 0.15`, the existing smoke point stays outside the candidate window even if `|ζ|=0.05` is below the ceiling.

**Proposal.** Keep this file as a draft grid spec. Do not execute a comparison until a separate directive exists. Do not relabel `q_bar=0.50` / `omega_bar=0.30` as SCR-controlled. Do not mix charge defaults into this grid. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this spec.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- No comparison run was executed.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This spec does not close Q-Fe1 or Q-WT1 / Q-EP1.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
