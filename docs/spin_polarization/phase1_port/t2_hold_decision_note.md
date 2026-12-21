# Phase 1 port — T2 hold decision note

**Status:** `T2_REMAINS_OPEN_UNAPPROVED`. Post-review decision to keep T2 (AUTH-K7, AUTH-K4, AUTH-K5) OPEN and unapproved. `claim: plausibility_only`. Not AUTH close. Not T2 promotion. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) · [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md) · [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md) · [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md) · [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md) · [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md)  
**Track:** `T2`  
**Authored:** 2026-12-21

---

## 0. Decision header

| Field | Value |
|-------|-------|
| `review_id` | `T2-HOLD-DECISION-NOTE-001` |
| Live T2 set | AUTH-K7, AUTH-K4, AUTH-K5 |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this note |
| Prior T2 sequential reviews | [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md). `AUTH_K7_REVIEW_OPEN`. [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md). `AUTH_K4_REVIEW_OPEN`. [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md). `AUTH_K5_REVIEW_OPEN` |
| Prior scope review | [`q_mu_80_to_0k_audit_scope_review.md`](q_mu_80_to_0k_audit_scope_review.md) at `bde6a0488cd6b26c361486a17c099e240da6f420`. `Q_MU_80_TO_0K_SCOPE_REVIEW_HOLD` |
| `status` | `T2_REMAINS_OPEN_UNAPPROVED` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| T2 | OPEN. Unapproved |
| Ticket rewrite | None. This note does not authorize T2 gates |

This packet records the post-review decision to keep T2 OPEN and unapproved after the three sequential T2 reviews and after the Q-μ `80→0` K audit scope review at `bde6a0488cd6b26c361486a17c099e240da6f420`. Completing those reviews does not close AUTH-K7, AUTH-K4, AUTH-K5, or T2. Live T2 text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this note | `bde6a0488cd6b26c361486a17c099e240da6f420` |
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
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | Reviewed. Remain OPEN and unapproved |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Post-review decision

The three T2 sequential reviews restated ownership and held forbiddens. The later Q-μ `80→0` K audit scope review left T2 OPEN. This note records the decision that follows those reviews: T2 stays OPEN and unapproved.

| Holding | Current record | Why this is not T2 approval or close |
|---------|----------------|--------------------------------------|
| Live T2 tickets | AUTH-K7, AUTH-K4, and AUTH-K5 remain OPEN in [`open_questions.md`](open_questions.md) §1 | No later matching user AUTH rewrites those tickets. This note does not rewrite them |
| Close condition | [`open_questions.md`](open_questions.md) §1: the corresponding AUTH is stated explicitly by the user, and the scope matches the ticket ID | A memo, report, smoke pass, T1 close, T2 draft, sequential review, or this decision note does not close a ticket |
| AUTH-K7 review | `AUTH_K7_REVIEW_OPEN` at `ed6cb566bf1bd9646b19ebfb040f202c65dd7ab9` | Restates `g_s` / `spin_degeneracy=2` ownership. Does not close AUTH-K7 and does not promote T2 |
| AUTH-K4 review | `AUTH_K4_REVIEW_OPEN` at `7a9ad69f7c607868c0e2fd70d91f60283808a52c` | Restates `chi_spin_retarded` ownership. Does not fill that slot and does not close AUTH-K4 |
| AUTH-K5 review | `AUTH_K5_REVIEW_OPEN` at `e3e49f262bcd4a0b283df158931c706939a83724` | Restates held `spin_polarized=0`. Currently 0. Does not open AUTH-K5 and does not close T2 |
| Q-μ `80→0` K scope review | `Q_MU_80_TO_0K_SCOPE_REVIEW_HOLD` at `bde6a0488cd6b26c361486a17c099e240da6f420` | Unexecuted audit scope. Does not open T2 |
| T2 ownership audit | [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) | Read-only audit. AUTH-K4 / AUTH-K5 / AUTH-K7 remain OPEN |
| T2 contract draft | [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md). `DRAFT_AWAITING_AUTH` | Dry handoff fields. Sample JSONL is not Keldysh ingest and is not AUTH |
| This note | `T2_REMAINS_OPEN_UNAPPROVED` | Records the hold. Does not issue T2 AUTH |

T2 therefore remains OPEN and unapproved. Walking AUTH-K7, AUTH-K4, and AUTH-K5 in sequence, and then recording Q-μ HOLD after M4, does not convert those packets into T2 authorization.

