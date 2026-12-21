# Phase 1 port — AUTH-K7 spin-degeneracy / `g_s` policy review

**Status:** `AUTH_K7_REVIEW_OPEN`. First of the T2 sequential gates. `claim: plausibility_only`. AUTH-K7 remains OPEN and unapproved. Not AUTH close. Not a `g_s` ownership rewrite. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md) · [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) · [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md) · [`../00_design_plan.md`](../00_design_plan.md) · [`q_mu_full_low_t_ladder_audit_design_review.md`](q_mu_full_low_t_ladder_audit_design_review.md)  
**Track:** `T2`  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `AUTH-K7-SPIN-DEGENERACY-REVIEW-001` |
| Live ticket | AUTH-K7. Spin-block `spin_degeneracy=2` reapplication policy changes |
| Live owner | [`open_questions.md`](open_questions.md) §1. Left unedited by this review |
| Stage owner | Stage 1 `g_s` table in [`../00_design_plan.md`](../00_design_plan.md) |
| T2 sequence | First of the T2 sequential gates. AUTH-K4 and AUTH-K5 stay later and still OPEN |
| `status` | `AUTH_K7_REVIEW_OPEN` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| AUTH-K7 | OPEN. Unapproved |
| Ticket rewrite | None. This review does not change the `spin_degeneracy=2` reapplication policy |

This packet records why AUTH-K7 remains OPEN and unapproved, and it restates the existing Stage 1 `g_s` / `spin_degeneracy=2` ownership rule, including the prohibition on double-applying `×2` across spin blocks. Live AUTH-K7 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `f0bff2998978a64faea676eaee12830854cc2923` |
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
| T2 AUTH-K4 / AUTH-K5 | OPEN. Decoupled from this AUTH-K7 review |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Why AUTH-K7 remains OPEN and unapproved

| Holding | Current record | Why this is not AUTH-K7 approval or close |
|---------|----------------|-------------------------------------------|
| Live AUTH-K7 text | Ticket remains “Spin-block `spin_degeneracy=2` reapplication policy changes”. Reason: Stage 1 `g_s` ownership | No later matching user AUTH rewrites that ticket. This review does not rewrite it |
| Close condition | [`open_questions.md`](open_questions.md) §1: the corresponding AUTH is stated explicitly by the user, and the scope matches the ticket ID | A memo, report, smoke pass, T1 close, or T2 draft does not close a ticket |
| T1 close | AUTH-K1 and AUTH-K11 CLOSED at `38101b7dea95bafeace9f45f2ab838b4ad80de2b` | Closed scope is boundary naming and `jsonl_manifest_v1` verification only. T2 tickets stay unclosed |
| T2 ownership audit | [`t2_spin_channel_ownership_note.md`](t2_spin_channel_ownership_note.md) | Read-only audit. AUTH-K4 / AUTH-K5 / AUTH-K7 remain OPEN |
| T2 contract draft | [`t2_spin_channel_contract_draft.md`](t2_spin_channel_contract_draft.md). `DRAFT_AWAITING_AUTH` | Dry handoff fields. Sample JSONL is not Keldysh ingest and is not AUTH |
| Stage 1 owner map | [`../00_design_plan.md`](../00_design_plan.md) Stage 1 `g_s` table. Gate `Stage1GsTest` | Recorded ownership. A passing `g_s`-once gate is not AUTH-K7 |
| Checkpoint object | Keldysh `BlochAeDualResAePi4Options::spin_degeneracy{2.0}` in `src/physics/BlochAePi.hpp`. Applied outside `lindhard_static_divided_difference`. Header forbids a second Baym `×2` | Checkpoint citation is read-only. It is not an AUTH close and not a Keldysh write |
| Public bridge | `CausalPrimitives.hpp` has no `spin_degeneracy` or `g_s` symbol | Absence of a symbol is the locked public surface. It is not a ticket rewrite |
| Phase 1 headers | Phase 1 headers carry no `spin_degeneracy` | Lindhard-local Fe channels remain non-owning observers of the Keldysh `Π₄` factor |
| This review | `AUTH_K7_REVIEW_OPEN` | Restates the holding. Does not issue AUTH-K7 |

AUTH-K7 therefore stays OPEN and unapproved. The Stage 1 `g_s` ownership rule remains the current policy until a matching user AUTH changes it.

This review is the first T2 sequential gate. Walking AUTH-K7 first does not open AUTH-K4 or AUTH-K5.

---

## 3. Explicit `g_s` / `spin_degeneracy=2` ownership rule

