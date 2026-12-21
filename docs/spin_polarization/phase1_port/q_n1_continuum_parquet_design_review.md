# Phase 1 port — Q-N1 continuum Parquet `s/t/u` jellium-bubble design review

**Status:** `Q_N1_DESIGN_REVIEW_OPEN`. Design review of the jellium-bubble definition of continuum Parquet `s/t/u` after the definition-boundary record. `claim: plausibility_only`. Q-N1 remains OPEN. Not Parquet SC. Not a 676 Outer port. Not `norb==8` equivalence. Not AUTH-K6. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`q_n1_continuum_parquet_boundary_review.md`](q_n1_continuum_parquet_boundary_review.md) · [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`q_wt1_ward_takahashi_design_review.md`](q_wt1_ward_takahashi_design_review.md) · [`governance_lock.md`](governance_lock.md)  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `Q-N1-CONTINUUM-PARQUET-DESIGN-REVIEW-001` |
| Live ticket | Q-N1. Jellium-bubble definition of continuum Parquet `s/t/u` |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited |
| Prior boundary review | [`q_n1_continuum_parquet_boundary_review.md`](q_n1_continuum_parquet_boundary_review.md). `Q_N1_REVIEW_OPEN` |
| `status` | `Q_N1_DESIGN_REVIEW_OPEN` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-N1 | OPEN |

This packet records design prerequisites for the jellium-bubble definition of continuum Parquet `s/t/u` beyond the prior boundary review. It does not close Q-N1. Live Q-N1 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `32d343c914ff12b3925f5d8f21e1e051ef3a914e` |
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

| Holding | Current record | Why this is not Q-N1 close |
|---------|----------------|----------------------------|
| Live question | Jellium-bubble definition of continuum Parquet `s/t/u`. Take 676 channel names only. Device GE forbidden | The ticket asks for the bubble definition. Naming channels is not that definition |
| Prior boundary review | S8 algebraic residuals are not a definition close | A later design review does not rewrite that non-closure |
| Smoke label | `SMOKE_OUTER_PARQUET`, `α=1.0` | Engineering smoke. Cross-unlabeled from `HEDIN_SK_BASELINE` |
| Continuum bubbles | Finite scalar `s/t/u` bubbles on Fe jellium, per-channel `DX=C` | Channel names plus scalar bubbles. Not a jellium-bubble definition |
| Sample point | `q_bar=0.50`, `omega_bar=0.30`, `ζ=0.05` | Out-of-grid engineering record. `outside SCR control` |

The prior review established non-closure. This design review names what a later definition would still have to supply.

---

## 3. Design prerequisites beyond the boundary review

A later Q-N1 definition, if ever considered, would still need all of the following. Listing them here does not close Q-N1 and does not change Phase 1 code.

| Prerequisite | Requirement | Current holding |
|--------------|-------------|-----------------|
| Named jellium bubble | Define which Fe-jellium Lindhard bubble is the continuum Parquet bubble for each of `s`, `t`, and `u` | Current smoke assigns channel names plus scalar bubbles. `t` = transfer, `s` = pair, `u` = exchange. That assignment is not the definition |
| Channel-name rule | Take 676 channel names only. Device GE forbidden | Held. Naming is not a Device Outer port |
| Species-local reduction | Majority / minority / ion bubbles use species-local `τ` from species `E_F`. `k_{Fσ}` comes from spin density | Held on the smoke path. Occupancy remains a Q-Fe1 caller input |
| Continuum `norb` | Continuum default `phase1_default_norb=1`. `norb==8` construction rejected | Held |
| No 676 Outer | No 676 Device Outer port. `forbidden_device_outer_super=676` | Held |
| Residual firewall | Algebraic `r_schur` / `r_parquet_axb` stay unmerged from Hedin Mix residuals. `"n/a"` stays a string | Held |
| AUTH-K6 untouched | No `Π₄` / 676 comparison or benchmark contract | AUTH-K6 remains `HELD` / `NON-APPROVED` |
| Explicit ticket close | An explicit later Q-N1 close that names the ticket | Not recorded. Live ledger unedited |

Current smoke bubbles:

| Channel | Smoke assignment | Why this is not the Q-N1 definition |
|---------|------------------|-------------------------------------|
| `t` transfer | Majority Lindhard bubble at the smoke `(q_bar, omega_bar)` | A finite majority bubble is not a named jellium-bubble definition of transfer |
| `s` pair | Majority Lindhard bubble at `omega_bar=0` | A static pair sample is not the pair-channel definition |
| `u` exchange | Phase 1 transverse channel on Fe jellium | A transverse diagnostic bubble is not a Goldstone or exchange-channel close, and it is not Q-N1 |