---

## 3. Per-ticket holds

### 3.1 AUTH-K7 — spin-degeneracy / `g_s`

| Field | Holding |
|-------|---------|
| Status | Reviewed. OPEN. Unapproved |
| Review | [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md). `AUTH_K7_REVIEW_OPEN` |
| Ticket | Spin-block `spin_degeneracy=2` reapplication policy changes |
| Automatic T2 promotion | None. AUTH-K7 review does not promote T2 |
| Spin-block reapplication | Forbidden. Spin blocks must not reapply `×2` |
| `evaluate_lindhard` | Four arguments. No `g_s` |

AUTH-K7 stays the first reviewed T2 gate. Review without a matching user AUTH leaves the ticket OPEN.

### 3.2 AUTH-K4 — `chi_spin_retarded`

| Field | Holding |
|-------|---------|
| Status | Reviewed. OPEN. Unapproved |
| Review | [`auth_k4_spin_channel_ownership_review.md`](auth_k4_spin_channel_ownership_review.md). `AUTH_K4_REVIEW_OPEN` |
| Ticket | Spin-channel ownership changes for Keldysh `chi_spin_retarded` |
| `chi_spin_retarded` fill | Forbidden. Jellium SCR / Hedin fill stays forbidden |
| `spin_polarized=1` / KBE `n_spin=1` | Unopened. AUTH-K4 review does not open those flags |
| Q-Fe1 smoke-seed reuse | Forbidden as a `chi_spin_retarded` fill |

AUTH-K4 stays the second reviewed T2 gate. An unfilled zero export is not AUTH-K4.

### 3.3 AUTH-K5 — `spin_polarized` / KBE `n_spin`

| Field | Holding |
|-------|---------|
| Status | Reviewed. OPEN. Unapproved |
| Review | [`auth_k5_spin_polarized_enablement_review.md`](auth_k5_spin_polarized_enablement_review.md). `AUTH_K5_REVIEW_OPEN` |
| Ticket | Opening Keldysh `spin_polarized=1` and KBE `n_spin=1` |
| Currently | `0`. Enablement stays closed |
| `spin_degeneracy=2` reapplication | Forbidden onto spin blocks. AUTH-K5 review does not reopen AUTH-K7 |
| Q-Fe1 `ζ` / `Δ` / occupancy | Remain caller inputs. They do not open Keldysh flags |

AUTH-K5 stays the third and final reviewed T2 gate. Completing the sequence does not close T2. AUTH-K5 currently `0` remains unopened enablement.

---

## 4. Checklist before any future per-ticket authorization

A later T2 authorization, if ever issued, still requires all of the following before any gate is treated as open. Listing them here does not authorize those gates.

| Check | Required holding |
|-------|------------------|
| Separate user AUTH per gate | AUTH-K7, AUTH-K4, and AUTH-K5 each need their own matching user AUTH. One ticket’s review, or a T2 packet, does not authorize the others |
| External slot decoupling | Lindhard remains a non-owning observer. `chi_spin_retarded`, `spin_polarized` / KBE `n_spin`, and `Π₄` `spin_degeneracy` stay on Keldysh / Stage / charge assembly. No `keldysh_src_injection`. No `direct_cmake_header_linking` |
| Residual non-merging | Hedin Mix `r_mix_G` / `r_mix_D` / `r_schur` and Parquet algebraic `r_schur` / `r_parquet_axb` / `r_mix_G` stay on separate labels |
| `"n/a"` | String preserved. Not numeric `0` |

Current residual holdings that a later authorization must keep unmerged:

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |

---

## 5. Remaining holds

| ID / hold | Status |
|-----------|--------|
| **AUTH-K7** | Reviewed. OPEN. Unapproved. No automatic T2 promotion |
| **AUTH-K4** | Reviewed. OPEN. Unapproved. `chi_spin_retarded` fill forbidden. No `spin_polarized=1` / KBE `n_spin=1` |
| **AUTH-K5** | Reviewed. OPEN. Unapproved. Currently `0`. No `spin_degeneracy=2` reapplication onto spin blocks |
| T2 | OPEN. Unapproved. This note does not authorize T2 gates |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. This note does not open AUTH-K3 |
| T3 | HELD / NON-APPROVED. This note does not lift T3 |
| **Q-Fe1** | Document-only input convention. Live ledger unedited |
| **Q-Fe2** | Document-only confirmation. Live ledger unedited |
| **Q-Fe3** | Document-only confirmation. Live ledger unedited |
| **Q-WT1** | OPEN |
| **Q-N1** | OPEN |
| **Q-EP1** | OPEN |
| Q-μ full ladder | HOLD. This note does not lift Q-μ HOLD |
| Residuals | Unmerged. `"n/a"` preserved |
| `open_questions.md` | Unedited |
| `governance_lock.md` | Unedited |
| `physics_sc_claimed` | `false`. This note does not raise it |

