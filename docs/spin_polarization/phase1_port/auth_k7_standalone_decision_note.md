# Phase 1 port — AUTH-K7 standalone decision note

**Status:** `AUTH_K7_STANDALONE_DECISION`. Standalone AUTH-K7 decision on the spin-degeneracy / `g_s` policy boundary versus the production path. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Live AUTH-K7 remains OPEN in [`open_questions.md`](open_questions.md). Not a live-ledger close. Not T2 close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md) · [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md) · [`t2_hold_decision_note.md`](t2_hold_decision_note.md) · [`k_ep_zero_regression_verification_note.md`](k_ep_zero_regression_verification_note.md) · [`../00_design_plan.md`](../00_design_plan.md)  
**Track:** `T2`  
**Authored:** 2026-12-23

---

## 0. Decision header

| Field | Value |
|-------|-------|
| `decision_id` | `AUTH-K7-STANDALONE-DECISION-001` |
| Live ticket | AUTH-K7. Spin-block `spin_degeneracy=2` reapplication policy changes |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this note. Live AUTH-K7 remains OPEN |
| Prior AUTH-K7 review | [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md). `AUTH_K7_REVIEW_OPEN` |
| Prior T2 standalone criteria | [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md). `T2_STANDALONE_REVIEW_CRITERIA` |
| Prior `K_ep=0` note | [`k_ep_zero_regression_verification_note.md`](k_ep_zero_regression_verification_note.md) at `5882cb4af32dab66accbefef17b76552a79db912`. `K_EP_ZERO_REGRESSION_VERIFICATION_NOTE` |
| `status` | `AUTH_K7_STANDALONE_DECISION` |
| Output claim | `plausibility_only` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Live AUTH-K7 | OPEN. Unapproved. This note does not rewrite the live ledger |
| T2 | OPEN. Unapproved. AUTH-K4 and AUTH-K5 remain OPEN |
| Ticket rewrite | None. This note does not close AUTH-K7 in [`open_questions.md`](open_questions.md) |

This packet records a standalone AUTH-K7 decision after the `K_ep=0` regression verification note at `5882cb4af32dab66accbefef17b76552a79db912`. The decision holds the Stage 1 `g_s` owner map against the production path. It does not close AUTH-K7 in the live ledger, does not open AUTH-K4 or AUTH-K5, and does not close T2. Live AUTH text stays owned by [`open_questions.md`](open_questions.md). This note does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this note | `5882cb4af32dab66accbefef17b76552a79db912` |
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

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res. Dual-Res verification for this note is hash and stat only. Paths in this document are repository-relative.

---

## 2. Standalone AUTH-K7 decision scope

The standalone decision covers only the spin-degeneracy / `g_s` policy boundary versus the production path. Stage 1 `g_s` table remains the owner map.

| Layer | Path | Owner of `g_s` | Held rule |
|-------|------|----------------|-----------|
| Reduced bubble | `evaluate_lindhard`, `real_lindhard_kk`, `imaginary_lindhard` | None | No `g_s` / spin argument. Return is reduced \(\tilde{\chi}\) |
| Unpolarized DOS | `density_of_states_at_fermi` / `susceptibility_in_natural_units` and restore sites in `evaluate_rpa_response` | Lindhard assembly, once | \(D=3n/(2E_F)\) already carries the unpolarized degeneracy. Natural \(\chi=D\tilde{\chi}\). Do not multiply by another `2` |
| Per-spin longitudinal | `LongitudinalSpin.hpp` above the kernel. Kernel once per \(\sigma\) | Per-spin DOS \(D_\sigma\) | DOS is \(D_\sigma\). Do not also apply unpolarized \(D\) or `spin_degeneracy` |
| Stage 2 Path B | `g_s=1` chemical-potential adapter | Per-spin density prefactor | \(g_s=1\) on the spin adapter. Do not inherit charge `spin_degeneracy=2` |
| Keldysh `Π₄` | Charge / pair assembly only | Default `spin_degeneracy{2.0}` stays outside `lindhard_static_divided_difference`. Spin blocks do not inherit it | Checkpoint citation is read-only. It is not a Keldysh write |
| Phase 1 Fe channels | Majority / minority / transverse / charge map | Non-owning observer | Charge / `Π₄` assembly keeps `×2`. Spin blocks do not reapply `×2`. Transverse path stays on the Stage 3 bubble |