The Stage 1 table remains the single owner map. Kernel-per-spin versus spin-summed is decided by the row. `evaluate_lindhard` stays four arguments: `(q, omega, tau, gamma)`.

| Layer | Path | Owner of `g_s` | Rule |
|-------|------|----------------|------|
| Reduced bubble | `evaluate_lindhard`, `real_lindhard_kk`, `imaginary_lindhard` | None | No `g_s` / spin argument. Return is reduced \(\tilde{\chi}\) |
| Unpolarized DOS | `density_of_states_at_fermi` / `susceptibility_in_natural_units` and restore sites in `evaluate_rpa_response` | Lindhard assembly, once | \(D=3n/(2E_F)\) already carries the unpolarized degeneracy. Natural \(\chi=D\tilde{\chi}\). Do not multiply by another `2` |
| Per-spin longitudinal | `LongitudinalSpin.hpp` above the kernel. Kernel once per \(\sigma\) | Per-spin DOS \(D_\sigma\) | DOS is \(D_\sigma\). Do not also apply unpolarized \(D\) or `spin_degeneracy` |
| Stage 2 Path B | `g_s=1` chemical-potential adapter | Per-spin density prefactor | \(g_s=1\) on the spin adapter. Do not inherit charge `spin_degeneracy=2` |
| Keldysh `Π₄` | `BlochAeDualResAePi4Options::spin_degeneracy` (not a symbol in this repository) | Charge / pair assembly only | Default `2` is applied outside `lindhard_static_divided_difference`. `spin_degeneracy_included=true`. Spin blocks do not inherit it |
| Phase 1 Fe channels | Majority / minority / transverse / charge map | Non-owning observer | Charge / `Π₄` assembly keeps `×2`. Spin blocks do not reapply `×2`. Transverse path stays on the Stage 3 bubble |

**Prohibition.** Do not double-apply `×2` across spin blocks.

Held forbiddens:

| Field | Holding |
|-------|---------|
| `spin_block_reapply_x2` | `forbidden` |
| `evaluate_lindhard_gs` | `forbidden` |
| Unpolarized path extra `×2` after \(D\) | Forbidden. `Stage1GsTest` fails a doubled-\(D\) reconstruction |
| Longitudinal path extra `spin_degeneracy=2` | Forbidden. `Stage2LongitudinalTest` rejects that extra factor |
| Charge constants on spin | Forbidden. Softening, `W_ζ`, and static `S` stay on the charge path |
| Adding `g_s` to `evaluate_lindhard` | Forbidden |

A double `g_s` would move the `ζ=0` static charge sum off the Stage 1 / Stage 2 gates and would move \(\langle m^2\rangle\) with the extra factor. Ownership stays one line: kernel per spin, DOS per species, and `Π₄` `×2` only on charge assembly.

---

## 4. Strict decoupling from AUTH-K4, AUTH-K5, and remaining tickets

AUTH-K7 owns only the `g_s` / `spin_degeneracy=2` reapplication policy. Adjacent spin tickets stay separate.

