# Phase 1 port — AUTH-K4 `chi_spin_retarded` spin-channel ownership review

**Status:** `AUTH_K4_REVIEW_OPEN`. Second of the T2 sequential gates. `claim: plausibility_only`. AUTH-K4 remains OPEN and unapproved after AUTH-K7. Not AUTH close. Not a `chi_spin_retarded` fill. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) · [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md) · [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md) · [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md) · [`../00_design_plan.md`](../00_design_plan.md)  
**Track:** `T2`  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `AUTH-K4-SPIN-CHANNEL-OWNERSHIP-REVIEW-001` |
| Live ticket | AUTH-K4. Spin-channel ownership changes for Keldysh `chi_spin_retarded` |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this review |
| Slot owner | Keldysh / Stage design |
| Prior T2 gate | [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md). `AUTH_K7_REVIEW_OPEN`. AUTH-K7 remains OPEN and unapproved |
| T2 sequence | Second of the T2 sequential gates. AUTH-K5 stays later and still OPEN |
| `status` | `AUTH_K4_REVIEW_OPEN` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| AUTH-K4 | OPEN. Unapproved |
| Ticket rewrite | None. This review does not change `chi_spin_retarded` ownership |

This packet records why AUTH-K4 remains OPEN and unapproved after AUTH-K7, and it restates the existing `chi_spin_retarded` ownership rule, including the prohibition on jellium SCR / Hedin fills and on Q-Fe1 smoke-seed reuse. Live AUTH-K4 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `ed6cb566bf1bd9646b19ebfb040f202c65dd7ab9` |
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
| AUTH-K1 / AUTH-K11 | CLOSED within approved T1 boundary / manifest scope at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K7 | Already reviewed. Remains OPEN and unapproved |
| T2 AUTH-K5 | OPEN. Decoupled from this AUTH-K4 review |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Why AUTH-K4 remains OPEN and unapproved after AUTH-K7

