# Phase 1 port — AUTH-K5 standalone decision note

**Status:** `AUTH_K5_STANDALONE_DECISION`. Standalone AUTH-K5 review and decision on `spin_polarized=1` and KBE `n_spin=1` enablement after the AUTH-K7 and AUTH-K4 standalone decisions. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Live AUTH-K5, live AUTH-K4, and live AUTH-K7 remain OPEN in [`open_questions.md`](open_questions.md). Not a live-ledger close. Not enablement. Not T2 close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) · [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) · [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md) · [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md) · [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md)  
**Track:** `T2`  
**Authored:** 2026-12-23  
**Baseline HEAD (parent / pre-commit):** `376a7b39c7d9e2ad24dc03c9f3a7c069d3eaf8ed`  
**Recorded in commit:** `2ac64558be584b63b62c71858f36f71ea9863971`

---

## 0. Decision header

| Field | Value |
|-------|-------|
| `decision_id` | `AUTH-K5-STANDALONE-DECISION-001` |
| Live ticket | AUTH-K5. Opening Keldysh `spin_polarized=1` and KBE `n_spin=1` |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this note. Live AUTH-K5 remains OPEN |
| Prior AUTH-K7 standalone decision | [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) at `64d3183a050a73a87fd25731aeb1967824c874f8`. `AUTH_K7_STANDALONE_DECISION`. Live AUTH-K7 remains OPEN |
| Prior AUTH-K4 standalone decision | [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) at `376a7b39c7d9e2ad24dc03c9f3a7c069d3eaf8ed`. `AUTH_K4_STANDALONE_DECISION`. Live AUTH-K4 remains OPEN |
| Prior T2 standalone criteria | [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md). `T2_STANDALONE_REVIEW_CRITERIA` |
| Prior AUTH-K5 review | [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md). `AUTH_K5_REVIEW_OPEN` |
| `status` | `AUTH_K5_STANDALONE_DECISION` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Live AUTH-K5 | OPEN. Unapproved. Currently `0`. This note does not rewrite the live ledger |
| Live AUTH-K7 / AUTH-K4 | OPEN. Unapproved. This note does not close live AUTH-K7 or live AUTH-K4 |
| T2 | OPEN. Unapproved. Not closed as a whole |
| Ticket rewrite | None. This note does not close AUTH-K5, AUTH-K4, or AUTH-K7 in [`open_questions.md`](open_questions.md) |
| Enablement | None. `spin_polarized{0}` stays held. KBE `n_spin=1` stays closed |

This packet records a standalone AUTH-K5 review and decision after the AUTH-K4 standalone decision note at `376a7b39c7d9e2ad24dc03c9f3a7c069d3eaf8ed`. The decision holds Keldysh ownership of `spin_polarized` and KBE `n_spin`, and it keeps `spin_polarized{0}` closed. It does not close AUTH-K5, AUTH-K4, or AUTH-K7 in the live ledger, does not open `spin_polarized=1` or KBE `n_spin=1`, and does not close T2. Live AUTH text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md). [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) and [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) are left intact.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard parent / pre-commit HEAD | `376a7b39c7d9e2ad24dc03c9f3a7c069d3eaf8ed` |
| Commit SHA where this note was recorded | `2ac64558be584b63b62c71858f36f71ea9863971` |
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

AUTH-K5 follows the AUTH-K7 and AUTH-K4 standalone decisions. AUTH-K7 or AUTH-K4 remaining OPEN in the live ledger does not skip AUTH-K5, and this AUTH-K5 decision does not close live AUTH-K7 or live AUTH-K4.

| Field | Holding |
|-------|---------|
| Sequence | Third and final T2 standalone gate, after [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) and [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) |
| Ticket scope | Opening Keldysh `spin_polarized=1` and KBE `n_spin=1`. Currently `0` |
| `owner` | Keldysh |
| `lindhard_role` | `non_owning_observer` |
| Lindhard flag | Absent. Lindhard has no matching `spin_polarized` or `n_spin` switch |
| Checkpoint object | Keldysh `src/io/MosaiqHdf5Io.hpp`: `spin_polarized{0}`, HDF5 metadata `n_spin{1}`. Read-only citation |
| Public bridge | Symbols absent |
| Phase 1 headers | Symbols absent |
| Live AUTH-K7 | Remains OPEN. [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) is not rewritten |
| Live AUTH-K4 | Remains OPEN. [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) is not rewritten |