Live [`open_questions.md`](open_questions.md) still lists AUTH-K7, AUTH-K4, and AUTH-K5 OPEN, AUTH-K3 deferred, T3 HELD, Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1 OPEN, and Q-μ as a pre-block rather than a full ladder pass. Document-only Fe records do not close those live tickets.

This note does not open `src/` / `tests/` / CMake.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records a T2 hold decision note. Status is `T2_REMAINS_OPEN_UNAPPROVED`. Claim is `plausibility_only`. AUTH-K7, AUTH-K4, and AUTH-K5 were reviewed in sequence and remain OPEN and unapproved. The Q-μ `80→0` K audit scope review at `bde6a0488cd6b26c361486a17c099e240da6f420` left T2 OPEN. AUTH-K7 review does not promote T2 automatically. AUTH-K4 review leaves `chi_spin_retarded` fill forbidden and does not open `spin_polarized=1` or KBE `n_spin=1`. AUTH-K5 currently remains `0`, and `spin_degeneracy=2` is not reapplied onto spin blocks. A later per-ticket authorization still requires a separate user AUTH per gate, external slot decoupling, and residual non-merging with `"n/a"` preserved. AUTH-K3 remains deferred. T3 remains HELD. Q-Fe1–Q-Fe3 remain document-only records with ledgers unedited. Q-WT1, Q-N1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full ladder. Residuals stay unmerged. `"n/a"` strings stay strings. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This note does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** Completing the T2 sequential reviews restates ownership without converting those packets into AUTH. Keeping T2 OPEN after the `80→0` K scope review leaves `g_s`, `chi_spin_retarded`, and `spin_polarized` / `n_spin` on separate later tickets.

**Proposal.** Keep T2 OPEN and unapproved. Keep AUTH-K7, AUTH-K4, and AUTH-K5 OPEN. Do not promote T2 from the AUTH-K7 review. Do not fill `chi_spin_retarded`. Do not open `spin_polarized=1` or KBE `n_spin=1`. Do not reapply `spin_degeneracy=2` onto spin blocks. Require a separate user AUTH per gate, external slot decoupling, and residual non-merging with `"n/a"` preserved before any future per-ticket authorization. Keep AUTH-K3 deferred. Keep T3 held. Keep Q-μ HOLD as a full ladder. Keep Q-Fe1–Q-Fe3 as document-only records. Keep Q-WT1, Q-N1, and Q-EP1 OPEN. Do not merge residuals. Do not raise `physics_sc_claimed`. Do not read Dual-Res. Do not repair Keldysh. Do not edit `open_questions.md` or `governance_lock.md` from this note. Do not push this branch from this note.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not T2 authorization. Not T2 close.
- This note does not authorize T2 gates.
- AUTH-K7 remains reviewed, OPEN, and unapproved. AUTH-K7 review is not automatic T2 promotion.
- AUTH-K4 remains reviewed, OPEN, and unapproved. No `chi_spin_retarded` fill. No `spin_polarized=1` or KBE `n_spin=1`.
- AUTH-K5 remains reviewed, OPEN, and unapproved. Currently `0`. No `spin_degeneracy=2` reapplication onto spin blocks.
- Completing the three T2 sequential reviews does not close T2.
- This note does not open AUTH-K3. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`.
- This note does not lift T3. T3 AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 remain `HELD` / `NON-APPROVED`.
- This note does not lift Q-μ HOLD.
- This note does not close Q-Fe1–Q-Fe3, Q-WT1, Q-N1, or Q-EP1.
- This note does not raise `physics_sc_claimed`.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Q-WT1, Q-N1, and Q-EP1 remain OPEN.
- Q-μ remains HOLD as a full ladder.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Output claim remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
