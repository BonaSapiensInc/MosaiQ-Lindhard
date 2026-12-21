# Phase 1 port — Q-WT1 continuum Ward–Takahashi `q→0` limit and `q_floor` design review

**Status:** `Q_WT1_DESIGN_REVIEW_OPEN`. Design review of continuum WT `q→0` / `q_floor` after the diagnostic-boundary record. `claim: plausibility_only`. Q-WT1 remains OPEN. WT projection stays off by default. Not Goldstone closure. Not Ward–Takahashi closure. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`q_wt1_diagnostic_boundary_review.md`](q_wt1_diagnostic_boundary_review.md) · [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md) · [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`../02_stage0_spec_card.md`](../02_stage0_spec_card.md)  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `Q-WT1-WARD-TAKAHASHI-DESIGN-REVIEW-001` |
| Live ticket | Q-WT1. Continuum WT `q=0` limit and `q_floor` |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited |
| Prior diagnostic review | [`q_wt1_diagnostic_boundary_review.md`](q_wt1_diagnostic_boundary_review.md). `Q_WT1_REVIEW_OPEN` |
| `status` | `Q_WT1_DESIGN_REVIEW_OPEN` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-WT1 | OPEN |
| WT projection | Off by default. Diagnostic only |

This packet records the design relationship among the Stage 0 `q=0` ban, `q_floor`, `omega_near_mu_blocked`, and the still-open continuum `q→0` requirement. It does not close Q-WT1. Live Q-WT1 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `64310c6572e46b7d9e73e16e2f0cd2051055dd15` |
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

## 2. Why Q-WT1 remains OPEN and why WT projection stays off

| Holding | Current record | Why this is not Q-WT1 close |
|---------|----------------|-----------------------------|
| Live question | Continuum WT `q=0` limit and `q_floor`, designed together with the Stage 0 `q=0` ban | The ticket asks for a design of the continuum limit together with the ban. Current reject / floor discipline is not that design |
| Prior diagnostic review | Reject, floor, and intersection labels are not Goldstone or WT closure | A later design review does not rewrite that non-closure |
| WT projection | Phase 1 Hedin default `wt_projection=false`. M3 throws if projection is requested. Recorded stamps hold `wt_projection=0` | Projection off keeps WT diagnostic. Turning projection on would be a different path and is not authorized by this review |
| WT residual | A decrease of `residual_after` is not Ward-identity closure | Residual drop is diagnostic, not a current-conservation proof |
| Stage 3 Goldstone Exit | Locked static transverse test: `q→0`, `ω=0`, transverse gap `0` | Phase 1 WT diagnostic and floor labels do not reopen or close that Exit |
| Live ledger | Q-WT1 text unedited | This review does not name a Q-WT1 close |

Q-WT1 remains OPEN because the continuum `q→0` limit has not been designed together with the Stage 0 ban. WT diagnostic projection stays off by default because Phase 1 Hedin holds that lock, and a diagnostic stamp is not a Ward identity.

---

## 3. Stage 0 `q=0` ban, `q_floor`, `omega_near_mu_blocked`, and continuum `q→0`

These holdings are ordered. Later items do not replace earlier ones.

| Order | Holding | Current rule | Design implication for Q-WT1 |
|-------|---------|--------------|------------------------------|
| 1 | Stage 0 `q=0` ban | A value computed at `q=0` is not card state because the kernel divides by `q`. Storing a `q=0` result as `-1` must fail | Continuum `q→0` cannot be realized by evaluating the kernel at `q=0` |
| 2 | `q=0` first reject | `q=0` is not a sample. Reject before kernel or ladder evaluation | Rejection avoids an undefined evaluation. It does not construct the continuum WT `q→0` limit |
| 3 | `q_floor` | Stage 0 `kk_q_floor_stage0=1.0e-4`, applied after rejection. Mesh floor `kk_q_mesh_min=0.1` sits above that sample | Flooring keeps later samples off the singular point. `q_floor` is numerical avoidance, not a named WT relation |
| 4 | Q-μ3 priority | Reject `q=0` first. Then apply `δ_μ=0.05` on `|ξ_±² − γ|`. Stage 0 `q̄=1e-4`, mesh `q̄=0.1`, and the export floor sit outside the measured `ω≈μ` window | `omega_near_mu_blocked` is an evaluation-point pre-block. It is not `q_floor` and not a WT `q→0` design |
| 5 | Floor samples | `IG-FLOOR-00` / `IG-FLOOR-05` at `q_bar=1.0e-4`, `omega_bar=0` | Floor samples remain plausibility kernel records. They are not the Stage 0 `q→0` card |
| 6 | Continuum `q→0` design requirement | Q-WT1 still asks for the continuum WT `q=0` limit and `q_floor`, designed together with the Stage 0 ban | A later design must keep the `q=0` ban, name a `q_floor` relation beyond numerical avoidance, and not treat reject / floor / pre-block as the continuum limit |