Lindhard does not write, infer, or promote `spin_polarized` or KBE `n_spin`. A `g_s` once rule from the AUTH-K7 decision does not open those flags. A zero `chi_spin_retarded` export from the AUTH-K4 decision does not open those flags.

---

## 3. Held enablement and stepper rules

| Prerequisite | Required holding | Fail if |
|--------------|------------------|---------|
| Held `spin_polarized` | Checkpoint default `spin_polarized{0}` stays held. `spin_polarized_promote=forbidden` | `spin_polarized=0` is lifted without a matching AUTH-K5 |
| HDF5 metadata `n_spin` | Default `{1}` is metadata, not stepper `n_spin` | Metadata `n_spin{1}` is treated as stepper `n_spin=1` |
| Stepper rule | `spin_polarized=0` means stepper `n_spin=2` | Stepper `n_spin` is treated as `1` while `spin_polarized=0` |
| KBE `n_spin=1` | Opens only if `spin_polarized` leaves `0`. `kbe_n_spin_1_open=forbidden` | KBE `n_spin=1` is opened from this standalone decision |
| AUTH-K5 currently `0` | Unopened enablement. Not a KBE `n_spin=0` default | AUTH-K5 currently `0` is rewritten as a fabricated `n_spin=0` default |
| Phase 1 smoke | Phase 1 smoke promotion of `spin_polarized=1` is forbidden | A Phase 1 smoke pass is treated as AUTH-K5 enablement |
| This note | Does not lift `spin_polarized{0}` and does not open KBE `n_spin=1` | This decision is treated as AUTH-K5 close or as flag enablement |

Held forbiddens:

| Field | Holding |
|-------|---------|
| `spin_polarized_promote` | `forbidden` |
| `kbe_n_spin_1_open` | `forbidden` |
| Inferring Keldysh polarization from Lindhard `ζ` | Forbidden |
| Treating HDF5 metadata `n_spin{1}` as stepper `n_spin=1` | Forbidden. Stepper `n_spin` follows `spin_polarized` |
| Phase 1 smoke promotion of `spin_polarized=1` | Forbidden |
| `keldysh_src_injection` | `forbidden` |
| `direct_cmake_header_linking` | `forbidden` |

KBE stepper `n_spin` remains `2` while `spin_polarized=0`. Observed collision / coherent stepper rule: `(spin_polarized == 0) ? 2.0 : 1.0`. That recorded default is the held boundary. It is not AUTH-K5.

---

## 4. Q-Fe1 non-conflation

Caller polarization `ζ`, optional exchange splitting `Δ` (default held `0`), and occupancy `n_σ = n(1±ζ)/2` (or the fixed-`ζ` remap) remain Lindhard Phase 1 / Q-Fe1 caller inputs. They are not Keldysh `spin_polarized=1` and they are not KBE `n_spin=1` enablement flags.

| Q-Fe1 holding | What it is | Why it does not open AUTH-K5 |
|---------------|------------|------------------------------|
| `ζ` | Caller polarization `(n_↑ − n_↓)/n` | A Lindhard occupancy input is not Keldysh `spin_polarized=1` |
| Majority / minority occupancy | `n_σ = n (1 ± ζ)/2` | Species densities are not KBE `n_spin` |
| `Δ` | Optional caller exchange splitting. Default held `0` | An optional `Δ` input is not `spin_polarized=1` |
| Smoke seeds `ζ=0` / `ζ=0.05` | Engineering parameters on the current smoke path | Smoke polarization seeds do not promote Keldysh flags |
| Fixed-`ζ` remap | Current Phase 1 / numeric-run map | A remap of caller `ζ` does not open KBE `n_spin=1` |
| Grand-canonical `μ_↑ = μ_↓` / exchange-field | Distinct from the fixed-`ζ` remap | Choosing or withholding that map does not open AUTH-K5 |