| Holding | Current record | Why this is not AUTH-K4 approval or close |
|---------|----------------|-------------------------------------------|
| Live AUTH-K4 text | Ticket remains “Spin-channel ownership changes for Keldysh `chi_spin_retarded`”. Reason: currently owned by Keldysh / Stage design. Jellium fill remains forbidden | No later matching user AUTH rewrites that ticket. This review does not rewrite it |
| Close condition | [`open_questions.md`](open_questions.md) §1: the corresponding AUTH is stated explicitly by the user, and the scope matches the ticket ID | A memo, report, smoke pass, T1 close, T2 draft, or AUTH-K7 review does not close a ticket |
| T1 close | AUTH-K1 and AUTH-K11 CLOSED at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` | Closed scope is boundary naming and `jsonl_manifest_v1` verification only. Keldysh physics-slot writes stay excluded |
| AUTH-K7 review | [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md). `AUTH_K7_REVIEW_OPEN` | First T2 gate. A `g_s` once rule does not fill `chi_spin_retarded` and does not close AUTH-K4 |
| T2 ownership audit | [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) | Read-only audit. AUTH-K4 / AUTH-K5 / AUTH-K7 remain OPEN |
| T2 contract draft | [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md). `DRAFT_AWAITING_AUTH` | Dry handoff fields. Sample JSONL is not Keldysh ingest and is not AUTH |
| Governance lock | [`governance_lock.md`](governance_lock.md): do not fill `chi_spin_retarded` with jellium SCR / Hedin | Lock citation. The lock is not AUTH-K4 |
| Design-plan contract | [`../00_design_plan.md`](../00_design_plan.md) §3.2: inspected HDF5 exports are a zero matrix. Units are Hartree and fractional `(k, q)`, not `q̄ = \|q\|/k_F` | Recorded boundary. A zero export is not a fill authorization |
| Checkpoint object | Keldysh `src/io/MosaiqHdf5Io.hpp` holds `chi_spin_retarded` on the boson block | Checkpoint citation is read-only. It is not an AUTH close and not a Keldysh write |
| Public bridge | `CausalPrimitives.hpp` has no `chi_spin_retarded` symbol | Absence of a symbol is the locked public surface. It is not a ticket rewrite |
| Lindhard `simulator/` | No `chi_spin_retarded` symbol | Lindhard-local Fe channels remain non-owning observers of that Keldysh slot |
| In-grid numeric run | [`kim_moriya_in_grid_numeric_run_report.md`](kim_moriya_in_grid_numeric_run_report.md). `chi_spin_retarded_filled=false` | Kernel evaluation is not a slot fill and is not AUTH-K4 |
| This review | `AUTH_K4_REVIEW_OPEN` | Restates the holding. Does not issue AUTH-K4 |

AUTH-K4 therefore stays OPEN and unapproved after AUTH-K7. Keldysh / Stage design remains the owner of `chi_spin_retarded` until a matching user AUTH changes that holding.

This review is the second T2 sequential gate. Walking AUTH-K4 after AUTH-K7 does not open AUTH-K5.

---

## 3. Explicit `chi_spin_retarded` ownership rule

| Field | Holding |
|-------|---------|
| `owner` | Keldysh / Stage design |
| `lindhard_role` | `non_owning_observer` |
| Checkpoint object | `MosaiqCheckpointBoson::chi_spin_retarded` in `src/io/MosaiqHdf5Io.hpp` |
| Inspected export | Zero matrix on the inspected HDF5 export paths. Outer-export default is `zero_square` when `spin_polarized=0` |
| Units | Hartree and fractional `(k, q)`. Not Lindhard reduced `q̄ = \|q\|/k_F` |
| Crystal mesh | Crystal `(k, k−q)` and reciprocal `G` remain in Keldysh. `accumulate_channel_pi4` is not replaced by `evaluate_lindhard` |
| Public bridge | Symbol absent |
| Phase 1 headers | Symbol absent |

**Prohibition.** Do not fill `chi_spin_retarded` with jellium SCR / Hedin. Do not reuse Q-Fe1 smoke seeds as that fill.

Held forbiddens:

| Field | Holding |
|-------|---------|
| `chi_spin_retarded_fill` | `forbidden` |
| `jellium_scr_fill` | `forbidden` |
| `jellium_hedin_fill` | `forbidden` |
| Q-Fe1 smoke-seed reuse | Forbidden. `ζ=0` / `ζ=0.05`, `q_bar=0.50`, `omega_bar=0.30`, charge / spin couplings `0.40` / `0.20` stay engineering seeds. They are not a Keldysh spin-channel payload |
| Continuum Fe `evaluate_lindhard` values | Forbidden as a replacement for the zero export |
| In-grid `χ` values | Forbidden as a replacement for the zero export |
| Hedge of units | Forbidden. Do not copy `q̄` numbers into a Hartree / fractional `(k, q)` slot |
| `keldysh_src_injection` | `forbidden` |
| `direct_cmake_header_linking` | `forbidden` |

A Phase 1 majority / minority bubble, a Hedin Mix residual, a Parquet algebraic residual, or a Kim–Moriya `plausibility_only` kernel value does not become `chi_spin_retarded`. Those records stay Lindhard-local.

---

## 4. Strict decoupling from AUTH-K7, AUTH-K5, and remaining tickets

AUTH-K4 owns only `chi_spin_retarded` spin-channel ownership. Adjacent tickets stay separate.

| ID | Status | Decoupling from this AUTH-K4 review |
|----|--------|-------------------------------------|
| **AUTH-K4** | OPEN. Unapproved | This review leaves that holding unchanged |
| **AUTH-K7** | Already reviewed. Remains OPEN and unapproved | `g_s` / `spin_degeneracy=2` ownership. A once-`g_s` rule does not fill `chi_spin_retarded` |
| **AUTH-K5** | OPEN | `spin_polarized=1` and KBE `n_spin=1`. Currently 0. A zero `chi_spin_retarded` export does not open those flags |
| **AUTH-K1** | CLOSED within approved T1 boundary scope | Boundary naming is not `chi_spin_retarded` AUTH |
| **AUTH-K11** | CLOSED within approved T1 manifest / schema scope | Manifest / schema verification is not a slot fill |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | Ingest stays deferred. This review does not ingest |
| T3 **AUTH-K2** | `HELD` / `NON-APPROVED` / OPEN | Dual-Res lifecycle beyond read-only inspection |
| T3 **AUTH-K6** | `HELD` / `NON-APPROVED` / OPEN | `Π₄` / 676 comparison contracts |
| T3 **AUTH-K8** | `HELD` / `NON-APPROVED` / OPEN | PHYSICS PASS / SC promotion |
| T3 **AUTH-K9** | `HELD` / `NON-APPROVED` / OPEN | `src/quarkyon/` / Doc 30 |
| T3 **AUTH-K10** | `HELD` / `NON-APPROVED` / OPEN | Doc 31 transfer / Hodge embed |
| T3 **AUTH-K12** | `HELD` / `NON-APPROVED` / OPEN | New live runs past sealed `0o444` |
| **Q-Fe1** | Document-only record in [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md). Live ledger unedited | `ζ` / `Δ` / occupancy remain caller inputs. Smoke seeds stay unused as a `chi_spin_retarded` fill |
| **Q-Fe2** | Document-only record in [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md). Live ledger unedited | Mass-source ticket. Production mass stays `1836.15267343` |
| **Q-Fe3** | Document-only record in [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md). Live ledger unedited | Hodge `r_s` is density only |
| **Q-N1** | OPEN | Continuum Parquet definition |
| **Q-WT1** | OPEN | WT diagnostic. Flooring is not Goldstone closure |
| **Q-EP1** | OPEN | Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD | Pre-block, `T=0` numeric run, and S6 CTest are not a full ladder pass |

AUTH-K4 stays independent of those tickets. Reviewing `chi_spin_retarded` ownership does not close AUTH-K7, AUTH-K5, T3, or physics Q-items, and it does not promote Q-μ.

---

## 5. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| `chi_spin_retarded` | Unfilled. Inspected export remains the zero matrix |
| AUTH-K4 | OPEN. Unapproved |
| AUTH-K7 | Already reviewed. Remains OPEN and unapproved |
| AUTH-K5 | OPEN |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN. This review is gate 2 only |
| T3 | HELD / NON-APPROVED |
| Q-Fe1–Q-Fe3 | Document-only records. Live ledger unedited |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| Q-μ full ladder | HOLD |
| `open_questions.md` | Unedited by this review. Live AUTH-K4 text remains there |
| `governance_lock.md` | Unedited by this review |
| `physics_sc_claimed` | `false` |

This review does not open `src/` / `tests/` / CMake.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records an AUTH-K4 `chi_spin_retarded` spin-channel ownership review. Status is `AUTH_K4_REVIEW_OPEN`. Claim is `plausibility_only`. This is the second of the T2 sequential gates, after [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md). AUTH-K4 remains OPEN and unapproved after AUTH-K7. Live ticket text stays owned by [`open_questions.md`](open_questions.md) and was not edited. Keldysh / Stage design remains the owner of `chi_spin_retarded`. Lindhard remains a non-owning observer. Jellium SCR / Hedin fills stay forbidden. Q-Fe1 smoke seeds stay unused as a fill payload. Inspected HDF5 exports remain a zero matrix in Hartree and fractional `(k, q)`. AUTH-K7 remains OPEN and unapproved. AUTH-K5 remains OPEN and decoupled. AUTH-K3 remains deferred. T3 remains HELD. Q-Fe1–Q-Fe3 remain document-only records with ledgers unedited. Q-WT1, Q-N1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full ladder. Residuals stay unmerged. `"n/a"` strings stay strings. [`governance_lock.md`](governance_lock.md) was not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No fill. No ingest. No push.

**Inference.** Restating `chi_spin_retarded` ownership after the AUTH-K7 review keeps the Keldysh spin-channel slot empty of jellium SCR / Hedin values and of Q-Fe1 smoke seeds, without converting that recorded lock into AUTH-K4. Walking AUTH-K4 second in the T2 sequence leaves `spin_polarized` / `n_spin` on the later AUTH-K5 ticket.

**Proposal.** Keep AUTH-K4 OPEN and unapproved. Do not close AUTH-K4 from this review. Do not fill `chi_spin_retarded` with jellium SCR / Hedin, continuum Fe kernel values, in-grid `χ`, or Q-Fe1 smoke seeds. Keep AUTH-K7 OPEN. Keep AUTH-K5 OPEN. Keep AUTH-K3 deferred. Keep T3 held. Keep Q-Fe1–Q-Fe3 as document-only records. Keep Q-WT1, Q-N1, and Q-EP1 OPEN. Keep Q-μ HOLD as a full ladder. Do not merge residuals. Do not open `spin_polarized=1` or KBE `n_spin=1`. Do not read Dual-Res. Do not repair Keldysh. Do not edit `open_questions.md` or `governance_lock.md` from this review. Do not push this branch from this review.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not AUTH-K4 approval. Not AUTH-K4 close.
- AUTH-K4 remains OPEN and unapproved after AUTH-K7.
- Inspected zero-matrix export is the held Keldysh slot. It is not AUTH-K4.
- No jellium SCR / Hedin fill of `chi_spin_retarded`.
- No Q-Fe1 smoke-seed reuse as a `chi_spin_retarded` fill.
- AUTH-K7 remains OPEN and unapproved. This AUTH-K4 review does not close it.
- AUTH-K5 remains OPEN. This AUTH-K4 review does not open or close it.
- No `spin_polarized=1` or KBE `n_spin=1` open.
- AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`.
- T3 AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 remain `HELD` / `NON-APPROVED`.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Q-WT1, Q-N1, and Q-EP1 remain OPEN.
- Q-μ pre-block, `T=0` numeric run, and S6 CTest are not a full low-T ladder pass. Q-μ remains HOLD as a full ladder.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
