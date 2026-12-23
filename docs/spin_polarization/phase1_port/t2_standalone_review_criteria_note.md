# Phase 1 port — T2 standalone review criteria note

**Status:** `T2_STANDALONE_REVIEW_CRITERIA`. User-approved standalone review criteria for T2 without `MosaiQ-Keldysh` integration. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. AUTH-K7, AUTH-K4, and AUTH-K5 remain OPEN and unapproved. Not AUTH close. Not T2 promotion. Not Keldysh ingest. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`t2_hold_decision_note.md`](t2_hold_decision_note.md) · [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) · [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md) · [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md) · [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md) · [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md) · [`auth_k3_deferral_preconditions_note.md`](auth_k3_deferral_preconditions_note.md) · [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md) · [`q_mu_80_to_0k_pre_audit_checklist.md`](q_mu_80_to_0k_pre_audit_checklist.md)  
**Track:** `T2`  
**Authored:** 2026-12-23

---

## 0. Note header

| Field | Value |
|-------|-------|
| `review_id` | `T2-STANDALONE-REVIEW-CRITERIA-001` |
| Live T2 set | AUTH-K7, AUTH-K4, AUTH-K5 |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this note |
| Prior T2 hold decision | [`t2_hold_decision_note.md`](t2_hold_decision_note.md). `T2_REMAINS_OPEN_UNAPPROVED` |
| Prior sequential reviews | [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md). `AUTH_K7_REVIEW_OPEN`. [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md). `AUTH_K4_REVIEW_OPEN`. [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md). `AUTH_K5_REVIEW_OPEN` |
| Prior Q-μ pre-audit checklist | [`q_mu_80_to_0k_pre_audit_checklist.md`](q_mu_80_to_0k_pre_audit_checklist.md) at `2197fee6ca1911f4cb4e4f49fa8d7fbd61c058df`. `Q_MU_80_TO_0K_PRE_AUDIT_CHECKLIST`. `allow_promote=0` |
| `status` | `T2_STANDALONE_REVIEW_CRITERIA` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| T2 | OPEN. Unapproved |
| Keldysh integration | None. This note is a Lindhard-local standalone review. No ingest |
| Ticket rewrite | None. This note does not close AUTH-K7, AUTH-K4, or AUTH-K5 |

This packet records the user-approved standalone review criteria for T2 without `MosaiQ-Keldysh` integration, after the Q-μ `80→0` K pre-audit checklist at `2197fee6ca1911f4cb4e4f49fa8d7fbd61c058df`. Live T2 text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md). Naming the sequential criteria does not close the tickets, does not fill Keldysh slots, and does not integrate Keldysh.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this note | `2197fee6ca1911f4cb4e4f49fa8d7fbd61c058df` |
| Base anchor | `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Prior lock observation of Keldysh HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Local observed Keldysh `origin/main` / HEAD | `5861f7e713d7f07bd645f721f92862c835d413e7` |
| Keldysh dirty porcelain | **46** observed. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` still present. Read-only. Not ingested, written, reverted, or cleaned |
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime | `0o444`, `2026-11-18 23:03:58 KST` |
| `dualres_reads` | `0` |
| `lindhard_jellium_dual_used` | `0` |
| `physics_sc_claimed` | `false` |
| `allow_promote` | `0` |
| `direct_cmake_header_linking` | `forbidden` |
| `keldysh_src_injection` | `forbidden` |
| `dual_res_equivalence_claim` | `forbidden` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Production `ion_mass_ratio` | `1836.15267343` |
| Public bridge | `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` unchanged |
| `evaluate_lindhard` | Four-argument signature unchanged |
| AUTH-K1 / AUTH-K11 | CLOSED within approved T1 boundary / manifest scope |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | OPEN. Unapproved |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None. This step does not push |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res. Dual-Res verification for this note is hash and stat only. Paths in this document are repository-relative. `MosaiQ-Keldysh` citations in this note are read-only ownership records. They are not Keldysh integration.

---

## 2. Sequential order and current OPEN holding

Standalone T2 review walks the tickets in this order. Completing a review does not authorize the next ticket and does not close T2.

| Order | Ticket | Current status | Prior review | Why this is not a close |
|-------|--------|----------------|--------------|-------------------------|
| 1 | **AUTH-K7** | OPEN. Unapproved | [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md). `AUTH_K7_REVIEW_OPEN` | Restating `g_s` / `spin_degeneracy=2` ownership is not AUTH-K7 and is not automatic T2 promotion |
| 2 | **AUTH-K4** | OPEN. Unapproved | [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md). `AUTH_K4_REVIEW_OPEN` | Restating `chi_spin_retarded` ownership is not a slot fill and is not AUTH-K4 |
| 3 | **AUTH-K5** | OPEN. Unapproved. Currently `0` | [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md). `AUTH_K5_REVIEW_OPEN` | Restating held `spin_polarized=0` is not `spin_polarized=1` or KBE `n_spin=1` enablement |