Phase 1 Fe majority / minority / transverse / charge maps stay Lindhard-local. They do not write Keldysh flags. Q-Fe1 remains a document-only record in [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md). The live Q ledger stays unedited.

---

## 5. Downstream / global isolation

Walking AUTH-K5 last does not close AUTH-K7, AUTH-K4, or T2.

| ID | Status after this decision | Isolation |
|----|----------------------------|-----------|
| **AUTH-K5** | Live ledger OPEN. Unapproved. Currently `0` | This note does not edit [`open_questions.md`](open_questions.md) |
| **AUTH-K7** | Live ledger OPEN. Unapproved | This note does not close live AUTH-K7 and does not rewrite [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) |
| **AUTH-K4** | Live ledger OPEN. Unapproved | This note does not close live AUTH-K4, does not fill `chi_spin_retarded`, and does not rewrite [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md) |
| T2 | OPEN. Unapproved. Not closed as a whole | Completing the AUTH-K5 standalone decision does not close T2 |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | Flag holding is not ingest. This note does not ingest |
| T3 | `HELD` / `NON-APPROVED` | AUTH-K5 decision does not lift T3 |
| Q-μ full `80→0` K ladder | HOLD | AUTH-K5 decision is not a full ladder pass |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN | AUTH-K5 decision does not close those Q items |

Completing the three T2 standalone decisions does not close T2, does not lift AUTH-K3, T3, or Q-μ HOLD, and does not close Q-WT1, Q-N1, or Q-EP1.

---

## 6. Residual and guard checks

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `residuals_merged` | `false` | Hedin Mix and Parquet algebraic residuals are merged |
| `na_preserved_as_string` | `true`. `"n/a"` is not numeric `0` | `"n/a"` is rewritten as `0` |
| `allow_promote` | `0` | Auto-promote, or `allow_promote` change from this note |
| `physics_sc_claimed` | `false` | AUTH-K5 decision raises PHYSICS / SC |
| `dualres_reads` | `0` | Dual-Res bytes are read as a physics payload |
| `lindhard_jellium_dual_used` | `0` | Jellium is treated as Dual-Res |
| Keldysh | Read-only. Observed dirty porcelain **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` preserved | Keldysh is ingested, written, reverted, or cleaned |
| Dual-Res | Hash / stat only. sha256 `a72071c7…8f3b6`, `0o444`, `2026-11-18 23:03:58 KST` | Seal is opened or rewritten |
| Live ledger | [`open_questions.md`](open_questions.md) unedited | AUTH-K5, AUTH-K4, or AUTH-K7 is marked closed in the live ledger from this note |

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
| AUTH-K5 standalone decision | Recorded. Live AUTH-K5 remains OPEN in [`open_questions.md`](open_questions.md) |
| AUTH-K7 | Live ledger OPEN. Standalone decision note left intact |
| AUTH-K4 | Live ledger OPEN. Standalone decision note left intact. `chi_spin_retarded` remains unfilled |
| T2 | OPEN. Unapproved. Not closed as a whole |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE` |
| T3 | `HELD` / `NON-APPROVED` |
| Q-μ full `80→0` K ladder | HOLD |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| `spin_polarized` | Held `{0}`. `spin_polarized=1` unopened |
| KBE stepper `n_spin` | Held `2` while `spin_polarized=0`. KBE `n_spin=1` unopened |
| HDF5 metadata `n_spin` | Held `{1}`. Distinct from stepper `n_spin` |
| Residuals | Unmerged. `"n/a"` preserved |
| `physics_sc_claimed` | `false` |
| `allow_promote` | `0` |
| `open_questions.md` / `governance_lock.md` | Unedited |
| `src/` / `tests/` / CMake | Not opened by this note |

---

## 8. Fact / Inference / Proposal

