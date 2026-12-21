# Phase 1 port — Kim–Moriya intersection SCR control-grid convention

**Status:** `CONVENTION_SPECIFIED`. Intersection SCR control-window convention after the majority-referenced in-grid numeric run. `claim: plausibility_only`. Not a comparison result. Not Kim–Moriya agreement. Not Moriya SCR closure. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_scr_control_grid_spec.md`](kim_moriya_scr_control_grid_spec.md) · [`kim_moriya_in_grid_numeric_run_report.md`](kim_moriya_in_grid_numeric_run_report.md) · [`kim_moriya_in_grid_physics_interpretation.md`](kim_moriya_in_grid_physics_interpretation.md) · [`non_physics_governance_closure_review.md`](non_physics_governance_closure_review.md)  
**Authored:** 2026-12-21

---

## 0. Convention header

| Field | Value |
|-------|-------|
| `convention_id` | `KM-INTERSECTION-CONTROL-GRID-CONVENTION-001` |
| Matching grid spec | `KM-SCR-CONTROL-GRID-SPEC-001` |
| Matching numeric run | `KM-IN-GRID-NUMERIC-RUN-REPORT-001` |
| `status` | `CONVENTION_SPECIFIED` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Comparison run | Not executed by this document |
| Physics Q close | None. Q-Fe1 remains OPEN. Q-μ remains HOLD |

This file specifies the intersection convention for the adopted SCR control window. A majority-referenced extract can pass the locked bounds while the minority species-local coordinate leaves that window. Intersection requires both species to remain inside after remap.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this convention | `5e1354c927143631a4834d76af4009cac27f3afb` |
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

## 2. Intersection rule

A later label of in-grid SCR control is allowed only if every row below holds. Failure of any row yields `outside SCR control`.

| Step | Rule |
|------|------|
| 1 | Reject `q=0` first. `q=0` is not a sample |
| 2 | After rejection, apply `q_floor=1.0e-4` |
| 3 | Require `|ζ| <= 0.2` |
| 4 | Keep `q_bar_max=1.0` and `omega_bar_max=1.0` |
| 5 | Majority species-local coordinates satisfy `0 < q_bar_↑ <= 0.25` and `0 <= omega_bar_↑ <= 0.15` |
| 6 | Minority species-local coordinates satisfy `0 < q_bar_↓ <= 0.25` and `0 <= omega_bar_↓ <= 0.15` |
| 7 | Both species must pass. A majority-only pass is not an intersection pass |

Species-local reduction uses `k_{Fσ}=(6π² n_σ)^{1/3}` and `E_{Fσ}=½ k_{Fσ}²` from spin density. Unpolarized `fermi_wavevector_from_rs` is not `k_{Fσ}`.

The adopted window remains the draft candidate from [`kim_moriya_scr_control_grid_spec.md`](kim_moriya_scr_control_grid_spec.md): `q_bar_c=0.25`, `omega_bar_c=0.15`. Intersection does not enlarge that window and does not move smoke seeds inside it.

---

## 3. Minority-remapped exits

The recorded in-grid numeric run treated extracted `q_bar` / `omega_bar` as majority-reduced, then remapped to species-local coordinates. At `ζ=0.05` those remaps can leave the minority window even when the majority coordinate remains on a locked edge.

| ID | Majority after remap | Minority after remap | Intersection label |
|----|----------------------|----------------------|--------------------|
| `IG-FLOOR-00` | in-grid | in-grid | Both species remain inside. Still `plausibility_only` |
| `IG-FLOOR-05` | in-grid | in-grid (`q_bar_↓=0.00010339238763784053`) | Both species remain inside. Still `plausibility_only` |
| `IG-S5PROBE-00` | in-grid | in-grid | Both species remain inside. Still `plausibility_only` |
| `IG-S5PROBE-05` | in-grid | in-grid | Both species remain inside. Still `plausibility_only` |
| `IG-EDGE-Q` | `q_bar_↑=0.25` | `q_bar_↓=0.25848096909460133` | Minority exits. Label `outside SCR control` |
| `IG-EDGE-W` | `omega_bar_↑=0.15` | `omega_bar_↓=0.16034978732180219` | Minority exits. Label `outside SCR control` |
| `IG-CORNER` | `q_bar_↑=0.25`, `omega_bar_↑=0.15` | `q_bar_↓=0.25848096909460133`, `omega_bar_↓=0.16034978732180219` | Minority exits. Label `outside SCR control` |

Majority-edge kernel values remain recorded plausibility outputs. Intersection does not present the minority edge / corner values as Moriya SCR results. `ζ=0` and `ζ=0.05` remain engineering seeds.

---

## 4. Smoke, S5–S8, and charge defaults

| Sample / record | Relation to the intersection window | Required label |
|-----------------|-------------------------------------|----------------|
| `q_bar=0.50`, `omega_bar=0.30` | `0.50 > 0.25` and `0.30 > 0.15` | `outside SCR control` |
| S5–S8 records | Existing engineering records at the smoke point | `outside SCR control` |
| Charge defaults `q̄~50` / `ω̄~30` | Far above `q_bar_max=1.0` / `omega_bar_max=1.0` | Excluded. Not Moriya. Not this grid |

Intersection does not relabel those records as SCR-controlled.

---

## 5. Grand-canonical `μ_↑ = μ_↓` versus fixed-`ζ` remap

Two polarization conventions remain distinct. This convention does not choose either as closed physics.

| Convention | Holding |
|------------|---------|
| Fixed-`ζ` species-local remap | Current Phase 1 / numeric-run map. `n_σ=n(1±ζ)/2`. `k_{Fσ}` from spin density. At `T=0` the recorded Q-μ pre-block used `μ_↑=E_F↑` and `μ_↓=E_F↓`, so `μ_↑ ≠ μ_↓` at `ζ=0.05` and `μ_↑ = μ_↓` at `ζ=0` |
| Grand-canonical `μ_↑ = μ_↓` / exchange-field | Common chemical potential with magnetization generated by an exchange field `Δ`. `FeJelliumState` can hold `delta_exchange` as an optional input. This is not the map used by the recorded in-grid numeric run |

Q-Fe1 remains OPEN: `ζ`, `Δ`, and majority/minority occupancy stay caller inputs. Intersection labeling of the recorded remap does not close that occupancy ticket.

Q-μ remains HOLD. The Q-μ1–Q-μ7 pre-block is recorded. It is not a full low-T ladder pass. Intersection of the SCR window does not promote that pre-block.

---

## 6. Residual, AUTH, and claim holds

| Field | Holding |
|-------|---------|
| This-run residuals | `r_mix_G="n/a"`, `r_mix_D="n/a"`, `r_schur="n/a"`, `r_parquet_axb="n/a"` |
| S5–S8 residuals | Unmerged. Hedin `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Parquet `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| `claim` | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| `src/` / `tests/` / CMake | Not opened |

Merging Mix residuals with algebraic residuals is forbidden. A small `r_schur` is not SC.

---

## 7. Fact / Inference / Proposal

**Fact.** This file specifies the intersection SCR control-window convention. Status is `CONVENTION_SPECIFIED`. Claim is `plausibility_only`. The rule rejects `q=0` first, applies `q_floor=1.0e-4`, requires `|ζ| <= 0.2`, keeps `q_bar_max=1.0` and `omega_bar_max=1.0`, and requires both majority and minority species-local coordinates to satisfy `0 < q_bar_σ <= 0.25` and `0 <= omega_bar_σ <= 0.15`. After the recorded majority-referenced remap, `IG-EDGE-Q`, `IG-EDGE-W`, and `IG-CORNER` leave the minority window and are labeled `outside SCR control`. Existing smoke / S5–S8 records at `q_bar=0.50` / `omega_bar=0.30` remain `outside SCR control`. Charge defaults `q̄~50` / `ω̄~30` stay excluded. Grand-canonical `μ_↑ = μ_↓` / exchange-field remains distinct from the fixed-`ζ` remap used by the numeric run. Q-Fe1 remains OPEN. Q-μ remains HOLD. Residuals stay unmerged. `"n/a"` strings stay strings. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. `physics_sc_claimed=false`. This convention does not open `src/` / `tests/` / CMake and does not edit `open_questions.md` or `governance_lock.md`. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** Requiring both species-local coordinates to sit inside the adopted window keeps a majority-edge extract from being read as an intersection SCR sample after polarization splits the Fermi surfaces. The recorded minority exits are a labeling consequence of that split. They are not Kim–Moriya agreement and not Moriya SCR closure.

**Proposal.** Keep this file as a convention. Do not relabel `IG-EDGE-Q`, `IG-EDGE-W`, or `IG-CORNER` as intersection in-grid after minority exit. Do not relabel `q_bar=0.50` / `omega_bar=0.30` as SCR-controlled. Do not mix charge defaults into this window. Do not close Q-Fe1 or Q-μ from this convention. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this convention.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- Output claim remains `plausibility_only`.
- Intersection labeling is not a physics evaluation and not an AUTH close.
- Majority-edge kernel values remain recorded plausibility outputs. Minority edge / corner exits remain `outside SCR control`.
- Grand-canonical `μ_↑ = μ_↓` / exchange-field is not closed by the fixed-`ζ` remap.
- Q-Fe1 remains OPEN. Q-μ pre-block is not a full low-T ladder pass.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This convention does not close Q-Fe1–Q-Fe3, Q-N1, Q-WT1, or Q-EP1.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
