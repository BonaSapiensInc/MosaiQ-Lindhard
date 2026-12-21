# Phase 1 port — Q-EP1 Migdal window and dual-omega scale design review

**Status:** `Q_EP1_DESIGN_REVIEW_OPEN`. Design review of the Fe ion dual-ω window after the Migdal / dual-ω scale boundary record. `claim: plausibility_only`. Q-EP1 remains OPEN. `K_ep=0`. Dual-ω recorded only. Not Migdal closure. Not SC. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`q_ep1_migdal_dual_omega_boundary_review.md`](q_ep1_migdal_dual_omega_boundary_review.md) · [`q_n1_continuum_parquet_design_review.md`](q_n1_continuum_parquet_design_review.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`kim_moriya_comparison_spec.md`](kim_moriya_comparison_spec.md) · [`governance_lock.md`](governance_lock.md)  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `Q-EP1-MIGDAL-DUAL-OMEGA-DESIGN-REVIEW-001` |
| Live ticket | Q-EP1. Fe ion dual-ω window |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited |
| Prior boundary review | [`q_ep1_migdal_dual_omega_boundary_review.md`](q_ep1_migdal_dual_omega_boundary_review.md). `Q_EP1_REVIEW_OPEN` |
| `status` | `Q_EP1_DESIGN_REVIEW_OPEN` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-EP1 | OPEN |
| Phase 1 default | Migdal on the electron window. `K_ep=0` |

This packet records design prerequisites for the Fe ion dual-ω window beyond the prior boundary review. It does not close Q-EP1. Live Q-EP1 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `5ca02938729fa18ccf1a73067a2d608b3bedcd45` |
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

## 2. What the prior boundary review already held

| Holding | Current record | Why this is not Q-EP1 close |
|---------|----------------|-----------------------------|
| Live question | Fe ion dual-ω window | The ticket names the ion dual-ω window. Recording the scale does not open or close that window |
| Prior boundary review | Migdal `K_ep=0` and the recorded dual-ω scale are not Q-EP1 close | A later design review does not rewrite that non-closure |
| Phase 1 default | Migdal on the electron window. `K_ep=0` | M3 Hedin throws if `K_ep != 0`. The S7 stamp holds `K_ep=0` |
| Dual-ω scale | Ion scale `√(m_e/M_Fe)~3×10^{-3}` with `M_Fe/m_e=55.845 × 1836.15267343` | Recorded only. A scale note is not a dual-ω evaluation |
| Electron / ion ω | Kept separate | Mixing electron and ion ω windows is forbidden |

The prior review established non-closure. This design review names what a later dual-ω window would still have to supply.

---

## 3. Design prerequisites beyond the boundary review

A later Q-EP1 window, if ever considered, would still need all of the following. Listing them here does not close Q-EP1 and does not change Phase 1 code.

| Prerequisite | Requirement | Current holding |
|--------------|-------------|-----------------|
| Named ion dual-ω window | Name the ion reduced `(q_bar_i, omega_bar_i)` window, including how ion `E_F` and `M_Fe` enter that reduction | Dual-ω is recorded only. No ion dual-ω window is opened |
| Mass source | Phase 1 Fe mass `55.845 × 1836.15267343`. Production mass stays `1836.15267343` | Held as a Q-Fe2 document-only confirmation. Mass source is not a dual-ω window |
| Scale as scale, not evaluation | `√(m_e/M_Fe)=0.00312286677907097~3×10^{-3}` names the ion/electron frequency separation | Recorded only. A scale is not a dual-ω run |
| Electron Migdal default | Phase 1 smokes stay on the electron window with `K_ep=0` | Held. M3 throws if `K_ep != 0` |
| `EP_W` / `EP_D` opt-in | Electron-phonon `W` / `D` paths stay opt-in and off the M3 default | Held. Default Migdal is not an electron-phonon SC path |
| Window non-mixing | Electron ω and ion ω windows stay unmixed. Static `EP_D` must not mix those windows | Held |
| Q-μ5 overlap log | Ion `μ_i` and electron `μ_e` overlap on the absolute axis is logged only. Per-species windows stay separate | Held. Overlap log is not a dual-ω window |
| SCR labels | Intersection / smoke SCR labels remain Moriya-window holdings on the electron reduced axis | An SCR window is not the ion dual-ω window |
| Explicit ticket close | An explicit later Q-EP1 close that names the ticket | Not recorded. Live ledger unedited |

