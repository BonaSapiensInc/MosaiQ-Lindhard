# Phase 1 port — Q-Fe1 polarization, exchange-splitting, and occupancy input convention

**Status:** `Q_FE1_INPUT_CONVENTION_DOC_ONLY`. Document-only convention for Q-Fe1 caller inputs `ζ`, exchange splitting `Δ`, and majority/minority occupancy. `claim: plausibility_only`. Live Q-Fe1 text in [`open_questions.md`](open_questions.md) stays unedited. Not a live ledger close. Not a measured Fe moment. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`q_fe1_fe3_seed_boundary_review.md`](q_fe1_fe3_seed_boundary_review.md) · [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`kim_moriya_intersection_control_grid_convention.md`](kim_moriya_intersection_control_grid_convention.md)  
**Authored:** 2026-12-21

---

## 0. Convention header

| Field | Value |
|-------|-------|
| `record_id` | `Q-FE1-POLARIZATION-INPUT-CONVENTION-001` |
| Live ticket | Q-Fe1. Input values for polarization `ζ`, exchange splitting `Δ`, and majority/minority occupancy |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited |
| `status` | `Q_FE1_INPUT_CONVENTION_DOC_ONLY` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-Fe1 | Convention recorded in this document only. Live ledger unedited |
| Occupancy | Caller inputs. Not closed physics |

This packet records the caller-input contract for Q-Fe1 after the document-only Q-Fe2 then Q-Fe3 confirmations. It does not edit [`open_questions.md`](open_questions.md) or [`governance_lock.md`](governance_lock.md). A document-only convention is not a live ticket close and does not plant literature Fe moments.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this record | `5d6e0bed9b229bfd965eccb2dbde8c8590629ea8` |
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

## 2. Caller-input parameter contract

| Input | Contract | Held map |
|-------|----------|----------|
| `ζ` | Caller input. Polarization `(n_↑ − n_↓)/n`. Range `[-1, 1]` | `FeJelliumState.zeta`. Default `0` until a caller supplies a value |
| Majority occupancy | Derived from caller `n` and `ζ`. Not an independent planted moment | `n_↑ = n (1 + ζ)/2` |
| Minority occupancy | Derived from caller `n` and `ζ`. Not an independent planted moment | `n_↓ = n (1 − ζ)/2` |
| `k_{Fσ}` | From spin density. Not from unpolarized `r_s` | `(6π² n_σ)^{1/3}` |
| Exchange splitting `Δ` | Optional caller input. Not a closed exchange-field model | `FeJelliumState.delta_exchange`. Default held `0` |
| Density `n` | Separate from occupancy. Comes from the Q-Fe3 density seed, not from `ζ` | Hodge `r_s=2.1169` seeds `n` only |
| Fe mass | Separate from occupancy. Comes from the Q-Fe2 mass source | Production `1836.15267343`. Phase 1 Fe mass `55.845 × 1836.15267343` |

Occupations are inputs, not claims. This convention does not choose a measured Fe `ζ`, a literature moment, or a closed `Δ` model. Charge constants `W_ζ`, Coulomb softening `0.01`, and `(3/(2π))·(7/40)` stay out of spin inputs.

---

## 3. Explicit separations

| Holding | What it is | Why it does not close Q-Fe1 |
|---------|------------|-----------------------------|
| Smoke seeds `ζ=0` and `ζ=0.05` | Engineering parameters on the current smoke path | Using those seeds does not plant a measured Fe moment |
| Hodge MH-06 | Unpolarized 4s `Z=2`. Density / all-electron reference | Not a spin-occupation model. Not majority/minority occupancy |
| Hodge `r_s=2.1169` | Density seed only | Density is not `n_σ` and not `ζ` |
| Fixed-`ζ` species-local remap | Current Phase 1 / numeric-run map. `n_σ=n(1±ζ)/2`. At `T=0`, `μ_↑=E_F↑` and `μ_↓=E_F↓`, so `μ_↑ ≠ μ_↓` at `ζ=0.05` and `μ_↑ = μ_↓` at `ζ=0` | A remap of caller `ζ` is not a choice of the physical occupancy |
| Grand-canonical `μ_↑ = μ_↓` / exchange-field | Common chemical potential with magnetization generated by `Δ` | Distinct from the fixed-`ζ` remap. `delta_exchange` remains an optional input. This convention does not switch the recorded numeric run onto that map |
| Kim–Moriya / SCR labels | Intersection requires both species-local coordinates inside `0 < q_bar_σ <= 0.25` and `0 <= omega_bar_σ <= 0.15`. Minority remaps at `IG-EDGE-Q` / `IG-EDGE-W` / `IG-CORNER` stay `outside SCR control` | Labeling a remap does not choose `ζ`, `Δ`, or occupancy |
| Smoke / S5–S8 records | `q_bar=0.50`, `omega_bar=0.30` remain `outside SCR control` | Out-of-grid engineering samples are not occupancy closes |

