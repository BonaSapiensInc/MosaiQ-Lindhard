# Legacy audit grid freeze

**Status:** `Q_MU_LEGACY_AUDIT_GRID_FREEZE_NOTE`. The Phase 1 audit grid no longer follows the production quadrature settings. Audit code only. No production edit, no new sweep, and no earlier result changed. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`production_quadrature_review_criteria_note.md`](production_quadrature_review_criteria_note.md) §10 step 3 · [`production_quadrature_review_scope_note.md`](production_quadrature_review_scope_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `70072516d7db18fbf60a0230a682ac9c29fe7fe0`

---

## 1. Summary

- **The four audit grid settings are now fixed in the audit code.** They have the same values as before.
- **The ladder's Fp64 rung no longer calls production.** It runs a frozen copy, which matches production bit for bit at all 336 points tested.
- **The ladder log is byte-identical,** both now and in a test copy where the production settings were changed.
- **If production changes later, a drift guard fails on purpose.** The recorded audit grid stays as it was.

---

## 2. Why constants alone were not enough

Before this change the rungs took their settings from different places:

| Setting | Fp64 rung | Fp128 / Fp256 rungs |
|---------|-----------|---------------------|
| Node range | Production constant | Production constant |
| Step | Production constants | Literals `7` and `128` |
| Cut | Production literal | Audit literal `40` |
| Path switch | Production constant | Audit constant `0.02` |

A production change would have moved the Fp64 rung and only part of the others. Fixing the constants would not have helped the Fp64 rung, because it called `evaluate_lindhard` directly.

---

## 3. What changed

**Frozen settings,** in `KkLadderAudit.hpp`:

| Name | Value |
|------|-------|
| `kk_legacy_half_nodes` | `128` |
| `kk_legacy_strip_factor` | `7.0`, giving step `sqrt(7π/128)` |
| `kk_legacy_cut_multiplier` | `40.0` |
| `kk_path_tau_threshold` | `0.02`. Already an audit constant, unchanged |

| File | Change |
|------|--------|
| `KkLadderAudit.cpp` | All rungs and the cut counter use the frozen settings. The Fp64 rung uses `legacy_fp64_chi`, a copy of the current production `Re χ` and `Im χ` with the same operation order |
| `KkQuadratureSensitivity.cpp` | `kk_production_grid()` returns the frozen grid. **The name is historical** and is kept so that callers do not change. `kk_refined_grid()` follows from it |
| `test_phase1_kk_shift_gamma_audit.cpp` | Pins the frozen values and adds the drift guard. No new CTest entry |

`KkFloorDiagnostic.*` was not edited. Its cut was already a separate literal `40.0`.

---

## 4. Verification

All builds were outside the repository.

| Check | Result |
|-------|--------|
| `ctest`, `BUILD_PHASE1=OFF` | exit `0`, 25/25 |
| `ctest`, `BUILD_PHASE1=ON` | exit `0`, 38/38 |
| `test_phase1_kk_precision_ladder` log | Byte-identical, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |
| Frozen Fp64 rung against production, Release and Debug | Same bits for `Re χ` and `Im χ` at 336 points |

The 336 points are four `(q̄, ω̄)` pairs, three `γ` values, and 28 `τ` values. The `τ` values include `0`, both sides of the switch, and the 1–80 K ladder for all three species.

**Mutation check.** In throwaway copies, production was changed to `N=256`, strip factor `9`, switch `0.03`, and cut `30`. The mutation was never in the repository.

| Copy | Ladder log | Failing tests |
|------|------------|---------------|
| Without the freeze | Changed. The ladder test itself fails | 10 of 38 |
| With the freeze | **Byte-identical** | 7 of 38 |

The seven failures with the freeze are expected:

- Five are production tests: `PlasmonPoleExtractorTest`, `ZetaRPADielectricTest`, `SumRulesTest`, `T0LimitTest`, and `Stage0CardTest`.
- Two are Phase 1 tests that compare the audit code with production: `Phase1KkQuadratureSensitivity` and `Phase1KkShiftGammaAudit`.

With only the cut changed, the ladder log is again byte-identical and the bitwise guard fails. The cut is a literal inside a production function, so the check on named constants cannot see it.

---

## 5. If the drift guard fails

- It means production has left the legacy settings. It does not mean the audit grid is wrong.
- **Do not edit the frozen values to make it pass.**
- A directive that approves a production change must also say what happens to the two Phase 1 comparison tests. Until then they should fail.
- A different compiler or CPU could round the two copies differently. Bit equality was tested only with Apple clang 21 on x86_64.

---

## 6. What is not frozen

| Item | Consequence |
|------|-------------|
| `cauchy_principal_value_kernel` and `analytic_stratonovich_re_contribution` in `SincQuadrature.hpp` | Still shared with production. Editing them would move the Fp64 rung and the binary64 audit sums, but not Fp128 or Fp256 |
| `π`, the unit constants, and the density and mass inputs | Still shared. They are not grid settings |
| Interaction and Parquet smoke helpers | Still call production, as intended |
| Stage 4 run and re-check drivers | Kept outside the repository. They call production directly, so a rerun after a production change would not reproduce their logs |

---

## 7. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 8. Fact / Inference / Proposal

**Fact.** The audit grid settings are fixed in audit code, and the Fp64 rung runs a frozen copy. Both suites pass and the ladder log is byte-identical. In the mutated copies the ladder log moved without the freeze and did not move with it. Production, the frozen notes, and all tolerances are unchanged.

**Inference.** A later change to production `N`, step, cut, or switch should not desynchronize the rungs or redefine the recorded grid. This does not cover edits to the shared helpers in §6.

**Proposal.** Step 3 of the criteria note is done. Step 4, a prototype outside production, still needs its own directive. If a later change edits the shared helpers, freeze copies of them first. The Stage 0 card §1 ruling is still `PENDING_USER_RULING` and is needed only before a production edit.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not say the legacy grid is accurate. Its known errors stand.
- Does not approve, select, or prototype a quadrature change, or settle Stage 0 card §1.
- No `T_min` is established, for any species. Does not lift Q-μ HOLD or the `τ=0.02` jump `HOLD`.
- Does not re-score or alter any earlier result, tolerance, or note. `mono_hold=0` and `mono_exception_open` are unchanged.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