Recording the scale and holding `K_ep=0` do not satisfy these prerequisites.

---

## 4. Strict separations

| Holding | Separation from Q-EP1 |
|---------|----------------------|
| M3 default `K_ep=0` | Keeps the electron-phonon vertex off the default Hedin path. Not Migdal closure and not Q-EP1 close |
| Opt-in `EP_W` / `EP_D` | Not the M3 default path. Enabling them would be a different path and is not authorized by this review |
| Electron / ion ω non-mixing | A mapped electron `ω` on the ion reduced axis is not an ion dual-ω evaluation |
| SCR labels | Intersection requires both species-local electron coordinates inside the Moriya window. That label is not the ion dual-ω window. Smoke `q_bar=0.50` / `omega_bar=0.30` stays `outside SCR control` |
| Q-μ overlap logs | Q-μ5 logs ion/electron chemical-potential overlap. That log is not Q-EP1 close and not a full low-T ladder pass |
| Fe mass context | Phase 1 Fe mass lives in the Phase 1 context. It supplies the dual-ω scale. It does not open the ion window |

Phase 1 smokes stay on the electron Migdal default. Recording `√(m_e/M_Fe)~3×10^{-3}` does not mix those windows and does not raise `physics_sc_claimed`.

---

## 5. Remaining holds

| ID / hold | Status |
|-----------|--------|
| **Q-EP1** | OPEN. This design review does not close it |
| **Q-Fe1** | Document-only input convention. Live ledger unedited |
| **Q-Fe2** | Document-only confirmation. Live ledger unedited |
| **Q-Fe3** | Document-only confirmation. Live ledger unedited |
| **Q-WT1** | OPEN. WT diagnostic. Projection off |
| **Q-N1** | OPEN. Continuum Parquet definition |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| Residuals | Unmerged. Hedin `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Parquet `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. This-run in-grid residuals remain `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| `open_questions.md` | Unedited |
| `governance_lock.md` | Unedited |
| `physics_sc_claimed` | `false` |

Live [`open_questions.md`](open_questions.md) still lists Q-Fe1–Q-Fe3, Q-N1, Q-WT1, and Q-EP1 as OPEN. Document-only Fe records do not close those live tickets.

This review does not open `src/` / `tests/` / CMake. Existing Migdal / dual-ω holdings were read only.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records a Q-EP1 Migdal window and dual-ω scale design review. Status is `Q_EP1_DESIGN_REVIEW_OPEN`. Claim is `plausibility_only`. Q-EP1 remains OPEN. Phase 1 default remains Migdal on the electron window with `K_ep=0`. Design prerequisites named here include a named ion dual-ω window, the Fe mass source, the recorded scale as scale only, `EP_W` / `EP_D` remaining opt-in, electron/ion ω non-mixing, Q-μ5 overlap logs, SCR labels as Moriya-window holdings, and an explicit later ticket close. The ion dual-ω scale `√(m_e/M_Fe)=0.00312286677907097~3×10^{-3}` is recorded only. Electron and ion ω windows stay unmixed. Q-Fe1–Q-Fe3 remain document-only records with ledgers unedited. Q-WT1 and Q-N1 remain OPEN. Q-μ remains HOLD as a full low-T ladder pass. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. Residuals stay unmerged. `"n/a"` strings stay strings. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** Holding Migdal `K_ep=0` keeps the electron-phonon vertex off the M3 default path. Naming dual-ω design prerequisites keeps the recorded ion scale, SCR labels, and Q-μ overlap logs from being read as the ion dual-ω window.

**Proposal.** Keep Q-EP1 OPEN. Keep `K_ep=0`. Keep `EP_W` / `EP_D` opt-in. Do not mix electron and ion ω windows. Do not treat the recorded dual-ω scale, SCR labels, or Q-μ overlap logs as Migdal closure or SC. Do not close Q-WT1, Q-N1, or Q-μ from this review. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this review.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Q-EP1 close. Not Migdal closure. Not SC.
- `K_ep=0` is the held Phase 1 default, not an electron-phonon SC path.
- `EP_W` / `EP_D` remain opt-in. They are not the M3 default path.
- Dual-ω scale is recorded only. Electron and ion ω windows stay unmixed.
- SCR labels are not the ion dual-ω window.
- Q-μ overlap logs are not Q-EP1 close.
- Output claim remains `plausibility_only`.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Q-WT1 and Q-N1 remain OPEN. Q-μ pre-block is not a full low-T ladder pass.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
