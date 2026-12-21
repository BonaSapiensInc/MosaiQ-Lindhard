# Phase 1 port — Q-Fe2 then Q-Fe3 mass-source and density-seed confirmation

**Status:** `Q_FE2_FE3_SEED_CONFIRMED_DOC_ONLY`. Document-only confirmation of the Q-Fe2 mass source, then the Q-Fe3 Hodge density seed. `claim: plausibility_only`. Live Q-Fe2 and Q-Fe3 text in [`open_questions.md`](open_questions.md) stays unedited. Not a live ledger close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`q_fe1_fe3_seed_boundary_review.md`](q_fe1_fe3_seed_boundary_review.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`auth_k3_rescope_review.md`](auth_k3_rescope_review.md)  
**Authored:** 2026-12-21

---

## 0. Confirmation header

| Field | Value |
|-------|-------|
| `record_id` | `Q-FE2-FE3-SEED-CONFIRMATION-001` |
| Live tickets | Q-Fe2, then Q-Fe3 |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited |
| `status` | `Q_FE2_FE3_SEED_CONFIRMED_DOC_ONLY` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-Fe2 | Confirmed in this document only. Live ledger unedited |
| Q-Fe3 | Confirmed in this document only, after Q-Fe2. Live ledger unedited |
| Q-Fe1 | OPEN. Occupancy / `ζ` / `Δ` unchanged |

This packet records Step 3 ordering: confirm the Fe mass source first, then confirm the Hodge density seed. It does not edit [`open_questions.md`](open_questions.md) or [`governance_lock.md`](governance_lock.md). A document-only confirmation is not a live ticket close.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this record | `28058ad1a8f78c5c5a2fae8d45ab078ce431bb20` |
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

## 2. Step 3 ordering

| Order | Ticket | Confirmation | Why this order |
|-------|--------|--------------|----------------|
| 1 | **Q-Fe2** | Mass source. Production `1836.15267343`. Phase 1 Fe mass `55.845 × 1836.15267343` in one Phase 1 context | Ion reduced coordinates and the ion mass ratio must have one named source before the density seed is read as a held input |
| 2 | **Q-Fe3** | Hodge `r_s=2.1169` as a density seed only | Density `n=3/(4π r_s³)` is independent of occupancy. Confirming the seed after the mass source keeps density from being mixed with `ζ` or Fe mass |

Q-Fe1 stays outside this Step 3 confirmation. Occupancy, `ζ`, and `Δ` remain caller inputs.

---

## 3. Q-Fe2 — single-source mass rule

| Holding | Value |
|---------|-------|
| Live question | Fe atomic-mass constant source. Live text remains in [`open_questions.md`](open_questions.md) |
| Production ion mass | `production_ion_mass_ratio=1836.15267343`. Proton / hydrogen ratio. Unchanged |
| Phase 1 Fe atomic mass | `fe_atomic_mass_u=55.845` |
| Phase 1 Fe mass ratio | `M_Fe/m_e=55.845 × 1836.15267343=102539.94604769835≈1.0253994604769835e+05` |
| Single source | `simulator/include/mosaiq/lindhard/phase1/FeJelliumState.hpp`. `fe_ion_mass_ratio = fe_atomic_mass_u * production_ion_mass_ratio` |
| Ownership | Fe mass lives only in the Phase 1 context. Production PlasmaContext / StructureFactor keep `1836.15267343` |
| Guard | `FeJelliumState` rejects Fe mass collapsing onto `1836.15267343` |
| Document status | `Q_FE2_FE3_SEED_CONFIRMED_DOC_ONLY` for the mass-source half |
| Live ledger | Unedited. This record does not rewrite Q-Fe2 in [`open_questions.md`](open_questions.md) |

The single-source rule is: production ion mass stays the proton value `1836.15267343`, and the Phase 1 Fe mass is that same production ratio multiplied by `55.845` in the Phase 1 context only. Smokes may read those constants. They do not move production mass, and they do not plant a second Fe mass source.

---

## 4. Q-Fe3 — Hodge density seed, after Q-Fe2

