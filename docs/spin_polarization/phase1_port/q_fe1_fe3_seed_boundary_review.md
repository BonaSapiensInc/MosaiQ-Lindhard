# Phase 1 port — Q-Fe1–Q-Fe3 polarization, mass-source, and density-seed boundary review

**Status:** `Q_FE1_FE3_REVIEW_OPEN`. Seed-boundary review of polarization, Fe mass source, and Hodge density seed. `claim: plausibility_only`. Q-Fe1, Q-Fe2, and Q-Fe3 remain OPEN. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`kim_moriya_intersection_control_grid_convention.md`](kim_moriya_intersection_control_grid_convention.md) · [`q_wt1_diagnostic_boundary_review.md`](q_wt1_diagnostic_boundary_review.md)  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `Q-FE1-FE3-SEED-BOUNDARY-REVIEW-001` |
| Live tickets | Q-Fe1, Q-Fe2, Q-Fe3 |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited |
| `status` | `Q_FE1_FE3_REVIEW_OPEN` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-Fe1 / Q-Fe2 / Q-Fe3 | OPEN |

This packet records separate boundaries for polarization / occupancy / exchange-field inputs, the Fe mass-source ticket, and the Hodge density seed. Holding those numbers as engineering inputs is not a close. Live Q-Fe1–Q-Fe3 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `f9b8d928ba892d35b760712275b5efdd2be7d27a` |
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

## 2. Q-Fe1 — polarization, occupancy, and exchange-field inputs

| Holding | Value |
|---------|-------|
| Live question | Input values for polarization `ζ`, exchange splitting `Δ`, and majority/minority occupancy |
| Current map | Caller inputs. `n_σ = n (1 ± ζ)/2`. `k_{Fσ}=(6π² n_σ)^{1/3}` from spin density |
| Smoke seeds | `ζ=0` and `ζ=0.05`. Engineering parameters. Not measured Fe moments |
| `Δ` | Optional `delta_exchange` input on `FeJelliumState`. Default held `0`. Not a closed exchange-field model |
| Grand-canonical note | `μ_↑ = μ_↓` / exchange-field remains distinct from the fixed-`ζ` species-local remap used by the recorded numeric run |
| Hodge MH-06 | Unpolarized 4s `Z=2`. Not a spin-occupation model |
| Status | OPEN |

Smoke seeds `ζ=0` / `0.05` do not close Q-Fe1. Literature Fe moments are not planted as closed physics. Intersection labeling of the recorded remap does not choose occupancy or `Δ`.

---

## 3. Q-Fe2 — mass-source ticket versus production mass and Fe context

| Holding | Value |
|---------|-------|
| Live question | Fe atomic-mass constant source |
| Production ion mass | `production_ion_mass_ratio=1836.15267343`. Unchanged. Proton / hydrogen ratio |
| Phase 1 Fe mass | `fe_atomic_mass_u=55.845`. `M_Fe/m_e=55.845 × 1836.15267343=102539.94604769835≈1.0253994604769835e+05` |
| Ownership | Fe mass lives only in the Phase 1 context. Production PlasmaContext / StructureFactor keep `1836.15267343` |
| Guard | `FeJelliumState` rejects Fe mass collapsing onto `1836.15267343` |
| Status | OPEN |

Using those numbers in smokes does not close the constant-source ticket. Q-Fe2 asks for one named source of the Fe atomic-mass constant. This review does not fix that source.

---

## 4. Q-Fe3 — Hodge density seed only

| Holding | Value |
|---------|-------|
| Live question | Whether to use Hodge `r_s≈2.1169` as a density seed |
| Held seed | `hodge_bcc_fe_rs_seed=2.1169`. Recorded numeric-run density `n=0.025165778046094395` |
| Role | Density only. `n=3/(4π r_s³)` |
| Spin occupancy | Separate. Density seed is not `n_σ` and not `ζ` |
| `k_{Fσ}` | From spin density. Unpolarized `fermi_wavevector_from_rs` is forbidden as `k_{Fσ}` |
| Status | OPEN |

Seeding `n` from Hodge `r_s` does not close Q-Fe3. The ticket remains whether that seed is the held density input, kept separate from spin occupancy.

---

## 5. Remaining physics, residual, and AUTH holds

| ID / hold | Status |
|-----------|--------|
| **Q-Fe1** | OPEN |
| **Q-Fe2** | OPEN |
| **Q-Fe3** | OPEN |
| **Q-N1** | OPEN. Continuum Parquet definition |
| **Q-WT1** | OPEN. WT diagnostic. Flooring is not Goldstone or Ward–Takahashi closure |
| **Q-EP1** | OPEN. Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. HOLD as a full low-T ladder pass |
| Residuals | Unmerged. Hedin `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Parquet `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. This-run in-grid residuals remain `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |

`physics_sc_claimed` stays `false`. This review does not open `src/` / `tests/` / CMake and does not edit `open_questions.md` or `governance_lock.md`.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records a Q-Fe1–Q-Fe3 seed boundary review. Status is `Q_FE1_FE3_REVIEW_OPEN`. Claim is `plausibility_only`. Q-Fe1 remains OPEN: `ζ`, `Δ`, and occupancy stay caller inputs, and smoke seeds `ζ=0` / `0.05` are not measured Fe moments. Q-Fe2 remains OPEN: production mass stays `1836.15267343`, and Phase 1 Fe mass stays `55.845 × 1836.15267343` in the Phase 1 context, without closing the constant-source ticket. Q-Fe3 remains OPEN: Hodge `r_s=2.1169` seeds density only, and `fermi_wavevector_from_rs` is forbidden as `k_{Fσ}`. [`open_questions.md`](open_questions.md) was not edited. Q-N1, Q-WT1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full low-T ladder pass. Residuals stay unmerged. `"n/a"` strings stay strings. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** Holding polarization, mass, and density as separate engineering inputs keeps Fe occupancy, the constant source, and the density seed from being closed by smoke defaults. Using `k_{Fσ}` from spin density keeps the unpolarized `r_s` map from becoming a spin Fermi wavevector.

**Proposal.** Keep Q-Fe1, Q-Fe2, and Q-Fe3 OPEN. Do not plant literature Fe moments. Do not move production ion mass off `1836.15267343`. Do not treat Hodge `r_s` as spin occupancy. Do not use `fermi_wavevector_from_rs` as `k_{Fσ}`. Do not close Q-N1, Q-WT1, Q-EP1, or Q-μ from this review. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this review.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Q-Fe1, Q-Fe2, or Q-Fe3 close.
- Smoke `ζ` seeds are not measured Fe moments.
- Phase 1 Fe mass in the Phase 1 context does not close the mass-source ticket.
- Hodge `r_s=2.1169` is density only. It is not spin occupancy.
- `fermi_wavevector_from_rs` is not `k_{Fσ}`.
- Output claim remains `plausibility_only`.
- Q-N1, Q-WT1, and Q-EP1 remain OPEN. Q-μ pre-block is not a full low-T ladder pass.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
