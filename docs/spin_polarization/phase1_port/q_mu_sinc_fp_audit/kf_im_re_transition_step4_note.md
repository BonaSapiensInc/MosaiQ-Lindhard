# `k_F`, `Im χ`, and `v`: production transition, Step 4

**Status:** `Q_MU_KF_IM_RE_TRANSITION_STEP_4`. **Production code change** to `PlasmonPoleExtractor`, applied by user directive. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`kf_im_re_transition_step3_note.md`](kf_im_re_transition_step3_note.md) · [`kf_im_re_transition_step2_note.md`](kf_im_re_transition_step2_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `79940864c860eac6eff5cb48b37c8e98cdad5016`

---

## 1. Result

- **`extract()` now returns the plasmon.** At `q̄=0.1` it matches the Step 2 plasma frequency within `1.3e-4` at `r_s` = 1, 2, and 5. Before, it returned the damped zero, 5.7 to 12 times too low.
- Both suites pass: `OFF` 25 of 25 and `ON` 38 of 38, both exit `0`.
- **Two problems remain open:** ZetaRPA breaks charge neutrality at small `q̄` (§5), and the PolyLog roots are not plasmons (§6).
- **Every plasmon dispersion made before this step is superseded.** Tracked data and figures were not regenerated.

---

## 2. Selection rule

`Re ε` has up to four zeros in the two-component plasma. In order of rising `ω`:

| Zero | Direction of `Re ε` | Damping |
|------|---------------------|---------|
| Ion continuum | Downward | Strong |
| Ion mode | Upward | Weak |
| Electron continuum | Downward | Strong. **Returned before** |
| Plasmon | Upward | Weak or none. **Returned now** |

The extractor brackets every upward zero in the electron range, solves each with Brent's method, and returns the one with the smallest `|Im ε|`. If there is none, it returns nothing.

- **Smallest damping alone would be wrong.** At `r_s=1` and `q̄=0.6`, the ion mode has `|Im ε|` = 0.034 and the plasmon 0.23. After the plasmon ends, the ion mode is the only upward zero left.
- The scan therefore starts at 0.1 of the Bohm–Gross frequency. The highest ion mode found was at 0.028, over eight states with `r_s` from 0.3 to 20 and `q̄` below 8.
- The scan passes its ceiling only while `Re ε` is still negative there. A strongly coupled Zeta plasmon can lie above the old ceiling.
- `BrentRootFinder.hpp` is unchanged. Every root still needs a sign change in its bracket, and any root with `|Re ε| > 1e-8` is now rejected in both overloads.
- `compute_initial_bracket` and its fallback were removed. Only `extract` used them. The signatures of `extract` are unchanged.

---

## 3. Extracted roots against the Step 2 targets

`q̄=0.1`, 10000 K, frequencies in Ha. The limit is the Step 2 limit, `1e-3` relative.

| `r_s` | Target | Before | Now | Error |
|-------|--------|--------|-----|-------|
| 1 | 1.747400 | 0.3073 | 1.747611 | `1.2e-4` |
| 2 | 0.613738 | 0.0756 | 0.613766 | `4.5e-5` |
| 5 | 0.154849 | 0.0125 | 0.154853 | `2.5e-5` |

| Scalar `extract()`, error at `r_s` | 1 | 2 | 5 |
|------------------------------------|---|---|---|
| StandardRPA | `1.3e-4` | `4.9e-5` | `2.7e-5` |
| ZetaRPA, target with `v → W v` | `1.2e-4` | `4.7e-5` | `2.6e-5` |

The two-component branch rises with `q̄` and then ends. On a `q̄` grid of 0.05, the last point is 0.60 at `r_s=1`, 0.75 at `r_s=2`, and 0.90 at `r_s=5`.

---

## 4. Tests

**All limits were set before the first run of each test and were not changed.**

| Test | Checks | Limit |
|------|--------|-------|
| `SumRulesTest` | `extract()` against the targets in §3 | `1e-3` |
| `SumRulesTest` | `\|Im ε\|` at those roots | `1e-6` |
| `PlasmonPoleExtractorTest` | Branch at three `r_s`, `q̄` from 0.05 to 2, against a separate downward scan. It must rise and must not return once ended | `1e-9` |
| `PlasmonPoleExtractorTest` | Nothing returned at `r_s=1`, `q̄=1`, where only the ion mode is left | — |
| `PlasmonPoleExtractorTest` | Selection on `ε` functions with known zeros | `1e-9` |

**One existing check was replaced**, in the amplified-coupling case of `ZetaRPADielectricTest`. It compared the shift between the RPA and Zeta roots with a linear estimate, within 1%. That worked for the two damped zeros, which were `7.2e-5` apart. The plasmons are 28.6 apart, so a linear estimate no longer applies. The new check is exact: RPA `ε` at the Zeta root must equal `1 − 1/W`, within `1e-8`.

### Deliberate errors

One error per copy, built outside the repository. Only these three tests were run.

| Error put in | Caught by |
|--------------|-----------|
| Downward zeros instead of upward | All three tests |
| Scan starts below the ion modes | `PlasmonPoleExtractorTest` |
| Scan always stops at the ceiling | `ZetaRPADielectricTest` |
| No search for a narrow pair of zeros | `PlasmonPoleExtractorTest` |
| Most damped candidate instead of least | `PlasmonPoleExtractorTest` |

The last two were missed at first. RPA leaves only one candidate in the electron range, so no RPA state tests the ranking. The test on known zeros was added for them.

---

## 5. Open: ZetaRPA is not neutral at small `q̄`

**No formula was changed and no test covers this.** Static `S(q)` at 10000 K:

| `r_s` | `q̄` | StandardRPA `S_ee`, `S_ii`, `S_ei` | ZetaRPA `S_ee`, `S_ii`, `S_ei` |
|-------|------|-------------------------------------|----------------------------------|
| 1 | 0.02 | 0.0256, 0.0252, 0.0251 | 0.00034, 0.00004, 0.00002 |
| 2 | 0.02 | 0.0935, 0.0932, 0.0932 | 0.00034, 0.00013, 0.00009 |
| 2 | 0.1 | 0.0999, 0.0938, 0.0931 | 0.0074, 0.0025, 0.0017 |
| 2 | 1 | 0.540, 0.148, 0.080 | 0.473, 0.123, 0.054 |
| 5 | 0.02 | 0.3473, 0.3472, 0.3471 | 0.00069, 0.00068, 0.00058 |

**Cause.** ZetaRPA multiplies each `v_ab` by its own weight `W_ab`. Bare Coulomb coupling has `v_ee v_ii = v_ei²`, so the `1/q⁴` terms in `ε` cancel. With the weights, `W_ee W_ii − W_ei²` is not zero and they remain. `ε` then grows as `1/q⁴`, and all three `S` fall towards 0 as `q²`.

| State | `W_ee` | `W_ii` | `W_ei` | `W_ee W_ii − W_ei²` |
|-------|--------|--------|--------|----------------------|
| `r_s=1`, 1e4 K | 2.0370 | 1.0278 | 1.0542 | 0.98 |
| `r_s=2`, 1e4 K | 1.4741 | 1.0070 | 1.0138 | 0.46 |
| `r_s=5`, 1e4 K | 1.1716 | 1.0011 | 1.0023 | 0.17 |
| `r_s=2`, 1e7 K | 1.0000 | 1.0000 | 1.0000 | `1.3e-5` |

At 1e7 K the weights are close to 1, and the two paths agree within about `1e-4`. ZetaRPA is the command-line default, so its default static `S(q)` is affected. The scalar Zeta plasmon in §3 is not, because it has one species and one weight.

---

## 6. Command-line output

`r_s=2`, 10000 K, unless stated.

| Output | Before | Now |
|--------|--------|-----|
| Two-component roots, `q̄` from 0.1 to 50 | 14 | 14, at the same `q̄`, now the plasmon |
| Scalar StandardRPA / ZetaRPA roots | 14 / 16 | 14 / 16 |
| Scalar PolyLog roots | 102 | At every `q̄` |
| CPU time, standard run / scalar run | 5.7 s / 3.7 s | 15.4 s / 26.9 s |

- **PolyLog roots are not plasmons.** Its `Re ε` changes sign many times at small `q̄`. At `r_s=2` and `q̄=0.1` the returned root is 0.376, against a plasmon at 1.333. At large `q̄` it returns strongly damped roots. The rule reports the least damped upward zero, and `landau_damping` shows how damped it is.
- The run is slower because the whole electron range is scanned at every `q̄`, including those without a plasmon.

---

## 7. Guards

| Item | Value |
|------|-------|
| `ctest`, `BUILD_PHASE1=OFF` / `ON` | 25/25, exit `0` / 38/38, exit `0`. Built outside the repository |
| Ladder log | Unchanged, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |
| Standard output of the other tests | Unchanged, except run times printed by `Phase1KkVariableGridRungs` |
| `SumRulesTest` standard output sha256 | Old `ec3034d68e75b117a0fab79e4d9996eae4f6acb3ea404f986edb2057d5c3e206`, new `988b51a97c8947ab5568f91bb814d37e0f280d76cb7fe19c94429bf428dd37ed` |
| `PlasmonPoleExtractorTest` standard output sha256 | Old `4bfd9a93bddd9ee2bcb9ffbcc6662d0407d4ff6851db7c8d5f92b3784a359417`, new `1cbc822c972bd2d462df28741149326e250fc45b58ea8b1a41b63e93e90485f6` |
| `ZetaRPADielectricTest` standard output sha256 | Old `474b6b786fc56f932f118c9318ec9c6488b30cef4cb42b6f25fda1fd0aa020cb`, new `cb78ec17b1828b1712b7ab3a8df99ef844edc3a2f9cf67b337b2ce83483efacb` |
| `0.700554` or `7/40` | Not used |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 8. Fact / Inference / Proposal

**Fact.** `extract()` returns the plasmon at the three Step 2 states and follows one branch to its end. ZetaRPA static `S(q)` is not neutral at small `q̄` at 10000 K.

**Inference.** The neutrality gap follows from giving each channel its own weight. Any choice with `W_ee W_ii ≠ W_ei²` has the same small-`q̄` limit, whatever the fitted coefficients are.

**Proposal.** Each needs its own directive or ruling:

- **Rule on ZetaRPA at small `q̄` before regenerating figures.** Setting `W_ei = √(W_ee W_ii)` restores the cancellation, but it changes the locked weight for the cross channel. The alternative is to keep the formula and state the range where it is used.
- Decide whether PolyLog roots belong in the dispersion output at all.
- Then regenerate the tracked data and figures.

---

## 9. Non-claims

- A zero of `Re ε` is not the complex pole. The two agree only for weak damping, so the last points before the branch ends are approximate.
- Agreement at `q̄=0.1` does not validate the dispersion at every `q̄`.
- `W_ei = √(W_ee W_ii)` was not tested.
- Does not lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