| Holding | Value |
|---------|-------|
| Live question | Whether to use Hodge `r_s≈2.1169` as a density seed. Live text remains in [`open_questions.md`](open_questions.md) |
| Held seed | `hodge_bcc_fe_rs_seed=2.1169` |
| Role | Density only. `n=3/(4π r_s³)`. Recorded numeric-run density `n=0.025165778046094395` |
| Spin occupancy | Separate. Density seed is not `n_σ` and not `ζ` |
| `k_{Fσ}` | From spin density `(6π² n_σ)^{1/3}`. Unpolarized `fermi_wavevector_from_rs` is forbidden as `k_{Fσ}` |
| Hodge MH-06 | Unpolarized 4s `Z=2`. Not a spin-occupation model |
| Document status | `Q_FE2_FE3_SEED_CONFIRMED_DOC_ONLY` for the density-seed half, after Q-Fe2 |
| Live ledger | Unedited. This record does not rewrite Q-Fe3 in [`open_questions.md`](open_questions.md) |

Confirming the Hodge seed as the held density input does not choose majority/minority occupancy. Q-Fe3 stays separate from Q-Fe1.

---

## 5. Separation from remaining tickets

| ID | Status | Separation from this confirmation |
|----|--------|-----------------------------------|
| **Q-Fe1** | OPEN | `ζ` / `Δ` / occupancy remain parameters. Density and mass confirmation do not choose occupancy |
| **Q-Fe2** | Confirmed document-only. Live ledger unedited | Mass source first |
| **Q-Fe3** | Confirmed document-only, after Q-Fe2. Live ledger unedited | Density seed only |
| **Q-N1** | OPEN | Continuum Parquet `s/t/u` definition is not a mass or density close |
| **Q-WT1** | OPEN | WT remains diagnostic. Flooring is not Goldstone or Ward–Takahashi closure |
| **Q-EP1** | OPEN | Migdal, `K_ep=0`. Dual-ω recorded only. Ion mass context is not a dual-ω window |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD | Pre-block is not a full ladder pass |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | No Keldysh ingest |
| T2 **AUTH-K4** / **K5** / **K7** | OPEN | Spin-channel ownership unchanged |
| T3 **AUTH-K2** / **K6** / **K8** / **K9** / **K10** / **K12** | `HELD` / `NON-APPROVED` / OPEN | Dual-Res lifecycle, `Π₄` / 676, PHYSICS stamps, quarkyon, transfer, and new live runs stay held |

This confirmation does not open ingest, T2, T3, or remaining physics Q-items.

---

## 6. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| Q-Fe1 | OPEN |
| Q-Fe2 / Q-Fe3 | Confirmed in this document only. Live ledger unedited |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| `open_questions.md` | Unedited |
| `governance_lock.md` | Unedited |
| `physics_sc_claimed` | `false` |

This record does not open `src/` / `tests/` / CMake. Existing Phase 1 constants were read only.

---

## 7. Fact / Inference / Proposal

**Fact.** This file records a Q-Fe2 then Q-Fe3 mass-source and density-seed confirmation. Status is `Q_FE2_FE3_SEED_CONFIRMED_DOC_ONLY`. Claim is `plausibility_only`. Step 3 order is Q-Fe2 mass source first, then Q-Fe3 Hodge `r_s=2.1169` density seed. Production `ion_mass_ratio` stays `1836.15267343`. Phase 1 Fe mass stays `55.845 × 1836.15267343=102539.94604769835` in the Phase 1 context named by `FeJelliumState.hpp`. Hodge `r_s=2.1169` seeds density only. `fermi_wavevector_from_rs` remains forbidden as `k_{Fσ}`. Q-Fe1 remains OPEN: occupancy, `ζ`, and `Δ` stay caller inputs. Q-N1, Q-WT1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full low-T ladder pass. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`. Residuals stay unmerged. `"n/a"` strings stay strings. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This record does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** Confirming the mass source before the density seed keeps the Fe mass ratio, production hydrogen mass, and Hodge `n` as three separate holdings. A document-only confirmation can name those sources without rewriting the live Q ledger or choosing occupancy.

**Proposal.** Keep Q-Fe2 then Q-Fe3 as this document-only confirmation. Do not edit `open_questions.md` from this record. Keep Q-Fe1 OPEN. Do not move production ion mass off `1836.15267343`. Do not treat Hodge `r_s` as spin occupancy. Do not use `fermi_wavevector_from_rs` as `k_{Fσ}`. Do not close Q-N1, Q-WT1, Q-EP1, or Q-μ from this record. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this record.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Document-only confirmation. Not a live `open_questions.md` close of Q-Fe2 or Q-Fe3.
- Not a Q-Fe1 close. Occupancy, `ζ`, and `Δ` remain OPEN.
- Phase 1 Fe mass in the Phase 1 context does not move production mass off `1836.15267343`.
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
