# Phase 1 port — AUTH-K4 standalone decision note

**Status:** `AUTH_K4_STANDALONE_DECISION`. Standalone AUTH-K4 review and decision on `chi_spin_retarded` ownership after the AUTH-K7 standalone decision. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Live AUTH-K4 and live AUTH-K7 remain OPEN in [`open_questions.md`](open_questions.md). Not a live-ledger close. Not a slot fill. Not T2 close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) · [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md) · [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md) · [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md) · [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md)  
**Track:** `T2`  
**Authored:** 2026-12-23

---

## 0. Decision header

| Field | Value |
|-------|-------|
| `decision_id` | `AUTH-K4-STANDALONE-DECISION-001` |
| Live ticket | AUTH-K4. Spin-channel ownership changes for Keldysh `chi_spin_retarded` |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this note. Live AUTH-K4 remains OPEN |
| Prior AUTH-K7 standalone decision | [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) at `64d3183a050a73a87fd25731aeb1967824c874f8`. `AUTH_K7_STANDALONE_DECISION`. Live AUTH-K7 remains OPEN |
| Prior T2 standalone criteria | [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md). `T2_STANDALONE_REVIEW_CRITERIA` |
| Prior AUTH-K4 review | [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md). `AUTH_K4_REVIEW_OPEN` |
| `status` | `AUTH_K4_STANDALONE_DECISION` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Live AUTH-K4 | OPEN. Unapproved. This note does not rewrite the live ledger |
| Live AUTH-K7 | OPEN. Unapproved. This note does not close live AUTH-K7 |
| T2 | OPEN. Unapproved. AUTH-K5 remains OPEN |
| Ticket rewrite | None. This note does not close AUTH-K4 or AUTH-K7 in [`open_questions.md`](open_questions.md) |
| Slot fill | None. `chi_spin_retarded` remains unfilled |

This packet records a standalone AUTH-K4 review and decision after the AUTH-K7 standalone decision note at `64d3183a050a73a87fd25731aeb1967824c874f8`. The decision holds Keldysh / Stage ownership of `chi_spin_retarded` and the fill prohibition. It does not close AUTH-K4 or AUTH-K7 in the live ledger, does not fill the slot, does not open AUTH-K5, and does not close T2. Live AUTH text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md). [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) is left intact.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this note | `64d3183a050a73a87fd25731aeb1967824c874f8` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res. Dual-Res verification for this note is hash and stat only. Paths in this document are repository-relative. Keldysh checkpoint citations are read-only ownership records. They are not Keldysh ingest.

---

## 2. Sequence and ownership

AUTH-K4 follows the AUTH-K7 standalone decision. AUTH-K7 remaining OPEN in the live ledger does not skip AUTH-K4, and this AUTH-K4 decision does not close live AUTH-K7.

| Field | Holding |
|-------|---------|
| Sequence | Second T2 standalone gate, after [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) |
| Ticket scope | Spin-channel ownership changes for Keldysh `chi_spin_retarded` |
| `owner` | Keldysh / Stage design |
| `lindhard_role` | `non_owning_observer` |
| Checkpoint object | `MosaiqCheckpointBoson::chi_spin_retarded` in Keldysh `src/io/MosaiqHdf5Io.hpp`. Read-only citation |
| Inspected export | Zero matrix on the inspected HDF5 export paths. Outer-export default is `zero_square` when `spin_polarized=0` |
| Public bridge | Symbol absent |
| Phase 1 headers | Symbol absent |
| Live AUTH-K7 | Remains OPEN. [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) is not rewritten |

Lindhard does not write or fill `chi_spin_retarded`. A zero export is not fill authorization. A `g_s` once rule from the AUTH-K7 decision does not fill that slot.

---

## 3. Schema and rollback prerequisites

