# Phase 1 port — Q-EP1 Migdal and dual-omega scale boundary review

**Status:** `Q_EP1_REVIEW_OPEN`. Boundary review of Migdal `K_ep=0` and the Fe ion dual-ω scale. `claim: plausibility_only`. Q-EP1 remains OPEN. Not Migdal closure. Not SC. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`kim_moriya_comparison_spec.md`](kim_moriya_comparison_spec.md) · [`q_n1_continuum_parquet_boundary_review.md`](q_n1_continuum_parquet_boundary_review.md)  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `Q-EP1-MIGDAL-DUAL-OMEGA-BOUNDARY-REVIEW-001` |
| Live ticket | Q-EP1. Fe ion dual-ω window |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited |
| `status` | `Q_EP1_REVIEW_OPEN` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-EP1 | OPEN |

This packet records why the Phase 1 Migdal default and the recorded ion dual-ω scale are not a Q-EP1 close. Live Q-EP1 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `0876452f66b5808d75ac9328ec5b574c50d2d84b` |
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
| AUTH-K1 / AUTH-K11 | CLOSED within approved T1 boundary / manifest scope |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K4 / K5 / K7 | OPEN |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Why Q-EP1 remains OPEN

| Holding | Current record | Why this is not Q-EP1 / Migdal / SC closure |
|---------|----------------|-----------------------------------------------|
| Live question | Fe ion dual-ω window | The ticket names the ion dual-ω window. Recording the scale does not open or close that window |
| Phase 1 default | Migdal on the electron window. `K_ep=0` | M3 Hedin throws if `K_ep != 0`. The S7 stamp holds `K_ep=0` |
| Dual-ω scale | Ion scale `√(m_e/M_Fe)~3×10^{-3}` with `M_Fe/m_e=55.845 × 1836.15267343` | Recorded only. A scale note is not a dual-ω evaluation |
| Electron / ion ω | Kept separate | Mixing electron and ion ω windows is forbidden. Q-μ5 also logs overlap only |
| `EP_W` / `EP_D` | Opt-in. Not the M3 default path | Default Migdal is not an electron-phonon SC path |
| Gate 3 | Q-EP1 HOLD | Labeling discipline is not dual-ω close |
| SCR labels | Intersection and smoke labels remain Moriya-window holdings | An SCR window on the electron reduced axis is not the ion dual-ω window |

Phase 1 smokes stay on the electron Migdal default. Recording `√(m_e/M_Fe)~3×10^{-3}` does not mix those windows and does not raise `physics_sc_claimed`.

---

## 3. Separation from remaining physics tickets

| ID | Status | Separation from Q-EP1 |
|----|--------|------------------------|
| **Q-Fe1** | OPEN | `ζ` / `Δ` / occupancy remain parameters. Polarization inputs are not a dual-ω window |
| **Q-Fe2** | OPEN | Fe mass lives in the Phase 1 context. Production mass stays `1836.15267343`. The mass-source ticket is not Q-EP1 |
| **Q-Fe3** | OPEN | Hodge `r_s=2.1169` is density only. Density seed is not an ion ω window |
| **Q-N1** | OPEN | Continuum Parquet `s/t/u` definition is not a dual-ω close |
| **Q-WT1** | OPEN | WT remains diagnostic. Flooring is not Goldstone or Ward–Takahashi closure, and it is not Q-EP1 |
| **Q-μ1–Q-μ7** | Pre-block recorded. HOLD as a full low-T ladder pass | Per-species `ω≈μ` windows stay separate. Q-μ5 overlap is logged only. Q-μ passage is not Q-EP1 close |

Q-EP1 stays OPEN independently of those tickets.

---

## 4. Residual, AUTH, and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| `open_questions.md` | Unedited. Live Q-EP1 text remains there |
| `physics_sc_claimed` | `false` |

This review does not open `src/` / `tests/` / CMake and does not edit `governance_lock.md`.

---

## 5. Fact / Inference / Proposal

**Fact.** This file records a Q-EP1 Migdal and dual-ω scale boundary review. Status is `Q_EP1_REVIEW_OPEN`. Claim is `plausibility_only`. Q-EP1 remains OPEN. Phase 1 default remains Migdal on the electron window with `K_ep=0`. The ion dual-ω scale `√(m_e/M_Fe)~3×10^{-3}` is recorded only. Electron and ion ω windows stay unmixed. Q-Fe1–Q-Fe3, Q-N1, and Q-WT1 remain OPEN. Q-μ remains HOLD as a full low-T ladder pass. Residuals stay unmerged. `"n/a"` strings stay strings. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. [`open_questions.md`](open_questions.md) was not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** Holding Migdal `K_ep=0` keeps the electron-phonon vertex off the M3 default path. Recording the ion dual-ω scale names the mass-ratio separation without mixing electron and ion frequency windows or closing Q-EP1.

**Proposal.** Keep Q-EP1 OPEN. Keep `K_ep=0`. Do not mix electron and ion ω windows. Do not treat the recorded dual-ω scale as Migdal closure or SC. Do not close Q-Fe1–Q-Fe3, Q-N1, Q-WT1, or Q-μ from this review. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this review.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Q-EP1 close. Not Migdal closure. Not SC.
- `K_ep=0` is the held Phase 1 default, not an electron-phonon SC path.
- Dual-ω scale is recorded only. Electron and ion ω windows stay unmixed.
- Output claim remains `plausibility_only`.
- Q-Fe1–Q-Fe3, Q-N1, and Q-WT1 remain OPEN. Q-μ pre-block is not a full low-T ladder pass.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
