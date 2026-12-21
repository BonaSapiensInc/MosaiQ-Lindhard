# Phase 1 port — AUTH-K5 `spin_polarized=1` and KBE `n_spin=1` ownership / enablement review

**Status:** `AUTH_K5_REVIEW_OPEN`. Third and final of the T2 sequential gates. `claim: plausibility_only`. AUTH-K5 remains OPEN and unapproved after AUTH-K7 and AUTH-K4. Not AUTH close. Not `spin_polarized=1` enablement. Not KBE `n_spin=1` open. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) · [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md) · [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md) · [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md) · [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md) · [`../00_design_plan.md`](../00_design_plan.md)  
**Track:** `T2`  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `AUTH-K5-SPIN-POLARIZED-ENABLEMENT-REVIEW-001` |
| Live ticket | AUTH-K5. Opening Keldysh `spin_polarized=1` and KBE `n_spin=1` |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this review |
| Slot owner | Keldysh |
| Prior T2 gates | [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md) and [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md). Both remain OPEN and unapproved |
| T2 sequence | Third and final of the T2 sequential gates |
| `status` | `AUTH_K5_REVIEW_OPEN` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| AUTH-K5 | OPEN. Unapproved. Currently 0 |
| Ticket rewrite | None. This review does not open `spin_polarized=1` or KBE `n_spin=1` |

This packet records why AUTH-K5 remains OPEN and unapproved after AUTH-K7 and AUTH-K4, and it restates the ownership boundary for held `spin_polarized=0` and the recorded KBE / metadata `n_spin` defaults, including separation from the Q-Fe1 caller-input convention for `ζ`, `Δ`, and occupancy. Live AUTH-K5 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `7a9ad69f7c607868c0e2fd70d91f60283808a52c` |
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
| T2 AUTH-K7 / AUTH-K4 | Already reviewed. Both remain OPEN and unapproved |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Why AUTH-K5 remains OPEN and unapproved after AUTH-K7 and AUTH-K4