| Decision field | Held value | Fail if |
|----------------|------------|---------|
| Ticket scope | Spin-block `spin_degeneracy=2` reapplication policy | AUTH-K7 is treated as AUTH-K4 fill or AUTH-K5 enablement |
| Owner map | Stage 1 `g_s` table | A later packet rewrites ownership without a matching live AUTH-K7 |
| Production kernel | Four-argument `evaluate_lindhard(q, omega, tau, gamma)`. No `g_s`. No spin argument | `g_s` is added to `evaluate_lindhard` |
| `spin_block_reapply_x2` | `forbidden` | Spin blocks reapply `spin_degeneracy=2` (`×2`) |
| `evaluate_lindhard_gs` | `forbidden` | `g_s` is added to `evaluate_lindhard` |
| Unpolarized extra `×2` after \(D\) | Forbidden | Doubled-\(D\) reconstruction |
| Longitudinal extra `spin_degeneracy=2` | Forbidden | Extra factor on the per-spin path |
| Production path | `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF`. Public `CausalPrimitives.hpp` unchanged | AUTH-K7 decision is used to widen the production API |

A double `g_s` would move the `ζ=0` static charge sum off the Stage 1 / Stage 2 gates and would move \(\langle m^2\rangle\) with the extra factor. Ownership stays one line: kernel per spin, DOS per species, and `Π₄` `×2` only on charge assembly.

This standalone decision holds that policy. It does not close live AUTH-K7. Live [`open_questions.md`](open_questions.md) still lists AUTH-K7 as OPEN. A later matching user AUTH that names the ticket remains required before any live-ledger close.

---

## 3. Downstream T2 isolation

AUTH-K7 owns only the `g_s` / `spin_degeneracy=2` reapplication policy. Adjacent T2 tickets stay separate.

| ID | Status after this decision | Isolation |
|----|----------------------------|-----------|
| **AUTH-K7** | Live ledger OPEN. Unapproved | This note does not edit [`open_questions.md`](open_questions.md) |
| **AUTH-K4** | OPEN. Unapproved | `chi_spin_retarded` fill remains forbidden. A `g_s` once rule does not fill that slot |
| **AUTH-K5** | OPEN. Unapproved. Currently `0` | `spin_polarized=1` and KBE `n_spin=1` stay unopened. Phase 1 Fe majority / minority channels do not open those flags |
| T2 | OPEN. Unapproved. Not closed as a whole | Completing the AUTH-K7 standalone decision does not authorize AUTH-K4, AUTH-K5, or T2 |

Held downstream forbiddens:

| Field | Holding |
|-------|---------|
| `chi_spin_retarded_fill` | `forbidden`. No jellium SCR / Hedin fill. No Q-Fe1 smoke-seed reuse |
| `spin_polarized_promote` | `forbidden` |
| `kbe_n_spin_1_open` | `forbidden` |
| Q-Fe1 `ζ` / `Δ` / occupancy | Caller inputs. Not AUTH-K5 enablement flags |

Walking AUTH-K7 first does not open AUTH-K4 or AUTH-K5, and it does not close T2.

---

## 4. Residual and guard checks

| Check | Required holding | Fail if |
|-------|------------------|---------|
| `residuals_merged` | `false` | Hedin Mix and Parquet algebraic residuals are merged |
| `na_preserved_as_string` | `true`. `"n/a"` is not numeric `0` | `"n/a"` is rewritten as `0` |
| `allow_promote` | `0` | Auto-promote, or `allow_promote` change from this note |
| `physics_sc_claimed` | `false` | AUTH-K7 decision raises PHYSICS / SC |
| `dualres_reads` | `0` | Dual-Res bytes are read as a physics payload |
| `lindhard_jellium_dual_used` | `0` | Jellium is treated as Dual-Res |
| Keldysh | Read-only. Observed dirty porcelain **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` preserved | Keldysh is ingested, written, reverted, or cleaned |
| Dual-Res | Hash / stat only. sha256 `a72071c7…8f3b6`, `0o444`, `2026-11-18 23:03:58 KST` | Seal is opened or rewritten |
| Live ledger | [`open_questions.md`](open_questions.md) unedited | AUTH-K7 is marked closed in the live ledger from this note |

Recorded residual holdings that this decision must keep unmerged:

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"` |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |

---

## 5. Remaining holds