| Prerequisite | Required holding | Fail if |
|--------------|------------------|---------|
| Units | Hartree and fractional `(k, q)`. Not Lindhard reduced `q̄ = \|q\|/k_F` | Lindhard reduced `q̄` numbers are copied into the Hartree / fractional `(k, q)` slot |
| Crystal mesh | Crystal `(k, k−q)` and reciprocal `G` remain in Keldysh. `accumulate_channel_pi4` is not replaced by `evaluate_lindhard` | Lindhard kernel values replace the Keldysh mesh |
| Dry boundary schema | `t2_spin_boundary_v1` keeps `chi_spin_retarded_fill=forbidden` and `live_keldysh_ingest=false` | Sample JSONL is treated as live ingest, or the fill lock is dropped |
| Rollback | Any future AUTH-K4, if ever issued, requires an explicit rollback restoring the inspected zero export and `fill=forbidden` | A missing rollback is treated as permission to fill, or a fill is left in place without a named restore path |
| This note | Does not issue that rollback and does not fill the slot | This decision is treated as AUTH-K4 close or as a fill |

The dry T2 boundary schema remains a Lindhard-local record. It is not a live Keldysh ingest.

---

## 4. Explicit forbiddens

| Forbidden | Holding |
|-----------|---------|
| `chi_spin_retarded_fill` | `forbidden` |
| `jellium_scr_fill` | `forbidden`. No jellium SCR fill |
| `jellium_hedin_fill` | `forbidden`. No jellium Hedin fill |
| Q-Fe1 smoke-seed reuse | Forbidden. `ζ=0` / `ζ=0.05`, `q_bar=0.50`, `omega_bar=0.30`, charge / spin couplings `0.40` / `0.20` stay engineering seeds. They are not a Keldysh spin-channel payload |
| Continuum Fe `evaluate_lindhard` values | Forbidden as a replacement for the zero export |
| In-grid `χ` values | Forbidden as a replacement for the zero export |
| Unit hedge | Forbidden. Do not copy `q̄` numbers into a Hartree / fractional `(k, q)` slot |
| `keldysh_src_injection` | `forbidden` |
| `direct_cmake_header_linking` | `forbidden` |

A Phase 1 majority / minority bubble, a Hedin Mix residual, a Parquet algebraic residual, or a Kim–Moriya `plausibility_only` kernel value does not become `chi_spin_retarded`. Those records stay Lindhard-local.

---

## 5. Downstream T2 isolation

| ID | Status after this decision | Isolation |
|----|----------------------------|-----------|
| **AUTH-K4** | Live ledger OPEN. Unapproved | This note does not edit [`open_questions.md`](open_questions.md) |
| **AUTH-K7** | Live ledger OPEN. Unapproved | This note does not close live AUTH-K7 and does not rewrite [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) |
| **AUTH-K5** | OPEN. Unapproved. `spin_polarized=0`. `kbe_n_spin_1_open=forbidden` | A zero `chi_spin_retarded` export does not open `spin_polarized=1` or KBE `n_spin=1` |
| T2 | OPEN. Unapproved. Not closed as a whole | Completing the AUTH-K4 standalone decision does not authorize AUTH-K5 or T2 |

Walking AUTH-K4 second does not open AUTH-K5, and it does not close T2.

---

## 6. Residual and guard checks

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `residuals_merged` | `false` | Hedin Mix and Parquet algebraic residuals are merged |
| `na_preserved_as_string` | `true`. `"n/a"` is not numeric `0` | `"n/a"` is rewritten as `0` |
| `allow_promote` | `0` | Auto-promote, or `allow_promote` change from this note |
| `physics_sc_claimed` | `false` | AUTH-K4 decision raises PHYSICS / SC |
| `dualres_reads` | `0` | Dual-Res bytes are read as a physics payload |
| `lindhard_jellium_dual_used` | `0` | Jellium is treated as Dual-Res |
| Keldysh | Read-only. Observed dirty porcelain **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` preserved | Keldysh is ingested, written, reverted, or cleaned |
| Dual-Res | Hash / stat only. sha256 `a72071c7…8f3b6`, `0o444`, `2026-11-18 23:03:58 KST` | Seal is opened or rewritten |
| Live ledger | [`open_questions.md`](open_questions.md) unedited | AUTH-K4 or AUTH-K7 is marked closed in the live ledger from this note |

Recorded residual holdings that this decision must keep unmerged:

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
| AUTH-K4 standalone decision | Recorded. Live AUTH-K4 remains OPEN in [`open_questions.md`](open_questions.md) |
| AUTH-K7 | Live ledger OPEN. Standalone decision note left intact |
| AUTH-K5 | OPEN. Unapproved. `spin_polarized=0`. Not opened by this note |
| T2 | OPEN. Unapproved. Not closed as a whole |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE` |
| T3 | `HELD` / `NON-APPROVED` |
| Q-μ full `80→0` K ladder | HOLD |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| `chi_spin_retarded` | Unfilled. Fill forbidden |
| Residuals | Unmerged. `"n/a"` preserved |
| `physics_sc_claimed` | `false` |
| `allow_promote` | `0` |
| `open_questions.md` / `governance_lock.md` | Unedited |
| `src/` / `tests/` / CMake | Not opened by this note |

