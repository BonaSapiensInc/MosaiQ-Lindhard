# `k_F`, `Im χ`, and `v`: production transition, Step 3

**Status:** `Q_MU_KF_IM_RE_TRANSITION_STEP_3`. **Production code change** to static `S(q)`, applied by user directive. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`kf_im_re_transition_step2_note.md`](kf_im_re_transition_step2_note.md) · [`kf_im_re_transition_note.md`](kf_im_re_transition_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `4cc8a5bd545b72889cb4145db502b32cff12eeea`

---

## 1. Result

- **Static `S(q)` now matches independent theory in the three limits tested:** Debye–Hückel at high temperature, free particles without coupling, and charge neutrality at small `q̄`. No constant was fitted.
- Both suites pass: `OFF` 25 of 25 and `ON` 38 of 38, both exit `0`.
- **Every static `S(q)` value made before this step is superseded**, including tracked data and figures. They were not regenerated here.
- The neutrality test covers StandardRPA only. The default path, ZetaRPA, is not neutral at small `q̄` (§5).

---

## 2. What changed

| Item | Before | Now |
|------|--------|-----|
| Frequency range | `ω̄` from 0.01 up to the cut | `−cut ≤ ω̄ ≤ cut` |
| `S_ei` | Low by `√(m_i/m_e)` = 42.85 | Same normalization as `S_ee` and `S_ii` |
| Integration | Trapezoid with a fixed step | Adaptive 15-point Gauss–Kronrod panels, placed around the zeros of `Re ε` |
| Undamped plasmon | Missed | Added by its weight in closed form |
| `static_omega_min` | 0.01 | Removed |

- `Im χ` is odd in `ω`, so the two signs combine exactly: `S(ω) + S(−ω) = −Im χ · coth(ω/2T)`.
- `--omega-cut` now means `|ω̄| ≤ cut` for static `S(q)`. A cut of `0` still gives an error.
- `--omega-step` is now the largest mean node spacing. The default, 0.002, is unchanged.
- **The `S(q,ω)` export is unchanged.** It writes `ω > 0` only, stops at the cut, and keeps its existing column scaling. Its `S_ii` and `S_ei` columns therefore lack the factors `m_i/m_e` and `√(m_i/m_e)` used in static `S(q)`.
- `evaluate_lindhard`, the extractor, and all constants are unchanged.

---

## 3. Tests

**The limits were set before the first run and were not changed after it.** An earlier prototype had already compared Debye–Hückel and free-electron values, so those two results were not blind.

| Test, in `SumRulesTest` | States | Limit | Largest error |
|-------------------------|--------|-------|---------------|
| Debye–Hückel `S_ee`, `S_ii`, `S_ei` | `r_s=1` at 1e8 K, `r_s=2` and 5 at 1e7 K, `q/κ` = 0.3, 1, 3 | `1e-3` | `3.4e-4` |
| No coupling: `S_ee`, `S_ii` against Fermi occupations, `S_ei` against 0 | `r_s` = 1, 2, 5 at 1e4 K and `r_s=2` at 1e5 K, five `q̄` from 0.1 to 4 | `1e-6` | below `1e-12` |
| Neutrality: spread of the three `S`, relative to `S_ee` | `r_s` = 1, 2, 5 at 1e4 K, `q̄=0.02` | `2.5e-2` | `1.8e-2` |
| `S_ee + S_ii − 2S_ei` against the plasmon, relative | Same | `1e-2` | `6.2e-4` |
| Node spacing 0.2 against 0.01 | `r_s=2` at 1e4 K, five `q̄` from 0.02 to 4 | `1e-6` | below `1e-15` |

- The Debye–Hückel limit is about twice the expected quantum correction, because that theory is classical.
- The neutrality spread is a real `q²` term. It falls from `1.8e-2` at `r_s=1` to `4.5e-4` at `r_s=5`.

### `OmegaCutTest`

State: `r_s=1`, 31177.5 K, `q̄=2`, ZetaRPA. No existing limit was changed. The new check compares `S(q)` with a direct sum that evaluates `ω < 0` and `ω > 0` separately. Its limit is `1e-6`, and the largest difference is `7.4e-8`.

| Value | Before | Now | Part from `ω < 0` |
|-------|--------|-----|--------------------|
| `S_ee`, cut 3 | 0.274226 | 0.274494 | 0.001133 |
| `S_ee`, cut 30 and default | 0.961005 | 0.962868 | 0.001133 |
| `S_ii`, cut 30 | 0.1787 | 0.349227 | 0.137635 |
| `S_ei`, cut 30 | 0.000309 | 0.026108 | 0.010364 |

The old `S_ii` and `S_ei` were computed separately at step 0.002. The old `S_ee` values are the test's own output at step 0.05.

### Changes after the first run

The first run passed but was slow. Rounding noise in the flat part of `Re ε` was read as thousands of modes, and some calls took over 10 s of CPU. A minimum of `Re ε` now counts as a mode only below 0.9. The reference sum in `OmegaCutTest` was also cut from 200000 to 20000 intervals. No limit changed, and `S` agreed to six decimals at all 60 comparison points.

---

## 4. Deliberate errors

One error per copy, built outside the repository. Only these two tests were run.

| Error put in | `SumRulesTest` | `OmegaCutTest` |
|--------------|----------------|----------------|
| Positive `ω` only | Fails at Debye–Hückel | Fails |
| `S_ei` low by `√(m_i/m_e)` | Fails at Debye–Hückel | Fails |
| No search for modes | Fails at the plasmon check | Passes |
| Weight of undamped modes dropped | Fails at the plasmon check | Passes |

**The neutrality spread alone does not detect a missing plasmon.** Without it, the spread at `r_s=1` drops to `1.5e-3` and looks better. The `S_ee + S_ii − 2S_ei` check is the one that catches it.

---

## 5. Old and new values

`T` = 10000 K, StandardRPA, cut 30, default step.

| `r_s` | `q̄` | `S_ee` old → new | `S_ii` old → new | `S_ei` old → new |
|-------|------|------------------|------------------|------------------|
| 2 | 0.1 | 0.0000 → 0.0999 | 0.0000 → 0.0938 | 0.0000 → 0.0931 |
| 2 | 1 | 0.5175 → 0.5404 | 0.0737 → 0.1476 | 0.0009 → 0.0804 |
| 5 | 1 | 0.4592 → 0.5793 | 0.1762 → 0.3989 | 0.0029 → 0.2819 |

**ZetaRPA differs strongly at small `q̄`.** At `r_s=2`, 10000 K, and `q̄=0.02`, it gives `S_ee`, `S_ii`, `S_ei` = 0.00034, 0.00013, 0.00009. StandardRPA gives 0.0935, 0.0932, 0.0932. At 1e7 K the two paths agree to about `1e-4`. Both use the same integrator.

At the default step, the median CPU time per `q̄` rose from 0.64 s to 0.90 s over the comparison states, on a busy machine.

---

## 6. Guards

| Item | Value |
|------|-------|
| `ctest`, `BUILD_PHASE1=OFF` / `ON` | 25/25, exit `0` / 38/38, exit `0`. Built outside the repository |
| Ladder log | Unchanged, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |
| Standard output of the other tests | Unchanged, except run times printed by `Phase1KkVariableGridRungs` |
| `OmegaCutTest` standard output sha256 | Old `5c1ff481aba167defad55508cd56c36c519cd5ca080a85b7058138049a15b200`, new `845fef662d4830fff779aefcaa780bf8b40596ffb4eef761a654523dde4a3711` |
| `SumRulesTest` standard output sha256 | Old `49b3463940fbdd4698373ae44e63b1807bb016348a5bd061240cd096fc04eba9`, new `ec3034d68e75b117a0fab79e4d9996eae4f6acb3ea404f986edb2057d5c3e206` |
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

## 7. Fact / Inference / Proposal

**Fact.** Static `S(q)` covers both signs of `ω`, all three channels share one normalization, and every new test passes under limits set in advance.

**Inference.** The small ZetaRPA values at small `q̄` come from its own response formula and not from the integration, because the paths share the integrator and StandardRPA reaches the neutral limit. Whether that formula is right at small `q̄` was not examined.

**Proposal.** Each needs its own directive:

- **Step 4:** an extractor that selects the weakly damped root, tested against the plasma frequency from Step 2.
- After Step 4, regenerate the tracked data and figures.
- Review ZetaRPA at small `q̄` before using its static `S(q)` there.

---

## 8. Non-claims

- Agreement in three limits does not validate `S(q)` at every density, temperature, and `q̄`.
- RPA leaves out correlations that matter at large `r_s` and low temperature.
- PolyLog is not covered, and ZetaRPA is covered only by the comparison in `OmegaCutTest`.
- Does not lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