| ID / hold | Status |
|-----------|--------|
| AUTH-K7 standalone decision | Recorded. Live AUTH-K7 remains OPEN in [`open_questions.md`](open_questions.md) |
| AUTH-K4 / AUTH-K5 | OPEN. Unapproved. Not opened by this note |
| T2 | OPEN. Unapproved. Not closed as a whole |
| AUTH-K3 | `DEFERRED_OUT_OF_SCOPE` |
| T3 | `HELD` / `NON-APPROVED` |
| Q-μ full `80→0` K ladder | HOLD |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| Residuals | Unmerged. `"n/a"` preserved |
| `physics_sc_claimed` | `false` |
| `allow_promote` | `0` |
| `open_questions.md` / `governance_lock.md` | Unedited |
| `src/` / `tests/` / CMake | Not opened by this note |

---

## 6. Fact / Inference / Proposal

**Fact.** This file records an AUTH-K7 standalone decision note. Status is `AUTH_K7_STANDALONE_DECISION`. Claim is `plausibility_only`. `allow_promote=0`. `physics_sc_claimed=false`. The note is anchored to [`t2_standalone_review_criteria_note.md`](t2_standalone_review_criteria_note.md) and [`auth_k7_spin_degeneracy_review.md`](auth_k7_spin_degeneracy_review.md), after the `K_ep=0` regression verification note at `5882cb4af32dab66accbefef17b76552a79db912`. The decision holds the spin-degeneracy / `g_s` policy boundary versus the production path. Stage 1 `g_s` table remains the owner map. `spin_block_reapply_x2=forbidden`. `evaluate_lindhard_gs=forbidden`. AUTH-K4 and AUTH-K5 remain OPEN and unapproved. T2 is not closed as a whole. No `chi_spin_retarded` fill. No `spin_polarized=1` or KBE `n_spin=1` enablement. Residuals stay unmerged with `"n/a"` preserved. Keldysh dirty porcelain observed **46**, prior lock observation **49**. Dual-Res hash / stat only. `dualres_reads=0`. `lindhard_jellium_dual_used=0`. Live AUTH-K7 remains OPEN because [`open_questions.md`](open_questions.md) was not edited. AUTH-K3 remains deferred. T3 remains HELD. Q-μ remains HOLD. Q-WT1, Q-N1, and Q-EP1 remain OPEN. This note does not open `src/` / `tests/` / CMake. No push.

**Inference.** A standalone AUTH-K7 decision can hold the Stage 1 `g_s` once rule without converting that holding into a live-ledger close, a T2 close, or AUTH-K4 / AUTH-K5 enablement. Leaving [`open_questions.md`](open_questions.md) unedited keeps the live ticket OPEN until a later matching user AUTH names it.

**Proposal.** Keep live AUTH-K7 OPEN until a later matching user AUTH and an explicit ledger edit that names the ticket. Do not reapply `spin_degeneracy=2` onto spin blocks. Do not add `g_s` to `evaluate_lindhard`. Do not open AUTH-K4 or AUTH-K5. Do not fill `chi_spin_retarded`. Do not open `spin_polarized=1` or KBE `n_spin=1`. Do not close T2. Do not lift AUTH-K3, T3, or Q-μ HOLD. Do not close Q-WT1, Q-N1, or Q-EP1. Do not merge residuals or convert `"n/a"` to numeric `0`. Do not raise `physics_sc_claimed`. Do not ingest or write Keldysh. Do not read Dual-Res. Do not edit `open_questions.md` or `governance_lock.md` from this note. Do not push this branch from this note.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not close AUTH-K7 in the live ledger. [`open_questions.md`](open_questions.md) remains unedited. Live AUTH-K7 remains OPEN.
- Does not open AUTH-K4 or AUTH-K5.
- Does not close T2 as a whole.
- Does not lift AUTH-K3.
- Does not lift T3.
- Does not lift Q-μ HOLD.
- Does not close Q-WT1, Q-N1, or Q-EP1.
- Does not raise `physics_sc_claimed`.
- Does not push this branch.
- Spin blocks do not reapply `spin_degeneracy=2`.
- `g_s` is not added to `evaluate_lindhard`.
- No `chi_spin_retarded` fill.
- No `spin_polarized=1` or KBE `n_spin=1` enablement.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Output claim remains `plausibility_only`.
- `allow_promote=0`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, ingest, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