Live [`open_questions.md`](open_questions.md) still lists AUTH-K7, AUTH-K4, and AUTH-K5 as OPEN. A later matching user AUTH that names the ticket remains required after any future standalone review. [`t2_hold_decision_note.md`](t2_hold_decision_note.md) already recorded `T2_REMAINS_OPEN_UNAPPROVED`. This note does not reverse that hold.

---

## 3. AUTH-K7 standalone criteria

AUTH-K7 remains the first T2 gate. The standalone review checks the spin-degeneracy / `g_s` policy boundary against the production path. Listing the criteria does not close AUTH-K7.

| Criterion | Required holding | Fail if |
|-----------|------------------|---------|
| Ticket scope | Spin-block `spin_degeneracy=2` reapplication policy. Stage 1 `g_s` table remains the owner map | AUTH-K7 is treated as AUTH-K4 fill or AUTH-K5 enablement |
| Production kernel | Four-argument `evaluate_lindhard(q, omega, tau, gamma)`. No `g_s` argument. No spin argument | `g_s` is added to `evaluate_lindhard` |
| Reduced bubble | `evaluate_lindhard`, `real_lindhard_kk`, and `imaginary_lindhard` return reduced \(\tilde{\chi}\) with no `g_s` | A spin-degeneracy factor is planted on the production kernel |
| Unpolarized DOS | Lindhard assembly applies \(D=3n/(2E_F)\) once. Natural \(\chi=D\tilde{\chi}\). Do not multiply by another `2` | Unpolarized path extra `×2` after \(D\) |
| Per-spin longitudinal | DOS is \(D_\sigma\). Do not also apply unpolarized \(D\) or `spin_degeneracy` | Longitudinal path extra `spin_degeneracy=2` |
| Stage 2 Path B | `g_s=1` on the spin adapter. Do not inherit charge `spin_degeneracy=2` | Charge `×2` is inherited onto the spin adapter |
| Keldysh `Π₄` | Default `spin_degeneracy{2.0}` stays on charge / pair assembly, outside `lindhard_static_divided_difference` | Spin blocks reapply `spin_degeneracy=2` (`×2`) |
| Phase 1 Fe channels | Majority / minority / transverse maps remain non-owning observers. Charge / `Π₄` assembly keeps `×2`. Spin blocks do not reapply `×2` | Double `g_s` moves the `ζ=0` static charge sum or \(\langle m^2\rangle\) |
| Held forbiddens | `spin_block_reapply_x2=forbidden`. `evaluate_lindhard_gs=forbidden` | Either forbidden is lifted without a matching AUTH-K7 |
| Production path | `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` default. Public `CausalPrimitives.hpp` unchanged | AUTH-K7 review is used to widen the production API |

AUTH-K7 review first does not open AUTH-K4 or AUTH-K5.

---

## 4. AUTH-K4 standalone criteria

AUTH-K4 remains the second T2 gate, after AUTH-K7. The standalone review checks `chi_spin_retarded` ownership, schema, and rollback prerequisites. Listing them does not fill the slot and does not close AUTH-K4.

| Criterion | Required holding | Fail if |
|-----------|------------------|---------|
| Sequence | AUTH-K4 review stays after AUTH-K7. AUTH-K7 remaining OPEN does not skip AUTH-K4, and AUTH-K4 review does not close AUTH-K7 | AUTH-K4 is opened from AUTH-K7 review or from T2 packet completion |
| Ticket scope | Spin-channel ownership changes for Keldysh `chi_spin_retarded` | AUTH-K4 is treated as `spin_polarized=1` or KBE `n_spin=1` enablement |
| Ownership | Owner remains Keldysh / Stage design. Lindhard remains `non_owning_observer` | Lindhard writes or fills `chi_spin_retarded` |
| Schema | Inspected export units remain Hartree and fractional `(k, q)`. Crystal `(k, k−q)` and reciprocal `G` stay in Keldysh. Dry T2 boundary schema remains `t2_spin_boundary_v1` with `chi_spin_retarded_fill=forbidden` and `live_keldysh_ingest=false` | Lindhard reduced `q̄ = \|q\|/k_F` numbers are copied into the Hartree / fractional `(k, q)` slot. Sample JSONL is treated as live ingest |
| Rollback prerequisite | A later AUTH-K4, if ever issued, must name a rollback that restores the inspected zero export and the `fill=forbidden` lock. This note does not issue that rollback | A missing rollback is treated as permission to fill, or a fill is left in place without a named restore path |
| Inspected export | Zero matrix. Outer-export default `zero_square` when `spin_polarized=0` | Zero export is treated as fill authorization |
| Jellium fill | Jellium SCR / Hedin fill forbidden | Phase 1 majority / minority bubble, Hedin Mix residual, Parquet algebraic residual, or Kim–Moriya `plausibility_only` kernel value is written into `chi_spin_retarded` |
| Q-Fe1 smoke-seed reuse | Forbidden. `ζ=0` / `ζ=0.05`, `q_bar=0.50`, `omega_bar=0.30`, charge / spin couplings `0.40` / `0.20` stay engineering seeds | Those seeds are reused as a Keldysh spin-channel payload |
| Continuum / in-grid values | Forbidden as a replacement for the zero export | `evaluate_lindhard` values or in-grid `χ` values replace the inspected export |
| Public bridge | Symbol absent. No `keldysh_src_injection`. No `direct_cmake_header_linking` | AUTH-K4 review is used to inject Keldysh `src/` or link the public header |

