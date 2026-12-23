# Quadrature prototype comparison

**Status:** `Q_MU_QUADRATURE_PROTOTYPE_COMPARISON_NOTE`. Step 4 of the production quadrature review, run once outside production. **F-full `meets_full_criteria`. F-low `meets_low_tau_only`. C `fails_criteria`.** No option is selected or adopted, and no kernel edit is approved. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`production_quadrature_review_criteria_note.md`](production_quadrature_review_criteria_note.md) · [`legacy_audit_grid_freeze_note.md`](legacy_audit_grid_freeze_note.md) · [`tolerance_draft_v6.md`](tolerance_draft_v6.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `8d692a9ee2892ee3168effe4e390c613fed01fc1`

---

## 1. Result

| Option | Zone | Rows passed | Largest error | Largest relative thermal-shift error | Terms per call | Outcome |
|--------|------|-------------|---------------|--------------------------------------|----------------|---------|
| A, frozen legacy | Low / high | 0 of 84 / 49 of 116 | `1.1e-3` / `3.9e-2` | `1.4` / `124` | 514 | Baseline. Checked on Q1 and Q2 only |
| C | Low | 73 of 84 | `6.9e-7` | `0.019` | 948–4,424 | `fails_criteria` |
| F-low | Low | 84 of 84 | `5.3e-15` | `2.4e-4` | 576–698 | `meets_low_tau_only` |
| F-full | Low and high | 200 of 200 | `8.5e-14` | `2.4e-4` | 314–758 | `meets_full_criteria` |

- **C is accurate at its own step but not stable enough.** All 84 rows meet the accuracy limits. Eleven fail the stability check Q9 (§4).
- **Only F-full removes the jump at `τ=0.02`** (§5).
- **No row was `unresolved`.** Four rows were blocked by the input window and were not replaced.
- **This does not change production.** Adoption still needs the Stage 0 card §1 ruling, which is `PENDING_USER_RULING`, and its own directive.

---

## 2. How it was run

| Item | Value |
|------|-------|
| Samples, `τ` values, limits, cost | As fixed in the criteria note §4–§6. Nothing was changed |
| Rows | 6 samples × 2 `γ` rules × 17 `τ` values = 204. 84 low, 116 high, 4 blocked. `τ=0` was checked separately (Q11) |
| Rungs | Fp64, Fp128, Fp256. Q1, Q2, Q6, Q7, Q9, and Q10 had to hold on every rung |
| Driver / exit code | `./proto full` / `0`. Kept outside the repository |
| Source sha256, recorded before the first `Re χ` | `e466a5aa22190db767ea89066b3e46c4670b506b8d98b63bf91d0e699c3c50b1` |
| Log sha256 | `ab101a3866f5fc66000ca32d0e086a09641866f901c98354c9afbaba093517c5` |

**Order of work.** The plan listing came first and computed no `Re χ`. D1 and D2 were then run to check the code. The source was not changed after that, and H1–H4 were evaluated once, in the full run. That run repeated D1 and D2 with identical results.

**Code checks on D1 and D2.** C matches the existing audit sum exactly: at `h/512` and `h/4096` on Fp64, and at `h/16` on Fp128 and Fp256. Its term counts at `γ=1` match the table in the criteria note §6.

**F layout, fixed in the source before the run:**

| Part | Choice |
|------|--------|
| Step term | Closed form, as in production |
| Integration range | <code>&#124;γ−s²&#124; &lt;= 60τ</code> |
| Panel edges | `±√γ`, or `0` where `γ<=0`. Also where <code>&#124;γ−s²&#124;/τ</code> is 1.5, 4, 9, 18, or 36, at `s=ξ`, and at distances `d·3^j` from each Fermi edge, with `d` the distance from that edge to `ξ` |
| Rule | 12-point Gauss-Legendre |
| Principal value | The remainder at `ξ` is subtracted, and its logarithm is added in closed form |

**Choices the criteria note left open:**

- The thermal shift of a fixed-density row is taken from `τ=0`, `γ=1`, as in Stage 5.
- Truncation controls were 20, 80, and `160τ` for C, and 30, 120, and `240τ` for F. The widest one replaces "no cut", which is too large to run on Fp256. The tail beyond it is of order `e^-160` or smaller.
- Doubling or halving the C extent changes nothing, because every kept node lies well inside it. It was not run separately.
- `tol_rung` was applied to every stability and control setting, not only to the base row.
- The `gamma_unity_status` check used an electron label only to switch the rule on. Rows carry no species claim.

---

## 3. Accuracy by `τ`

Largest value over all unblocked rows. Error is `|Re χ − reference|`. "Shift" is the thermal-shift error relative to the reference shift.

| `τ` | Rows | A error | A shift | C error | C shift | F error | F shift |
|-----|------|---------|---------|---------|---------|---------|---------|
| `7.5e-6` | 12 | `1.4e-10` | 1.4 | `4.9e-13` | `4.9e-3` | `5.3e-15` | `2.4e-4` |
| `7.5e-5` | 12 | `1.4e-8` | 1.4 | `8.2e-11` | `8.1e-3` | `3.2e-15` | `1.8e-6` |
| `6e-4` | 12 | `8.7e-7` | 1.4 | `1.2e-8` | `1.9e-2` | `3.1e-15` | `1.8e-8` |
| `2e-3` | 12 | `9.7e-6` | 1.4 | `7.5e-8` | `1.0e-2` | `2.2e-15` | `7.4e-10` |
| `5e-3` | 12 | `6.1e-5` | 1.4 | `5.7e-7` | `1.3e-2` | `3.6e-15` | `3.5e-10` |
| `1e-2` | 12 | `2.5e-4` | 1.3 | `6.0e-7` | `3.3e-3` | `3.3e-15` | `8.9e-11` |
| just below `0.02` | 12 | `1.1e-3` | 1.3 | `6.9e-7` | `8.3e-4` | `1.4e-15` | `5.4e-12` |
| `0.02` | 12 | `3.9e-2` | 124 | | | `1.2e-15` | `6.0e-12` |
| `0.05` | 12 | `3.7e-2` | 19 | | | `3.0e-15` | `1.6e-12` |
| `0.1` | 12 | `2.7e-2` | 3.8 | | | `3.4e-15` | `8.0e-13` |
| `0.25` | 12 | `6.4e-3` | 0.16 | | | `2.8e-15` | `1.1e-13` |
| `0.5` | 11 | `6.0e-4` | `5.2e-3` | | | `1.6e-15` | `3.7e-14` |
| `1` | 9 | `6.0e-5` | `3.2e-3` | | | `5.6e-15` | `4.4e-14` |
| `2` | 12 | `8.1e-7` | `6.4e-5` | | | `4.6e-15` | `1.9e-13` |
| `5` | 12 | `1.4e-11` | `3.4e-11` | | | `2.1e-15` | `4.2e-15` |
| `10` | 12 | `7.7e-14` | `9.3e-14` | | | `3.1e-14` | `3.7e-14` |
| `40` | 12 | `3.8e-14` | `1.5e-14` | | | `8.5e-14` | `3.4e-14` |

- **A meets both limits at every row only from `τ=2` upward.** It fails every row up to and including `τ=0.5`, and all but one at `τ=1`.
- F errors are at binary64 rounding level, so they show that F and the reference agree, not that either is exact to that level.

**Blocked rows,** all fixed-density: D1, H1, and H4 at `τ=1`, and H2 at `τ=0.5`. At least two new samples ran at every `τ`.

---

## 4. Stability, independent check, and precision

### 4.1 C fails Q9 on eleven rows

| Reason | Rows |
|--------|------|
| Successive changes from `f` to `2f` to `4f` do not decrease | D1 at `2e-3`, and D2 at `7.5e-6` and `7.5e-5`, each under both `γ` rules. 6 rows |
| A shifted row exceeds a limit | H4 at `7.5e-5`, `5e-3`, `1e-2`, and just below `0.02` with `γ=1`, and at `5e-3` at fixed density. 5 rows |

- The shifted H4 errors reach `1.08e-6` against a limit of `1e-6`, and `0.138` relative against a limit of `0.1`. **These misses are small, but the limits were fixed beforehand and are not changed.**
- The non-decreasing changes range from about `2e-14` to `5e-9`. All those rows meet the accuracy limits at every shift.
- The same rows fail on Fp64, Fp128, and Fp256, so rounding does not cause them.
- C passes 51 of 56 rows on the new samples and 22 of 28 on the seen ones.

### 4.2 F

| Check | Largest value | Limit |
|-------|---------------|-------|
| Panels halved, or order raised to 20 | `1.1e-13`, and `8.8e-12` of the thermal shift | `1e-6`, and `0.1` |
| Low zone against C at `h/(4f)` | `7.4e-8`, and `1.4e-3` of the thermal shift | `1e-6` |
| High zone against the `fd_only` sum at `h/128` | `6.3e-13` | `1e-6` |

**The low-zone check is limited by C.** F agrees with the reference far more closely than C does, so the `7.4e-8` mostly measures C. The reference and F both place panels near the Fermi edge. The only fully different method there is C, and it confirms F to about `1e-7`, not to `1e-15`.

### 4.3 Reference, rungs, and other checks

| Check | Largest value | Limit | Result |
|-------|---------------|-------|--------|
| Q3, reference self-convergence | `5.6e-14` | `1e-6` | Holds |
| Q8, reference error relative to the shift | `6.1e-4` | `0.01` | Holds |
| Q4, Fp128 − Fp64 | C `8.5e-16`, F `1.4e-13` | `1e-12` | Holds |
| Q4, Fp256 − Fp128 | C `2.0e-37`, F `1.4e-35` | `1e-30` | Holds |
| Q5, density residual and `γ=1` comparison | | `1e-6` | Holds |
| Q6, truncation | C `1.2e-12`, F `1.6e-13` | `1e-8` at the strictest | Holds |
| Q7, fallback or hold | None | None | Holds |
| Q11, `τ=0` and `Im χ` | Same bits as production | Bitwise | Holds |

- F uses the same binary64 panel edges and Gauss points on every rung. Rung agreement is therefore about rounding, not about quadrature accuracy.
- Neither prototype computes `Im χ`. The check confirms only that the frozen legacy `Im χ` they would keep equals production.

---

## 5. Jump at the switch

Difference between `τ=0.02` and the largest binary64 value below it. C and F-low use A at `0.02`.

| Sample, `γ=1` | A | C | F-low | F-full | Reference |
|---------------|---|---|-------|--------|-----------|
| D1 | `8.5e-3` | `8.8e-3` | `8.8e-3` | `0` | `3.3e-16` |
| D2 | `1.0e-2` | `1.0e-2` | `1.0e-2` | `0` | `0` |
| H1 | `9.4e-3` | `9.5e-3` | `9.5e-3` | `0` | `0` |
| H2 | `4.0e-2` | `3.9e-2` | `3.9e-2` | `0` | `2.2e-16` |
| H3 | `2.3e-2` | `2.2e-2` | `2.2e-2` | `0` | `1.1e-16` |
| H4 | `2.1e-2` | `2.0e-2` | `2.0e-2` | `0` | `1.1e-16` |

- The fixed-density rows give the same picture. F-full stays at or below `3.3e-16`, against a limit of `1e-6`.
- **Correcting only the low side barely changes the jump.** It grows slightly at D1, D2, and H1, and shrinks slightly at H2, H3, and H4. Most of the error is in the `fd_only` sum at and above the switch.
- This is a prototype result. The production jump is unchanged and stays on `HOLD`.

---

## 6. Cost

| Option | Terms per call | Share of the 5,140 limit | Time per call at D1 |
|--------|----------------|--------------------------|---------------------|
| A | 514 | 10% | 14–35 µs |
| C | 948–4,424 | 18–86% | 84–230 µs |
| F | 314–758 | 6–15% | 44–58 µs |

Time was measured afterward on D1 only, at `γ=1` in binary64, on one machine. It does not decide anything. The prototypes were not optimized.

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

| Regression, outside the repository | Result |
|------------------------------------|--------|
| `ctest`, `BUILD_PHASE1=OFF` / `ON` | exit `0`, 25/25 / exit `0`, 38/38 |
| `test_phase1_kk_precision_ladder` log | Byte-identical, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

No source or test file in the repository was changed.

---

## 8. Fact / Inference / Proposal

**Fact.** Under criteria fixed beforehand, F-full passed all 200 unblocked rows and continuity at the switch. F used only below the switch passed its 84 rows but leaves the jump. C met the accuracy limits on all 84 rows and failed the stability check on 11. All three stayed within the cost limit.

**Inference.** C's failures probably come from where its uniform nodes fall relative to the kink at the Fermi edge, since the error changes with the node shift and not with the rung. A finer C might pass, but it would be a new rule chosen after seeing this output, and near `τ=0.02` it would exceed the cost limit: C already uses 4,424 of 5,140 terms there. F avoids the problem by placing a panel edge at the kink.

**Proposal.** Treat F-full as the only candidate to carry forward, if the review continues. Three things come first, each by its own decision:

1. The user rules on Stage 0 card §1. Under the broad reading, F-full cannot be adopted.
2. If the reading is narrow, a separate directive covers a kernel edit, the `τ=0.05` assertion in `Stage0CardTest`, and new baselines.
3. That directive also says what happens to the drift guard, which would fail by design.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- `meets_full_criteria` is not a selection, an adoption, or approval of a kernel edit.
- Holds only for `7.5e-6 <= τ <= 40` at the six samples. Does not cover the blocked rows, other `(q̄, ω̄)`, or samples closer to the `0.05` input window.
- Does not reopen, edit, or settle the meaning of Stage 0 card §1.
- No `T_min` is established, for any species. Does not lift Q-μ HOLD or the `τ=0.02` jump `HOLD`.
- Does not add an ion `fd_only` rule, change a v6 limit, or re-score any earlier result. `mono_hold=0` and `mono_exception_open` are unchanged.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