Finite bubbles and small algebraic residuals do not satisfy these prerequisites.

---

## 4. Strict separations

| Holding | Separation from Q-N1 |
|---------|----------------------|
| `SMOKE_OUTER_PARQUET` algebraic residuals | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Machine residuals. Not Parquet SC. Not a definition close |
| Hedin Mix residuals | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged from the Parquet track |
| 676 Outer port | Forbidden. Continuum `s/t/u` take channel names only |
| `norb==8` equivalence | Forbidden. Continuum `norb=1` per channel |
| AUTH-K6 | `HELD` / `NON-APPROVED` / OPEN. No `Π₄` / 676 comparison contract. Q-N1 is a Lindhard definition ticket, not a Keldysh comparison AUTH |
| Two-fermion jellium vs Dual-Res | Q-N1 is a jellium-bubble definition. It is not Dual-Res and not a Dual-Res substitute |

`r_schur < 1e-8` remains an algebraic smoke gate. A value near `1e-15`, or the measured `0`, is a machine residual.

---

## 5. Remaining holds

| ID / hold | Status |
|-----------|--------|
| **Q-N1** | OPEN. This design review does not close it |
| **Q-WT1** | OPEN. WT diagnostic. Projection off |
| **Q-EP1** | OPEN. Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-Fe1** | Document-only input convention. Live ledger unedited |
| **Q-Fe2** | Document-only confirmation. Live ledger unedited |
| **Q-Fe3** | Document-only confirmation. Live ledger unedited |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |
| AUTH-K6 | HELD / NON-APPROVED |
| Residuals | Unmerged |
| `"n/a"` | String preserved. Not numeric `0` |
| `open_questions.md` | Unedited |
| `governance_lock.md` | Unedited |
| `physics_sc_claimed` | `false` |

Live [`open_questions.md`](open_questions.md) still lists Q-Fe1–Q-Fe3, Q-N1, Q-WT1, and Q-EP1 as OPEN. Document-only Fe records do not close those live tickets.

This review does not open `src/` / `tests/` / CMake. Existing Parquet smoke holdings were read only.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records a Q-N1 continuum Parquet `s/t/u` jellium-bubble design review. Status is `Q_N1_DESIGN_REVIEW_OPEN`. Claim is `plausibility_only`. Q-N1 remains OPEN. The live question is the jellium-bubble definition of continuum Parquet `s/t/u`, with 676 channel names only and Device GE forbidden. Design prerequisites named here include a named jellium bubble for each of `s`, `t`, and `u`, the channel-name rule, species-local reduction, continuum `norb=1`, no 676 Outer port, residual non-merging, AUTH-K6 held, and an explicit later ticket close. S8 `SMOKE_OUTER_PARQUET` recorded `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, and `r_mix_G="n/a"`. Those numbers stay unmerged algebraic engineering residuals. `"n/a"` stays a string. There is no 676 Outer port and no `norb==8` equivalence. Q-WT1 and Q-EP1 remain OPEN. Q-Fe1–Q-Fe3 remain document-only records with ledgers unedited. Q-μ remains HOLD as a full low-T ladder pass. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** An algebraic smoke can assign 676 channel names to finite scalar bubbles and record machine residuals without defining the jellium bubble named by Q-N1. Naming design prerequisites keeps that definition ticket separate from smoke passage, 676 Outer porting, `norb==8` locking, and AUTH-K6 comparison contracts.

**Proposal.** Keep Q-N1 OPEN. Do not treat `r_schur=0` or `r_parquet_axb=5.5511151231257827e-17` as Parquet SC or as a definition close. Do not merge residuals. Do not treat `"n/a"` as `0`. Do not open a 676 Outer port, a `norb==8` lock, or AUTH-K6. Do not close Q-WT1, Q-EP1, or Q-μ from this review. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this review.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Q-N1 close.
- `SMOKE_OUTER_PARQUET` passage is not the jellium-bubble definition of continuum Parquet `s/t/u`.
- `r_schur=0` and `r_parquet_axb=5.5511151231257827e-17` are algebraic machine residuals.
- Continuum `s/t/u` are not a 676 Outer port and not `norb==8` equivalence.
- AUTH-K6 remains HELD / NON-APPROVED.
- `"n/a"` is not numeric `0`. Residuals stay unmerged.
- Output claim remains `plausibility_only`.
- Q-WT1 and Q-EP1 remain OPEN.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Q-μ pre-block is not a full low-T ladder pass.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