AUTH-K4 review second does not open AUTH-K5.

---

## 5. AUTH-K5 standalone criteria

AUTH-K5 remains the third and final T2 gate, after AUTH-K7 and AUTH-K4. The standalone review checks `spin_polarized=1` and KBE `n_spin=1` enablement ownership. Listing the criteria does not lift `spin_polarized=0` and does not close AUTH-K5.

| Criterion | Required holding | Fail if |
|-----------|------------------|---------|
| Sequence | AUTH-K5 review stays after AUTH-K7 and AUTH-K4. Completing the sequence does not close T2 | AUTH-K5 is opened from AUTH-K7 or AUTH-K4 review |
| Ticket scope | Opening Keldysh `spin_polarized=1` and KBE `n_spin=1`. Currently `0` | AUTH-K5 currently `0` is treated as a KBE `n_spin=0` default |
| Ownership | Keldysh owns `spin_polarized` and KBE `n_spin`. Lindhard remains `non_owning_observer`. Lindhard has no matching flag | Lindhard infers or writes those flags |
| Held `spin_polarized` | Checkpoint default `spin_polarized{0}`. Enablement stays closed | `spin_polarized=0` is lifted without a matching AUTH-K5 |
| HDF5 metadata `n_spin` | Default `{1}` is metadata, not stepper `n_spin` | Metadata `n_spin{1}` is treated as stepper `n_spin=1` |
| Stepper rule | `spin_polarized=0` means stepper `n_spin=2` | Stepper `n_spin` is treated as `1` while `spin_polarized=0` |
| KBE `n_spin=1` | Opens only if `spin_polarized` leaves `0`. AUTH-K5 currently keeps that open forbidden | KBE `n_spin=1` is opened from this standalone review |
| Q-Fe1 `ζ` | Caller polarization. Not Keldysh `spin_polarized=1` | Lindhard `ζ` is conflated with `spin_polarized` |
| Q-Fe1 `Δ` | Optional caller exchange splitting. Default held `0`. Not `spin_polarized=1` | `Δ` is treated as AUTH-K5 enablement |
| Q-Fe1 occupancy | `n_σ = n(1±ζ)/2`. Not KBE `n_spin` | Occupancy or the fixed-`ζ` remap is treated as KBE `n_spin=1` |
| Held forbiddens | `spin_polarized_promote=forbidden`. `kbe_n_spin_1_open=forbidden`. Phase 1 smoke promotion of `spin_polarized=1` forbidden | AUTH-K5 currently `0` is lifted, or `spin_degeneracy=2` is reapplied onto spin blocks from AUTH-K5 |

Walking AUTH-K5 last does not close AUTH-K7, AUTH-K4, or T2.

---

## 6. Shared guards

| Guard | Holding |
|-------|---------|
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest. This T2 note is decoupled from AUTH-K3 |
| Keldysh | Read-only. Observed dirty porcelain **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` preserved. No ingest, write, revert, or clean |
| Dual-Res | Sealed. sha256 `a72071c7…8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. `dualres_reads=0`. `lindhard_jellium_dual_used=0` |
| Residuals | Hedin Mix and Parquet algebraic residuals stay unmerged. `"n/a"` preserved as a string. Not numeric `0` |
| Per-ticket AUTH | AUTH-K7, AUTH-K4, and AUTH-K5 each still need their own matching user AUTH. One ticket’s standalone review does not authorize the others |
| External slot decoupling | `chi_spin_retarded`, `spin_polarized` / KBE `n_spin`, and `Π₄` `spin_degeneracy` stay on Keldysh / Stage / charge assembly |
| T3 | `HELD` / `NON-APPROVED`. This note does not lift T3 |
| Q-μ `80→0 K` | HOLD. `allow_promote=0`. This note does not lift HOLD |
| Q-WT1 / Q-N1 / Q-EP1 | Remain OPEN |
| Q-Fe1–Q-Fe3 | Document-only records. Live ledger unedited |
| `src/` / `tests/` / CMake | Not opened by this note |
| `open_questions.md` / `governance_lock.md` | Unedited |
| Push | None |

