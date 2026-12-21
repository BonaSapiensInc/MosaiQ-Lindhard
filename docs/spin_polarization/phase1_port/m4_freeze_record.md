# Phase 1 port — M4 freeze record

**Status:** `M4_FREEZE_RECORDED`. M4 freeze confirmation after the public-branch hygiene audit. `claim: plausibility_only`. Not a physics promotion. Not AUTH close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`roadmap.md`](roadmap.md) · [`governance_lock.md`](governance_lock.md) · [`s5_s8_regression_smoke_note.md`](s5_s8_regression_smoke_note.md) · [`m1_ctest_gates_record.md`](m1_ctest_gates_record.md) · [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md) · [`auth_k3_recheck_review.md`](auth_k3_recheck_review.md) · [`t3_hold_freeze_confirmation.md`](t3_hold_freeze_confirmation.md)  
**Track:** `M4`  
**Authored:** 2026-12-21

---

## 0. Freeze header

| Field | Value |
|-------|-------|
| `record_id` | `M4-FREEZE-RECORD-001` |
| Live milestone | [`roadmap.md`](roadmap.md) §5. M4 regression and non-promotion freeze |
| Prior AUTH-K3 re-check | [`auth_k3_recheck_review.md`](auth_k3_recheck_review.md) at `d4852726d97f60a315e6d6f552f6abe9e60208f2`. `AUTH_K3_RECHECK_DEFERRED` |
| Hygiene audit baseline | `d4852726d97f60a315e6d6f552f6abe9e60208f2` |
| `status` | `M4_FREEZE_RECORDED` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Physics promotion | None. This record is not a PHYSICS / SC claim |
| Branch push | None from this record |

This packet records the M4 freeze confirmation that [`roadmap.md`](roadmap.md) asked for, after the public-branch hygiene audit of baseline `d4852726d97f60a315e6d6f552f6abe9e60208f2`. S5–S8 regression smoke records remain engineering holdings. They are not M4 closure by themselves. Live AUTH and Q-item text stays owned by [`open_questions.md`](open_questions.md). This record does not edit that ledger or [`governance_lock.md`](governance_lock.md).

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this freeze | `d4852726d97f60a315e6d6f552f6abe9e60208f2` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Hygiene audit range | 59 commits scanned. Overall severity MEDIUM. No secrets. No history rewrite warranted |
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
| `src/quarkyon/` | Absent |
| Push | None from this record |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

Checkpoint `b6a6be91`: `authorized=0`, AUTH=NONE.

---

## 2. Public-branch hygiene audit holding

The freeze boundary sits after a read-only public-branch hygiene audit of `feat/lindhard-phase1-port` at baseline `d4852726d97f60a315e6d6f552f6abe9e60208f2`, against `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd`.

| Audit item | Holding |
|------------|---------|
| Commits scanned | **59** |
| Tokens / keys / credentials | None found |
| Overall severity | **MEDIUM** |
| History rewrite | Not warranted. No secret entered the public range |
| MEDIUM findings | Local absolute paths already public in four existing files. This record does not repeat those path strings |
| Files already holding those strings | [`governance_lock.md`](governance_lock.md), [`t1_manifest_verification_log.md`](t1_manifest_verification_log.md), [`kim_moriya_comparison_run_report.md`](kim_moriya_comparison_run_report.md), [`kim_moriya_in_grid_numeric_run_report.md`](kim_moriya_in_grid_numeric_run_report.md) |
| This new document | Repository-relative paths only |

The MEDIUM findings are local filesystem identifiers that are already public. They are not credentials. Freeze at `d4852726d97f60a315e6d6f552f6abe9e60208f2` remains the audited baseline. A later path-redaction follow-up, if authorized, would be a normal commit. It is not required by this M4 record, and it would not rewrite history.

This record does not edit the four files named above.

---

## 3. Relationship to S5–S8 regression smoke records

[`roadmap.md`](roadmap.md) §5 names M4 as a regression and non-promotion freeze: Phase 1 OFF 25/25, Phase 1 ON 25 + Phase 1 tests, Dual-Res reconfirm, Keldysh working tree not dirtied by this port, and logs `physics_sc_claimed=0` / `lindhard_jellium_dual_used=0`. M4 completion is an engineering record that the port smokes reproduce. It is independent of a Stage 0–5 completion declaration, GitHub Release, Zenodo, and Keldysh AUTH.

| Record | Role at this freeze |
|--------|---------------------|
| [`s5_s8_regression_smoke_note.md`](s5_s8_regression_smoke_note.md) | Engineering re-run. OFF 25/25, ON 31/31. Not M4 closure by itself. Not PHYSICS / SC |
| [`m1_ctest_gates_record.md`](m1_ctest_gates_record.md) | M1 CTest / `λ=0` engineering record. Not M4 closure |
| [`q_mu_preblock_record.md`](q_mu_preblock_record.md) | Q-μ1–Q-μ7 pre-block. Not a full ladder pass. Not M4 closure |
| [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md) | M3 Hedin / Parquet smokes. Labels separated. Not PHYSICS / SC. Not M4 closure by itself |
| This file | M4 freeze confirmation the roadmap asked for. `plausibility_only`. Not a physics promotion |

S5–S8 smoke seeds remain `outside SCR control`. Hedin Mix `r_mix_G` / `r_mix_D` and Parquet algebraic `r_schur` / `r_parquet_axb` stay unmerged. `"n/a"` stays a string.

---

## 4. Held gates