**Fact.** This file records an AUTH-K5 standalone decision note. Status is `AUTH_K5_STANDALONE_DECISION`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The note is anchored to [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md), [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md), [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md), and [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md), after the AUTH-K4 standalone decision at `376a7b39c7d9e2ad24dc03c9f3a7c069d3eaf8ed`. AUTH-K5 follows AUTH-K7 and AUTH-K4 without closing live AUTH-K7 or live AUTH-K4. Keldysh remains owner of `spin_polarized` and KBE `n_spin`. Lindhard remains `non_owning_observer` with no matching flag. `spin_polarized{0}` stays held. `spin_polarized_promote=forbidden`. HDF5 metadata `n_spin{1}` is metadata, not stepper `n_spin`. `spin_polarized=0` means stepper `n_spin=2`. KBE `n_spin=1` stays closed. `kbe_n_spin_1_open=forbidden`. Phase 1 smoke promotion of `spin_polarized=1` is forbidden. Q-Fe1 caller `ζ`, optional `Δ` (default held `0`), and occupancy `n_σ = n(1±ζ)/2` (or the fixed-`ζ` remap) are not Keldysh enablement flags. T2 is not closed as a whole. AUTH-K3 remains `DEFERRED_OUT_OF_SCOPE`. T3 remains HELD. Q-μ remains HOLD. Q-WT1, Q-N1, and Q-EP1 remain OPEN. Residuals stay unmerged with `"n/a"` preserved. Keldysh dirty porcelain observed **46**, prior lock observation **49**. Dual-Res hash / stat only. `dualres_reads=0`. `lindhard_jellium_dual_used=0`. Live AUTH-K5, live AUTH-K4, and live AUTH-K7 remain OPEN because [`open_questions.md`](open_questions.md) was not edited. This note does not open `src/` / `tests/` / CMake. No push.

**Inference.** A standalone AUTH-K5 decision can hold `spin_polarized{0}` and the stepper `n_spin=2` rule without converting that holding into a live-ledger close, flag enablement, or T2 close. Leaving [`open_questions.md`](open_questions.md) unedited keeps AUTH-K5, AUTH-K4, and AUTH-K7 OPEN until a later matching user AUTH names each ticket. Q-Fe1 caller `ζ` does not become Keldysh `spin_polarized`. HDF5 metadata `n_spin{1}` does not become stepper `n_spin=1`.

**Proposal.** Keep live AUTH-K5, live AUTH-K4, and live AUTH-K7 OPEN until later matching user AUTH and explicit ledger edits that name each ticket. Do not lift `spin_polarized=0`. Do not open KBE `n_spin=1`. Do not treat Q-Fe1 `ζ`, `Δ`, or occupancy as those Keldysh flags. Do not treat HDF5 metadata `n_spin{1}` as stepper `n_spin=1`. Do not close T2. Do not lift AUTH-K3, T3, or Q-μ HOLD. Do not close Q-WT1, Q-N1, or Q-EP1. Do not merge residuals or convert `"n/a"` to numeric `0`. Do not raise `physics_sc_claimed`. Do not ingest or write Keldysh. Do not read Dual-Res. Do not edit `open_questions.md` or `governance_lock.md` from this note. Do not rewrite [`auth_k7_standalone_decision_note.md`](auth_k7_standalone_decision_note.md) or [`auth_k4_standalone_decision_note.md`](auth_k4_standalone_decision_note.md). Do not push this branch from this note.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not close AUTH-K5 in the live ledger. [`open_questions.md`](open_questions.md) remains unedited. Live AUTH-K5 remains OPEN.
- Does not close AUTH-K4 in the live ledger. Live AUTH-K4 remains OPEN.
- Does not close AUTH-K7 in the live ledger. Live AUTH-K7 remains OPEN.
- Does not close T2 as a whole.
- Does not lift AUTH-K3.
- Does not lift T3.
- Does not lift Q-μ HOLD.
- Does not close Q-WT1, Q-N1, or Q-EP1.
- Does not raise `physics_sc_claimed`.
- Does not push this branch.
- Held `spin_polarized{0}` is the recorded default. It is not AUTH-K5.
- HDF5 metadata `n_spin{1}` is not stepper `n_spin=1`.
- AUTH-K5 currently `0` is not a KBE `n_spin=0` default.
- Stepper `n_spin=2` remains the held rule while `spin_polarized=0`.
- No `spin_polarized=1` or KBE `n_spin=1` open.
- Q-Fe1 caller `ζ`, `Δ`, and occupancy do not open those Keldysh flags.
- No `chi_spin_retarded` fill from this note.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Output claim remains `plausibility_only`.
- `allow_promote=0`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, ingest, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