Recorded residual holdings that a later T2 review must keep unmerged:

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"` |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |

---

## 7. Remaining holds

| ID / hold | Status |
|-----------|--------|
| **AUTH-K7** | OPEN. Unapproved. No spin-block `×2` reapplication. No `g_s` on `evaluate_lindhard` |
| **AUTH-K4** | OPEN. Unapproved. `chi_spin_retarded` fill forbidden |
| **AUTH-K5** | OPEN. Unapproved. Currently `0`. `spin_polarized=0` held |
| T2 | OPEN. Unapproved. This note does not authorize T2 gates |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T3 | `HELD` / `NON-APPROVED` |
| Q-μ full ladder | HOLD |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| Residuals | Unmerged. `"n/a"` preserved |
| `physics_sc_claimed` | `false`. This note does not raise it |
| `allow_promote` | `0` |

---

## 8. Fact / Inference / Proposal

**Fact.** This file records a T2 standalone review criteria note. Status is `T2_STANDALONE_REVIEW_CRITERIA`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The note sits after the Q-μ `80→0` K pre-audit checklist at `2197fee6ca1911f4cb4e4f49fa8d7fbd61c058df`. Standalone T2 review order remains AUTH-K7, then AUTH-K4, then AUTH-K5. All three remain OPEN and unapproved. AUTH-K7 criteria keep the spin-degeneracy / `g_s` policy on the Stage 1 owner map, forbid reapplying `spin_degeneracy=2` (`×2`) onto spin blocks, and forbid adding `g_s` to `evaluate_lindhard`. AUTH-K4 criteria keep `chi_spin_retarded` on Keldysh / Stage design, name ownership / schema / rollback prerequisites after AUTH-K7, and forbid jellium SCR / Hedin fill and Q-Fe1 smoke-seed reuse. AUTH-K5 criteria keep enablement ownership on Keldysh after AUTH-K7 and AUTH-K4, forbid lifting `spin_polarized=0`, and forbid conflating Q-Fe1 `ζ` / `Δ` / occupancy with enablement flags. AUTH-K3 remains `DEFERRED_OUT_OF_SCOPE`. Keldysh stays read-only at observed dirty porcelain **46**, prior lock observation **49**. Dual-Res remains sealed `0o444` with `dualres_reads=0` and `lindhard_jellium_dual_used=0`. Residuals stay unmerged with `"n/a"` preserved. T3 remains `HELD` / `NON-APPROVED`. Q-μ remains HOLD. Q-WT1, Q-N1, and Q-EP1 remain OPEN. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. This note does not open `src/` / `tests/` / CMake. No Keldysh integration. No push.

**Inference.** Recording standalone T2 criteria without Keldysh integration keeps the sequential reviews from being reused as AUTH, as a slot fill, or as flag enablement. AUTH-K7, AUTH-K4, and AUTH-K5 stay independent: a `g_s` once rule is not a `chi_spin_retarded` fill, and a zero export is not `spin_polarized=1`.

**Proposal.** Keep AUTH-K7, AUTH-K4, AUTH-K5, and T2 OPEN and unapproved. Do not reapply `spin_degeneracy=2` onto spin blocks. Do not add `g_s` to `evaluate_lindhard`. Do not fill `chi_spin_retarded`. Do not lift `spin_polarized=0`. Do not open KBE `n_spin=1`. Do not integrate or ingest Keldysh. Do not lift AUTH-K3, T3, or Q-μ HOLD. Do not close Q-WT1, Q-N1, or Q-EP1. Do not authorize `physics_sc_claimed=true`. Do not read Dual-Res. Do not repair Keldysh. Do not edit `open_questions.md` or `governance_lock.md`. Do not push this branch from this note.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not close AUTH-K7, AUTH-K4, or AUTH-K5.
- Does not lift T3.
- Does not lift Q-μ HOLD.
- Does not close Q-WT1, Q-N1, or Q-EP1.
- Does not authorize `physics_sc_claimed=true`.
- Does not push this branch.
- Standalone review is not Keldysh integration and not Keldysh ingest.
- AUTH-K7 review is not automatic T2 promotion.
- AUTH-K4 review is not a `chi_spin_retarded` fill.
- AUTH-K5 currently `0` is unopened enablement, not a KBE `n_spin=0` default.
- Q-Fe1 `ζ` / `Δ` / occupancy are not Keldysh enablement flags.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- AUTH-K3 remains deferred. T2 remains OPEN and unapproved. T3 remains HELD / NON-APPROVED.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Output claim remains `plausibility_only`.
- `allow_promote=0`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