The Stage 0 card approaches the static value by `τ→0`, `γ=1`, `ω=0`, then `q̄→0`. That approach is a limit toward the card, not an evaluation at `q=0`. Coulomb softening `0.01` stays out of the bubble `q̄→0` limit.

---

## 4. Separation from remaining tickets and labels

| ID / hold | Status | Separation from this design review |
|-----------|--------|------------------------------------|
| Intersection SCR labels | Window membership only. Both species-local coordinates must satisfy `0 < q_bar_σ <= 0.25` and `0 <= omega_bar_σ <= 0.15` after `|ζ| <= 0.2` | Moriya-control labels are not a WT identity, not current conservation, and not Q-WT1 close. Minority remaps at `IG-EDGE-Q` / `IG-EDGE-W` / `IG-CORNER` stay `outside SCR control` |
| **Q-Fe1** | Document-only input convention. Live ledger unedited | Occupancy / `ζ` / `Δ` remain caller inputs. They are not a `q→0` design |
| **Q-Fe2** | Document-only confirmation. Live ledger unedited | Mass source is not a WT limit |
| **Q-Fe3** | Document-only confirmation. Live ledger unedited | Density seed is not a WT limit |
| **Q-N1** | OPEN | Continuum Parquet definition is not Q-WT1 |
| **Q-EP1** | OPEN | Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD | Pre-block is not a full ladder pass and not Q-WT1 close |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | No Keldysh ingest |
| T2 **AUTH-K4** / **K5** / **K7** | OPEN | Spin-channel ownership unchanged |
| T3 **AUTH-K2** / **K6** / **K8** / **K9** / **K10** / **K12** | `HELD` / `NON-APPROVED` / OPEN | Dual-Res lifecycle, `Π₄` / 676, PHYSICS stamps, quarkyon, transfer, and new live runs stay held |

Live [`open_questions.md`](open_questions.md) still lists Q-Fe1–Q-Fe3, Q-N1, Q-WT1, and Q-EP1 as OPEN. Document-only Fe records do not close those live tickets.

---

## 5. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| Q-WT1 | OPEN |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| `open_questions.md` | Unedited |
| `governance_lock.md` | Unedited |
| `physics_sc_claimed` | `false` |

This review does not open `src/` / `tests/` / CMake. Existing WT / floor / pre-block holdings were read only.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records a Q-WT1 continuum Ward–Takahashi `q→0` limit and `q_floor` design review. Status is `Q_WT1_DESIGN_REVIEW_OPEN`. Claim is `plausibility_only`. Q-WT1 remains OPEN. WT projection stays off by default. The Stage 0 card forbids treating a `q=0` kernel value as card state. Current discipline rejects `q=0` first, applies `q_floor=1.0e-4` after rejection, and logs `omega_near_mu_blocked` after that reject. Those holdings are not the continuum WT `q→0` design named by Q-WT1. Intersection SCR labels, Q-Fe1–Q-Fe3 document-only records, Q-N1, and Q-EP1 do not close Q-WT1. Q-μ remains HOLD as a full low-T ladder pass. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. T2 remains OPEN. T3 remains `HELD` / `NON-APPROVED`. Residuals stay unmerged. `"n/a"` strings stay strings. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** The Stage 0 ban, `q_floor`, and `omega_near_mu_blocked` keep the kernel off singular or ill-conditioned neighborhoods. They do not supply the continuum WT `q→0` limit. Keeping WT projection off preserves diagnostic WT without claiming a Ward identity.

**Proposal.** Keep Q-WT1 OPEN. Keep WT diagnostic and projection off. Do not evaluate the kernel at `q=0`. Do not treat `q_floor`, floor samples, `omega_near_mu_blocked`, Gate 2 PASS, intersection labels, or a WT residual drop as Goldstone or Ward–Takahashi closure. Do not close Q-N1, Q-EP1, or Q-μ from this review. Do not merge residuals. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this review.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Q-WT1 close. Not Goldstone closure. Not Ward–Takahashi closure.
- WT projection stays off by default. Diagnostic WT is not a Ward identity.
- Stage 0 `q=0` ban, `q_floor=1.0e-4`, and `omega_near_mu_blocked` are not the continuum `q→0` design.
- Intersection SCR labels do not close Q-WT1.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Q-N1 and Q-EP1 remain OPEN. Q-μ pre-block is not a full low-T ladder pass.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