---

## 8. Fact / Inference / Proposal

**Fact.** This file records an AUTH-K4 standalone decision note. Status is `AUTH_K4_STANDALONE_DECISION`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The note is anchored to [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md), [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md), and [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md), after the AUTH-K7 standalone decision at `64d3183a050a73a87fd25731aeb1967824c874f8`. AUTH-K4 follows AUTH-K7 without closing live AUTH-K7. Keldysh / Stage remains owner of `chi_spin_retarded`. Lindhard remains `non_owning_observer`. Schema units remain Hartree and fractional `(k, q)`. Dry `t2_spin_boundary_v1` keeps `chi_spin_retarded_fill=forbidden` and `live_keldysh_ingest=false`. Any future AUTH-K4 still requires an explicit rollback restoring the inspected zero export and `fill=forbidden`. Jellium SCR / Hedin fill, Q-Fe1 smoke-seed reuse, continuum / in-grid `χ` replacement, `keldysh_src_injection`, and `direct_cmake_header_linking` remain forbidden. AUTH-K5 remains OPEN with `spin_polarized=0` and `kbe_n_spin_1_open=forbidden`. T2 is not closed as a whole. Residuals stay unmerged with `"n/a"` preserved. Keldysh dirty porcelain observed **46**, prior lock observation **49**. Dual-Res hash / stat only. `dualres_reads=0`. `lindhard_jellium_dual_used=0`. Live AUTH-K4 and live AUTH-K7 remain OPEN because [`open_questions.md`](open_questions.md) was not edited. AUTH-K3 remains deferred. T3 remains HELD. Q-μ remains HOLD. Q-WT1, Q-N1, and Q-EP1 remain OPEN. This note does not open `src/` / `tests/` / CMake. No push.

**Inference.** A standalone AUTH-K4 decision can hold the unfilled `chi_spin_retarded` slot without converting that holding into a live-ledger close, a fill, or AUTH-K5 enablement. Leaving [`open_questions.md`](open_questions.md) unedited keeps AUTH-K4 and AUTH-K7 OPEN until a later matching user AUTH names each ticket.

**Proposal.** Keep live AUTH-K4 and live AUTH-K7 OPEN until later matching user AUTH and explicit ledger edits that name each ticket. Do not fill `chi_spin_retarded`. Do not reuse Q-Fe1 smoke seeds as a spin-channel payload. Do not replace the zero export with continuum or in-grid `χ` values. Do not open AUTH-K5. Do not lift `spin_polarized=0`. Do not close T2. Do not lift AUTH-K3, T3, or Q-μ HOLD. Do not close Q-WT1, Q-N1, or Q-EP1. Do not merge residuals or convert `"n/a"` to numeric `0`. Do not raise `physics_sc_claimed`. Do not ingest or write Keldysh. Do not read Dual-Res. Do not edit `open_questions.md` or `governance_lock.md` from this note. Do not rewrite [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md). Do not push this branch from this note.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not close AUTH-K4 in the live ledger. [`open_questions.md`](open_questions.md) remains unedited. Live AUTH-K4 remains OPEN.
- Does not close AUTH-K7 in the live ledger. Live AUTH-K7 remains OPEN.
- Does not open AUTH-K5.
- Does not close T2 as a whole.
- Does not lift AUTH-K3.
- Does not lift T3.
- Does not lift Q-μ HOLD.
- Does not close Q-WT1, Q-N1, or Q-EP1.
- Does not raise `physics_sc_claimed`.
- Does not push this branch.
- No `chi_spin_retarded` fill.
- No jellium SCR / Hedin fill.
- No Q-Fe1 smoke-seed reuse.
- No continuum or in-grid `χ` replacement of the zero export.
- No `spin_polarized=1` or KBE `n_spin=1` enablement.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Output claim remains `plausibility_only`.
- `allow_promote=0`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, ingest, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