| Track / ticket | Holding |
|----------------|---------|
| T1 AUTH-K1 / AUTH-K11 | CLOSED within approved T1 boundary / manifest scope |
| T1 AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K7 / AUTH-K4 / AUTH-K5 | Reviewed. Still OPEN. T2 remains OPEN |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / `OPEN` |
| Q-Fe1–Q-Fe3 | Document-only records. Live ledger unedited |
| Q-WT1 / Q-N1 / Q-EP1 | OPEN |
| Q-μ full ladder | HOLD |
| Residuals | Unmerged. `"n/a"` preserved |
| `open_questions.md` | Unedited by this record |
| `governance_lock.md` | Unedited by this record |
| `physics_sc_claimed` | `false` |
| Push | None from this record |

Close condition in [`open_questions.md`](open_questions.md): the corresponding AUTH is stated explicitly by the user, and the scope matches the ticket ID. A memo, report, smoke pass, hygiene audit, or this M4 freeze confirmation does not close a ticket.

---

## 5. Residual and ledger holds

| Field | Holding |
|-------|---------|
| Hedin Mix | Unmerged. `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"` |
| Parquet algebraic | Unmerged. `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"` |
| This-run in-grid residuals | `"n/a"` |
| `"n/a"` | String preserved. Not numeric `0` |
| `chi_spin_retarded` fill | Forbidden |
| Dual-Res reads | `dualres_reads=0`. Sealed artifact untouched |
| Keldysh edits | Forbidden. Dirty porcelain **49** left unrepaired. Untracked `artifacts/22_38_d5_live_work/` left in place |
| `src/` / `tests/` / CMake | Unopened by this record |

This record does not open `src/` / `tests/` / CMake.

---

## 6. Fact / Inference / Proposal

**Fact.** This file records an M4 freeze confirmation. Status is `M4_FREEZE_RECORDED`. Claim is `plausibility_only`. The freeze boundary follows the public-branch hygiene audit of baseline `d4852726d97f60a315e6d6f552f6abe9e60208f2`. That audit scanned 59 commits, found no tokens, keys, or credentials, rated overall severity MEDIUM, and found that no history rewrite is warranted. The MEDIUM findings were local absolute paths already public in [`governance_lock.md`](governance_lock.md), [`t1_manifest_verification_log.md`](t1_manifest_verification_log.md), [`kim_moriya_comparison_run_report.md`](kim_moriya_comparison_run_report.md), and [`kim_moriya_in_grid_numeric_run_report.md`](kim_moriya_in_grid_numeric_run_report.md). This record does not repeat those path strings. S5–S8 regression smoke records remain engineering holdings. They are not M4 closure by themselves and not PHYSICS / SC. This record is the M4 freeze confirmation the roadmap asked for, still `plausibility_only`, not a physics promotion. T1 AUTH-K1 / AUTH-K11 remain closed within T1 scope. AUTH-K3 remains `DEFERRED_OUT_OF_SCOPE`. T2 AUTH-K7 / AUTH-K4 / AUTH-K5 remain OPEN. T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 remain `HELD` / `NON-APPROVED`. Q-Fe1–Q-Fe3 remain document-only. Q-WT1, Q-N1, and Q-EP1 remain OPEN. Q-μ full ladder remains HOLD. Residuals stay unmerged. `"n/a"` is preserved. [`open_questions.md`](open_questions.md) and [`governance_lock.md`](governance_lock.md) were not edited. `physics_sc_claimed=false`. This record does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `src/quarkyon/` remains absent. No push from this record.

**Inference.** S5–S8 smoke reproduction and later governance reviews left M4 without a named freeze record. A hygiene audit of MEDIUM local-path findings does not require a history rewrite and does not promote the port. Recording M4 as `plausibility_only` keeps the roadmap freeze distinct from AUTH close and from PHYSICS / SC.

**Proposal.** Keep this file as the M4 freeze confirmation. Keep claim `plausibility_only`. Do not promote M4 to PHYSICS / SC. Keep T1 AUTH-K1 / AUTH-K11 closed within T1 scope only. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Keep Q-Fe1–Q-Fe3 as document-only records. Keep Q-WT1, Q-N1, and Q-EP1 OPEN. Keep Q-μ HOLD as a full ladder. Do not merge residuals. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair or edit Keldysh. Do not edit `open_questions.md` or `governance_lock.md` from this record. Do not repeat the already-public local path strings. Do not push this branch from this record.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a physics promotion. Output claim remains `plausibility_only`.
- S5–S8 regression smoke records are engineering holdings. They are not M4 closure by themselves.
- AUTH-K1 / AUTH-K11 close does not open remaining tickets.
- AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`.
- T2 AUTH-K7 / AUTH-K4 / AUTH-K5 remain OPEN after review.
- AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, and AUTH-K12 remain `HELD` / `NON-APPROVED` / `OPEN`.
- Q-Fe1–Q-Fe3 remain document-only records. Live ledgers stay unedited.
- Q-WT1, Q-N1, and Q-EP1 remain OPEN.
- Q-μ remains HOLD as a full ladder.
- Residuals stay unmerged. `"n/a"` is not numeric `0`.
- Hygiene MEDIUM findings are already-public local path strings. This record does not repeat those strings and does not warrant a history rewrite.
- No `chi_spin_retarded` fill.
- No Dual-Res reads. `dualres_reads=0`. `lindhard_jellium_dual_used=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- No push from this record.
- This document set alone does not open `src/` / `tests/` / CMake.