| ID | Status | Decoupling from this AUTH-K7 review |
|----|--------|-------------------------------------|
| **AUTH-K7** | OPEN. Unapproved | This review leaves that holding unchanged |
| **AUTH-K4** | OPEN | `chi_spin_retarded` ownership. Jellium fill remains forbidden. A `g_s` once rule does not fill that slot |
| **AUTH-K5** | OPEN | `spin_polarized=1` and KBE `n_spin=1`. Currently 0. Phase 1 Fe majority / minority channels do not open those flags |
| **AUTH-K1** | CLOSED within approved T1 boundary scope | Boundary naming is not `g_s` AUTH |
| **AUTH-K11** | CLOSED within approved T1 manifest / schema scope | Manifest / schema verification is not `g_s` AUTH |
| **AUTH-K3** | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` | Ingest stays deferred. This review does not ingest |
| T3 **AUTH-K2** | `HELD` / `NON-APPROVED` / OPEN | Dual-Res lifecycle beyond read-only inspection |
| T3 **AUTH-K6** | `HELD` / `NON-APPROVED` / OPEN | `Π₄` / 676 comparison contracts |
| T3 **AUTH-K8** | `HELD` / `NON-APPROVED` / OPEN | PHYSICS PASS / SC promotion |
| T3 **AUTH-K9** | `HELD` / `NON-APPROVED` / OPEN | `src/quarkyon/` / Doc 30 |
| T3 **AUTH-K10** | `HELD` / `NON-APPROVED` / OPEN | Doc 31 transfer / Hodge embed |
| T3 **AUTH-K12** | `HELD` / `NON-APPROVED` / OPEN | New live runs past sealed `0o444` |
| **Q-Fe1** | Document-only record in [`q_fe1_polarization_input_convention.md`](q_fe1_polarization_input_convention.md). Live ledger unedited | `ζ` / `Δ` / occupancy remain caller inputs |
| **Q-Fe2** | Document-only record in [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md). Live ledger unedited | Mass-source ticket. Production mass stays `1836.15267343` |
| **Q-Fe3** | Document-only record in [`q_fe2_fe3_seed_confirmation.md`](q_fe2_fe3_seed_confirmation.md). Live ledger unedited | Hodge `r_s` is density only |
| **Q-N1** | OPEN | Continuum Parquet definition |
| **Q-WT1** | OPEN | WT diagnostic. Flooring is not Goldstone closure |
| **Q-EP1** | OPEN | Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. Full low-T ladder HOLD | Pre-block, `T=0` numeric run, and S6 CTest are not a full ladder pass |

AUTH-K7 stays independent of those tickets. Reviewing `g_s` ownership does not close AUTH-K4, AUTH-K5, T3, or physics Q-items, and it does not promote Q-μ.

---

## 5. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| AUTH-K7 | OPEN. Unapproved |
| AUTH-K4 / AUTH-K5 | OPEN |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN. This review is gate 1 only |
| T3 | HELD / NON-APPROVED |
| Q-Fe1–Q-Fe3 | Document-only records. Live ledger unedited |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| Q-μ full ladder | HOLD |
| `open_questions.md` | Unedited by this review. Live AUTH-K7 text remains there |
| `governance_lock.md` | Unedited by this review |
| `physics_sc_claimed` | `false` |

This review does not open `src/` / `tests/` / CMake.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records an AUTH-K7 spin-degeneracy / `g_s` policy review. Status is `AUTH_K7_REVIEW_OPEN`. Claim is `plausibility_only`. This is the first of the T2 sequential gates. AUTH-K7 remains OPEN and unapproved. Live ticket text stays owned by [`open_questions.md`](open_questions.md) and was not edited. Stage 1 remains the owner map: reduced bubble has no `g_s`, unpolarized \(D\) is applied once, per-spin DOS is \(D_\sigma\), and Keldysh `Π₄` `spin_degeneracy=2` stays on charge / pair assembly. Spin blocks must not reapply `×2`. `g_s` must not be added to `evaluate_lindhard`. AUTH-K4 and AUTH-K5 remain OPEN and decoupled. AUTH-K3 remains deferred. T3 remains HELD. Q-Fe1–Q-Fe3 remain document-only records with ledgers unedited. Q-WT1, Q-N1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full ladder. Residuals stay unmerged. `"n/a"` strings stay strings. [`governance_lock.md`](governance_lock.md) was not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** Restating Stage 1 `g_s` ownership keeps charge `×2` off the spin blocks without converting that recorded rule into AUTH-K7. Walking AUTH-K7 first in the T2 sequence leaves `chi_spin_retarded` and `spin_polarized` / `n_spin` on their own later tickets.

**Proposal.** Keep AUTH-K7 OPEN and unapproved. Do not close AUTH-K7 from this review. Do not reapply `spin_degeneracy=2` onto spin blocks. Do not add `g_s` to `evaluate_lindhard`. Keep AUTH-K4 and AUTH-K5 OPEN. Keep AUTH-K3 deferred. Keep T3 held. Keep Q-Fe1–Q-Fe3 as document-only records. Keep Q-WT1, Q-N1, and Q-EP1 OPEN. Keep Q-μ HOLD as a full ladder. Do not merge residuals. Do not fill `chi_spin_retarded`. Do not open `spin_polarized=1` or KBE `n_spin=1`. Do not read Dual-Res. Do not repair Keldysh. Do not edit `open_questions.md` or `governance_lock.md` from this review. Do not push this branch from this review.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not AUTH-K7 approval. Not AUTH-K7 close.
- AUTH-K7 remains OPEN and unapproved.
- Stage 1 `g_s` once is the held ownership rule. It is not AUTH-K7.
- Spin blocks do not reapply `×2`. `evaluate_lindhard` stays four arguments with no `g_s`.
- AUTH-K4 and AUTH-K5 remain OPEN. This AUTH-K7 review does not open or close them.
- No `chi_spin_retarded` fill.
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