| Holding | Current record | Why this is not AUTH-K5 approval or close |
|---------|----------------|-------------------------------------------|
| Live AUTH-K5 text | Ticket remains “Opening Keldysh `spin_polarized=1` and KBE `n_spin=1`”. Reason: currently 0. Owned by Keldysh | No later matching user AUTH rewrites that ticket. This review does not rewrite it |
| Close condition | [`open_questions.md`](open_questions.md) §1: the corresponding AUTH is stated explicitly by the user, and the scope matches the ticket ID | A memo, report, smoke pass, T1 close, T2 draft, AUTH-K7 review, or AUTH-K4 review does not close a ticket |
| T1 close | AUTH-K1 and AUTH-K11 CLOSED at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` | Closed scope is boundary naming and `jsonl_manifest_v1` verification only. Keldysh flag enablement stays excluded |
| AUTH-K7 review | [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md). `AUTH_K7_REVIEW_OPEN` | First T2 gate. A `g_s` once rule does not open `spin_polarized=1` or KBE `n_spin=1` |
| AUTH-K4 review | [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md). `AUTH_K4_REVIEW_OPEN` | Second T2 gate. A zero `chi_spin_retarded` export does not open those flags |
| T2 ownership audit | [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) | Read-only audit. AUTH-K4 / AUTH-K5 / AUTH-K7 remain OPEN |
| T2 contract draft | [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md). `DRAFT_AWAITING_AUTH` | Dry handoff fields. Sample JSONL is not Keldysh ingest and is not AUTH |
| Roadmap hold | [`roadmap.md`](roadmap.md) §7.2: this port’s smokes must not fill `spin_polarized=1` | Smoke hold. The hold is not AUTH-K5 |
| Design-plan contract | [`../00_design_plan.md`](../00_design_plan.md) §2.3 and §3.2: `spin_polarized=0` means stepper `n_spin=2`. Lindhard has no matching flag | Recorded boundary. A held default is not enablement AUTH |
| Checkpoint object | Keldysh `src/io/MosaiqHdf5Io.hpp`: `spin_polarized{0}`, HDF5 metadata `n_spin{1}` | Checkpoint citation is read-only. It is not an AUTH close and not a Keldysh write |
| Public bridge | `CausalPrimitives.hpp` has no `spin_polarized` or `n_spin` symbol | Absence of a symbol is the locked public surface. It is not a ticket rewrite |
| Lindhard `simulator/` | No `spin_polarized` or `n_spin` symbol | Lindhard-local Fe channels remain non-owning observers of those Keldysh flags |
| Q-Fe1 convention | [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md). Document-only | Caller `ζ`, `Δ`, and occupancy do not open Keldysh `spin_polarized=1` |
| This review | `AUTH_K5_REVIEW_OPEN` | Restates the holding. Does not issue AUTH-K5 |

AUTH-K5 therefore stays OPEN and unapproved after AUTH-K7 and AUTH-K4. Keldysh remains the owner of `spin_polarized` and KBE `n_spin` until a matching user AUTH changes that holding.

This review is the third and final T2 sequential gate. Walking AUTH-K5 last does not close AUTH-K7, AUTH-K4, or T2.

---

## 3. Explicit ownership boundary for held defaults

AUTH-K5 “currently 0” is the unopened enablement of `spin_polarized=1` and KBE `n_spin=1`. That ticket holding is distinct from the recorded metadata and stepper values.

| Field | Holding |
|-------|---------|
| `owner` | Keldysh |
| `lindhard_role` | `non_owning_observer` |
| AUTH-K5 currently | `0`. Enablement of `spin_polarized=1` and KBE `n_spin=1` stays closed |
| Checkpoint `spin_polarized` | Default `{0}` on `MosaiqCheckpointMeta` |
| Checkpoint HDF5 metadata `n_spin` | Default `{1}` on `MosaiqCheckpointMeta`. This metadata default is not stepper `n_spin` |
| Design-plan / stepper rule | `spin_polarized=0` means collision / coherent stepper `n_spin=2`. Observed in `MosaiqAeKbeCollisionStepper` and `MosaiqAeKbeCoherentStepper` as `(spin_polarized == 0) ? 2.0 : 1.0` |
| KBE `n_spin=1` | Opens only if `spin_polarized` leaves `0`. AUTH-K5 currently keeps that open forbidden |
| Lindhard flag | Absent. Lindhard has no matching `spin_polarized` or `n_spin` switch |
| Public bridge | Symbols absent |
| Phase 1 headers | Symbols absent |
| Phase 1 Fe channels | Majority / minority / transverse / charge maps stay Lindhard-local. They do not write Keldysh flags |

**Separation from Q-Fe1.** Caller-input `ζ`, `Δ`, and occupancy stay on the Lindhard Phase 1 / Q-Fe1 convention. They are not Keldysh `spin_polarized` and they are not KBE `n_spin`.

| Q-Fe1 holding | What it is | Why it does not open AUTH-K5 |
|---------------|------------|------------------------------|
| `ζ` | Caller polarization `(n_↑ − n_↓)/n` | A Lindhard occupancy input is not Keldysh `spin_polarized=1` |
| Majority / minority occupancy | `n_σ = n (1 ± ζ)/2` | Species densities are not KBE `n_spin` |
| `Δ` | Optional caller exchange splitting. Default held `0` | An optional `Δ` input is not `spin_polarized=1` |
| Smoke seeds `ζ=0` / `ζ=0.05` | Engineering parameters on the current smoke path | Smoke polarization seeds do not promote Keldysh flags |
| Fixed-`ζ` remap | Current Phase 1 / numeric-run map | A remap of caller `ζ` does not open KBE `n_spin=1` |
| Grand-canonical `μ_↑ = μ_↓` / exchange-field | Distinct from the fixed-`ζ` remap | Choosing or withholding that map does not open AUTH-K5 |

Held forbiddens:

| Field | Holding |
|-------|---------|
| `spin_polarized_promote` | `forbidden` |
| `kbe_n_spin_1_open` | `forbidden` |
| Inferring Keldysh polarization from Lindhard `ζ` | Forbidden |
| Treating HDF5 metadata `n_spin{1}` as stepper `n_spin=1` | Forbidden. Stepper `n_spin` follows `spin_polarized` |
| Treating AUTH-K5 currently `0` as a KBE `n_spin=0` default | Forbidden. The ticket currently-0 holding is unopened enablement |
| Phase 1 smoke promotion of `spin_polarized=1` | Forbidden |
| `keldysh_src_injection` | `forbidden` |
| `direct_cmake_header_linking` | `forbidden` |

---

## 4. Strict decoupling from AUTH-K7, AUTH-K4, and remaining tickets

AUTH-K5 owns only `spin_polarized` / KBE `n_spin` enablement. Adjacent tickets stay separate.

| ID | Status | Decoupling from this AUTH-K5 review |
|----|--------|-------------------------------------|
| **AUTH-K5** | OPEN. Unapproved. Currently 0 | This review leaves that holding unchanged |
| **AUTH-K7** | Already reviewed. Remains OPEN and unapproved | `g_s` / `spin_degeneracy=2` ownership. A once-`g_s` rule does not open `spin_polarized=1` |
| **AUTH-K4** | Already reviewed. Remains OPEN and unapproved | `chi_spin_retarded` ownership. An unfilled zero export does not open KBE `n_spin=1` |
| **AUTH-K1** | CLOSED within approved T1 boundary scope | Boundary naming is not `spin_polarized` AUTH |
| **AUTH-K11** | CLOSED within approved T1 manifest / schema scope | Manifest / schema verification is not flag enablement |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | Ingest stays deferred. This review does not ingest |
| T3 **AUTH-K2** | `HELD` / `NON-APPROVED` / OPEN | Dual-Res lifecycle beyond read-only inspection |
| T3 **AUTH-K6** | `HELD` / `NON-APPROVED` / OPEN | `Π₄` / 676 comparison contracts |
| T3 **AUTH-K8** | `HELD` / `NON-APPROVED` / OPEN | PHYSICS PASS / SC promotion |
| T3 **AUTH-K9** | `HELD` / `NON-APPROVED` / OPEN | `src/quarkyon/` / Doc 30 |
| T3 **AUTH-K10** | `HELD` / `NON-APPROVED` / OPEN | Doc 31 transfer / Hodge embed |
| T3 **AUTH-K12** | `HELD` / `NON-APPROVED` / OPEN | New live runs past sealed `0o444` |
| **Q-Fe1** | Document-only record in [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md). Live ledger unedited | `ζ` / `Δ` / occupancy remain caller inputs. They do not open Keldysh flags |
| **Q-Fe2** | Document-only record in [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md). Live ledger unedited | Mass-source ticket. Production mass stays `1836.15267343` |
| **Q-Fe3** | Document-only record in [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md). Live ledger unedited | Hodge `r_s` is density only |
| **Q-N1** | OPEN | Continuum Parquet definition |
| **Q-WT1** | OPEN | WT diagnostic. Flooring is not Goldstone closure |
| **Q-EP1** | OPEN | Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD | Pre-block, `T=0` numeric run, and S6 CTest are not a full ladder pass |

AUTH-K5 stays independent of those tickets. Reviewing `spin_polarized` / `n_spin` enablement does not close AUTH-K7, AUTH-K4, T3, or physics Q-items, and it does not promote Q-μ. Completing the three T2 sequential reviews does not close T2.

---

## 5. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| `spin_polarized` | Held `{0}`. `spin_polarized=1` unopened |
| KBE stepper `n_spin` | Held `2` while `spin_polarized=0`. KBE `n_spin=1` unopened |
| HDF5 metadata `n_spin` | Held `{1}`. Distinct from stepper `n_spin` |
| AUTH-K5 | OPEN. Unapproved. Currently 0 |
| AUTH-K7 / AUTH-K4 | Already reviewed. Both remain OPEN and unapproved |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN. This review is gate 3 only. Completing the sequence does not close T2 |
| T3 | HELD / NON-APPROVED |
| Q-Fe1–Q-Fe3 | Document-only records. Live ledger unedited |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| Q-μ full ladder | HOLD |
| `open_questions.md` | Unedited by this review. Live AUTH-K5 text remains there |
| `governance_lock.md` | Unedited by this review |
| `physics_sc_claimed` | `false` |

This review does not open `src/` / `tests/` / CMake.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records an AUTH-K5 `spin_polarized=1` and KBE `n_spin=1` ownership / enablement review. Status is `AUTH_K5_REVIEW_OPEN`. Claim is `plausibility_only`. This is the third and final of the T2 sequential gates, after [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md) and [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md). AUTH-K5 remains OPEN and unapproved after AUTH-K7 and AUTH-K4. Live ticket text stays owned by [`open_questions.md`](open_questions.md) and was not edited. Keldysh remains the owner of `spin_polarized` and KBE `n_spin`. Lindhard remains a non-owning observer. AUTH-K5 currently remains `0`. Checkpoint `spin_polarized` default remains `{0}`. HDF5 metadata `n_spin` default remains `{1}`. Stepper `n_spin` remains `2` while `spin_polarized=0`. Q-Fe1 caller `ζ`, `Δ`, and occupancy remain separate from those Keldysh flags. AUTH-K7 and AUTH-K4 remain OPEN and unapproved. AUTH-K3 remains deferred. T3 remains HELD. Q-Fe1–Q-Fe3 remain document-only records with ledgers unedited. Q-WT1, Q-N1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full ladder. Residuals stay unmerged. `"n/a"` strings stay strings. [`governance_lock.md`](governance_lock.md) was not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No enablement. No ingest. No push.

**Inference.** Restating the held `spin_polarized=0` boundary after AUTH-K7 and AUTH-K4 keeps Keldysh flags closed without converting that recorded default into AUTH-K5. Distinguishing AUTH-K5 currently `0`, HDF5 metadata `n_spin{1}`, and stepper `n_spin=2` keeps the unopened enablement from being rewritten as a fabricated `n_spin=0` default. Q-Fe1 caller `ζ` does not become Keldysh `spin_polarized`.

**Proposal.** Keep AUTH-K5 OPEN and unapproved. Do not close AUTH-K5 from this review. Do not open `spin_polarized=1` or KBE `n_spin=1`. Do not treat Q-Fe1 `ζ`, `Δ`, or occupancy as those Keldysh flags. Keep AUTH-K7 and AUTH-K4 OPEN. Keep AUTH-K3 deferred. Keep T3 held. Keep Q-Fe1–Q-Fe3 as document-only records. Keep Q-WT1, Q-N1, and Q-EP1 OPEN. Keep Q-μ HOLD as a full ladder. Do not merge residuals. Do not fill `chi_spin_retarded`. Do not reapply `spin_degeneracy=2` onto spin blocks. Do not read Dual-Res. Do not repair Keldysh. Do not edit `open_questions.md` or `governance_lock.md` from this review. Do not push this branch from this review.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not AUTH-K5 approval. Not AUTH-K5 close.
- AUTH-K5 remains OPEN and unapproved after AUTH-K7 and AUTH-K4. Currently 0.
- Held `spin_polarized{0}` is the recorded default. It is not AUTH-K5.
- HDF5 metadata `n_spin{1}` is not stepper `n_spin=1`.
- AUTH-K5 currently `0` is not a KBE `n_spin=0` default.
- Stepper `n_spin=2` remains the held rule while `spin_polarized=0`.
- No `spin_polarized=1` or KBE `n_spin=1` open.
- Q-Fe1 caller `ζ`, `Δ`, and occupancy do not open those Keldysh flags.
- AUTH-K7 and AUTH-K4 remain OPEN and unapproved. This AUTH-K5 review does not close them.
- Completing the three T2 sequential reviews does not close T2.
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