Q-Fe1 remains a caller-input ticket. Smoke defaults, density seeds, remap conventions, and SCR labels stay separate from that contract.

---

## 4. Separation from remaining tickets

| ID | Status | Separation from this convention |
|----|--------|---------------------------------|
| **Q-Fe1** | Convention recorded document-only. Live ledger unedited | Caller-input contract for `ζ`, `Δ`, and occupancy |
| **Q-Fe2** | Document-only confirmation. Live ledger unedited | Mass source stays separate from occupancy |
| **Q-Fe3** | Document-only confirmation. Live ledger unedited | Density seed stays separate from `n_σ` |
| **Q-N1** | OPEN | Continuum Parquet `s/t/u` definition is not an occupancy close |
| **Q-WT1** | OPEN | WT remains diagnostic. Flooring is not Goldstone or Ward–Takahashi closure |
| **Q-EP1** | OPEN | Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD | Q-μ4 records two absolute windows at `ζ=0.05`. That pre-block is not a full ladder pass and not a Q-Fe1 close |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | No Keldysh ingest |
| T2 **AUTH-K4** / **K5** / **K7** | OPEN | Spin-channel ownership unchanged. Jellium fill of `chi_spin_retarded` stays forbidden |
| T3 **AUTH-K2** / **K6** / **K8** / **K9** / **K10** / **K12** | `HELD` / `NON-APPROVED` / OPEN | Dual-Res lifecycle, `Π₄` / 676, PHYSICS stamps, quarkyon, transfer, and new live runs stay held |

This convention does not open ingest, T2, T3, or remaining physics Q-items.

---

## 5. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| Q-Fe1 | Convention recorded in this document only. Live ledger unedited |
| Q-Fe2 / Q-Fe3 | Document-only confirmations. Live ledger unedited |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| `open_questions.md` | Unedited |
| `governance_lock.md` | Unedited |
| `physics_sc_claimed` | `false` |

This record does not open `src/` / `tests/` / CMake. Existing Phase 1 occupancy maps were read only.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records a Q-Fe1 polarization, exchange-splitting, and occupancy input convention. Status is `Q_FE1_INPUT_CONVENTION_DOC_ONLY`. Claim is `plausibility_only`. `ζ`, `Δ`, and majority/minority occupancy remain caller inputs. The held map is `n_σ = n (1 ± ζ)/2` and `k_{Fσ}=(6π² n_σ)^{1/3}`. `delta_exchange` is an optional input with default `0`. Smoke seeds `ζ=0` and `ζ=0.05` are engineering parameters, not measured Fe moments. Hodge MH-06 remains unpolarized 4s `Z=2`. Grand-canonical `μ_↑ = μ_↓` / exchange-field stays distinct from the fixed-`ζ` remap. Kim–Moriya / SCR labels do not choose occupancy. Q-Fe2 and Q-Fe3 remain document-only confirmations with ledgers unedited. Q-N1, Q-WT1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full low-T ladder pass. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`. Residuals stay unmerged. `"n/a"` strings stay strings. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This record does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** Recording the caller-input contract after the Q-Fe2 / Q-Fe3 document-only confirmations keeps occupancy, mass, and density as three separate holdings. Smoke seeds and SCR labels can still be used as engineering inputs without becoming measured Fe moments.

**Proposal.** Keep Q-Fe1 as this document-only input convention. Do not edit `open_questions.md` from this record. Do not plant literature Fe moments. Do not treat smoke `ζ=0` / `0.05` as closed occupancy. Do not switch the recorded numeric run onto grand-canonical `μ_↑ = μ_↓` from this record. Do not treat Hodge MH-06 or `r_s=2.1169` as spin occupancy. Do not close Q-N1, Q-WT1, Q-EP1, or Q-μ from this record. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this record.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Document-only convention. Not a live `open_questions.md` close of Q-Fe1.
- Smoke `ζ` seeds are not measured Fe moments.
- Hodge MH-06 is unpolarized 4s `Z=2`. It is not a spin-occupation model.
- Grand-canonical `μ_↑ = μ_↓` / exchange-field is not closed by the fixed-`ζ` remap.
- Kim–Moriya / SCR labels do not choose `ζ`, `Δ`, or occupancy.
- Q-Fe2 and Q-Fe3 remain document-only confirmations. Live ledgers stay unedited.
- Output claim remains `plausibility_only`.
- Q-N1, Q-WT1, and Q-EP1 remain OPEN. Q-μ pre-block is not a full low-T ladder pass.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
