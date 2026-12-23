# ZetaRPA at small `q̄`, and rules for PolyLog dispersion output

**Status:** `Q_MU_ZETA_SMALL_Q_POLYLOG_CRITERIA`. **Documentation only. No code, test, data, or figure changed, and no ZetaRPA option is adopted.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`kf_im_re_transition_step4_note.md`](kf_im_re_transition_step4_note.md) · [`../../../zeta_rpa_integration.md`](../../../zeta_rpa_integration.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `479220c53e713961317dd909fd6a5d4627ca9a0d`

---

## 1. Result

- **No option gives both neutrality and strong-coupling rescue.** A and B are not neutral at small `q̄`. C is neutral there only if it falls back to StandardRPA, and then it loses every two-component rescue.
- **`W_ei = √(W_ee W_ii)` does not restore neutrality.** This corrects the proposal in the Step 4 note, which had not tested it. It removes the `1/q⁴` term, but `S_ee / S_ii` then tends to `W_ii / W_ee` instead of 1.
- **PolyLog output is excluded from plasmon dispersion by default (§5).** Its small-`q̄` roots come from an inaccurate evaluation, and for `f ≥ 1` its `ε` has no zero at all.
- The present code does not yet follow the §5 rules.

---

## 2. Options

ZetaRPA replaces `v_ab` by `W_ab v_ab`. All builds and runs were outside the repository.

| Option | Weights |
|--------|---------|
| A | Current locked weights |
| B | `W_ei = √(W_ee W_ii)`, others unchanged |
| C, fallback | A, but StandardRPA below a `q̄` limit |
| C, flag | A, with rows below that limit marked |
| Common (control, not a proposal) | `W_ee` in all three channels |

B changes a locked item: `W_ei` is evaluated at the mean regime of the two species.

| State | `Γ` | `W_ee` | `W_ii` | `W_ei`, A | `W_ei`, B |
|-------|-----|--------|--------|-----------|-----------|
| `r_s=1`, 1e4 K | 31.2 | 2.0370 | 1.0278 | 1.0542 | 1.4469 |
| `r_s=2`, 1e4 K | 15.6 | 1.4741 | 1.0070 | 1.0138 | 1.2184 |
| `r_s=5`, 1e4 K | 6.24 | 1.1716 | 1.0011 | 1.0023 | 1.0830 |
| `r_s=2`, 1e5 K | 1.56 | 1.0337 | 1.0001 | 1.0001 | 1.0168 |
| `r_s=2`, 1e6 K | 0.156 | 1.0010 | 1.0000 | 1.0000 | 1.0005 |

---

## 3. Neutrality and `S(q)`

Limit, set before the first run: `(max − min) / S_ee ≤ 2.5e-2` at `q̄=0.02`, as in Step 3. Each cell gives `S_ee`, `S_ii`, `S_ei`, then this spread.

| State | StandardRPA | A | B | Common |
|-------|-------------|---|---|--------|
| `r_s=1`, 1e4 K | 0.0256, 0.0252, 0.0251 (0.018) | 0.0003, 0.0000, 0.0000 (**0.94**) | 0.0249, 0.0486, 0.0345 (**0.96**) | 0.0255, 0.0252, 0.0251 (0.013) |
| `r_s=2`, 1e4 K | 0.0935, 0.0932, 0.0932 (0.003) | 0.0003, 0.0001, 0.0001 (**0.74**) | 0.0896, 0.1308, 0.1081 (**0.46**) | 0.0934, 0.0932, 0.0932 (0.003) |
| `r_s=5`, 1e4 K | 0.3473, 0.3472, 0.3471 (0.000) | 0.0007, 0.0007, 0.0006 (**0.17**) | 0.3279, 0.3836, 0.3545 (**0.17**) | 0.3473, 0.3472, 0.3471 (0.000) |
| `r_s=2`, 1e5 K | 0.4083, 0.4083, 0.4081 (0.001) | 0.0114, 0.0117, 0.0113 (**0.034**) | 0.4028, 0.4163, 0.4093 (**0.034**) | 0.4083, 0.4083, 0.4081 (0.001) |
| `r_s=2`, 1e6 K | 0.4973, 0.4973, 0.4954 (0.004) | 0.4403, 0.4408, 0.4386 (0.005) | 0.4971, 0.4976, 0.4954 (0.004) | Same as StandardRPA |

- Bold cells fail. **A small spread is not sufficient:** at 1e6 K, A passes but is 11% below StandardRPA.
- For B, the measured `S_ee / S_ii` at 1e4 K is 0.511, 0.685, and 0.855. `W_ii / W_ee` is 0.505, 0.683, and 0.855.

At larger `q̄`, 1e4 K, `S_ee`, `S_ii`, `S_ei`:

| `r_s`, `q̄` | StandardRPA | A | B | Common |
|-------------|-------------|---|---|--------|
| 1, 1 | 0.577, 0.064, 0.024 | 0.499, 0.056, 0.016 | 0.507, 0.083, 0.032 | 0.508, 0.046, 0.025 |
| 2, 1 | 0.540, 0.148, 0.080 | 0.473, 0.123, 0.054 | 0.499, 0.178, 0.094 | 0.502, 0.129, 0.082 |
| 5, 1 | 0.579, 0.399, 0.282 | 0.497, 0.346, 0.218 | 0.558, 0.426, 0.291 | 0.571, 0.388, 0.287 |
| 2, 4 | 0.997, 0.570, 0.004 | 0.995, 0.569, 0.004 | 0.995, 0.570, 0.005 | 0.995, 0.477, 0.005 |

The common weight is neutral, but it puts the electron weight on the ions and lowers `S_ii` at large `q̄`.

### Range for option C

The range is set by the share of static `ε` that comes from the leftover `1/q⁴` term. The working limit is 1%.

| State | `q̄` where the share is 1% | 10% | Share at `q̄=0.02` |
|-------|----------------------------|-----|---------------------|
| `r_s=1`, 1e4 K | 2.90 | 1.85 | 1210 |
| `r_s=2`, 1e4 K | 2.75 | 1.74 | 1040 |
| `r_s=5`, 1e4 K | 2.53 | 1.38 | 567 |
| `r_s=2`, 1e5 K | 1.03 | 0.40 | 35 |
| `r_s=2`, 1e6 K | 0.079 | 0.023 | 0.13 |

- **A weak-`Γ` gate does not help.** The gap grows with coupling, and the 1e4 K states all pass the project's strong-coupling test (`Γ ≥ 10` or `r_s ≥ 5`). The limit has to be on `q̄`, per state.
- At 1e4 K the range covers the whole plasmon branch, which ends below `q̄` ≈ 0.9.
- Fallback leaves a step in `S_ee` at the limit: 0.984 against 0.977 at `r_s=2`, 1e4 K.

---

## 4. Plasmon roots and rescue

**The Step 4 roots do not change under any option.** Two-component `extract()` uses StandardRPA `ε`, and scalar ZetaRPA uses only `W_ee`. The table therefore uses the dressed two-component `ε` directly. `q̄=0.1`, 1e4 K, Ha.

| `r_s` | A | B | Common |
|-------|---|---|--------|
| 1 | 2.47658 | 2.47674 | 2.47706 |
| 2 | 0.74343 | 0.74347 | 0.74353 |
| 5 | 0.16750 | 0.16750 | 0.16751 |

- All are within `6.5e-5` of the target with dressed weights, for `q̄` from 0.02 to 0.1. The limit is `1e-3`, as in Step 2. The plasmon does not separate the options.
- At 1e6 K every path, including StandardRPA, exceeds `1e-3` from `q̄=0.05`. The target is only leading order in `q̄`.
- **The ion mode does separate them.** At `r_s=2` and `q̄` = 0.02, 0.05, 0.1, in `ω̄`: StandardRPA gives 0.0006, 0.0016, 0.0032, and B gives 0.0006, 0.0014, 0.0028. Both are acoustic. A gives 0.0156, 0.0170, 0.0175, which tends to a finite frequency.

| Rescue of points where StandardRPA is extreme | A | B | C, fallback | C, flag | Common |
|------------------------------------------------|---|---|-------------|---------|--------|
| Scalar Phase Z1 sweep, 400 points | 400 | 400 | Not applicable: one species | 400 | 400 |
| Two-component version, 76 points | 76 | 76 | **0** | 76 | 76 |

- The scalar sweep output is identical under A, B, and common. It uses one weight and never `W_ei`, so it cannot test B.
- The two-component version uses the same `r_s`, `Γ`, `q`, and `ω` values at 1000 K. All 76 points lie inside the C range.

**No current test separates the options.** With B or the common weight built in, both suites still pass: `OFF` 25 of 25 and `ON` 38 of 38.

---

## 5. Rules for PolyLog output

Pathway A uses `ε = 1 / Li_s(z)` with `z = v χ` and `s = f`, the shape factor.

### Why it is not a plasmon output

1. **For `f ≥ 1`, `ε` has no zero.** `Li_s` would have to be infinite, and on its principal branch that happens only at `z=1` with `s < 1`. For `f < 1` that point is the StandardRPA plasmon, so PolyLog cannot shift it. A sign change of `Re ε` elsewhere is not a mode.
2. **The evaluator is inaccurate where the small-`q̄` roots lie.** It was compared with a 30-digit reference at 444 points.

| Region | Error in `Li_s` |
|--------|-----------------|
| Close to the cut: `Re z > 1`, `\|Im z\| < 0.3 Re z` | Above 1% at all 31 points, and up to 5 times the value itself. A further 36 returned no value |
| Elsewhere, `f` = 1.53 and 2.46 | Up to `8e-5` |
| Elsewhere, `f` = 0.75 | Up to `1e-3` |
| Elsewhere, `f` = 0.058 | **About 50%** |

The last row matches the part of the integral cut off at `u = −12.8`, which is `e^{−12.8 s}` = 0.48. The error near the cut fits a pole almost on the integration line.

The returned roots at `q̄=0.1` differ from the reference sign change of `Re ε`, both divided by the plasma frequency:

| State, `Γ` | `f` | Returned | Reference |
|------------|-----|----------|-----------|
| `r_s=1`, 31.2 | 1.53 | 0.283 | 0.46–0.51 |
| `r_s=1`, 50 | 2.46 | 0.283 | 0.23–0.26 |
| `r_s=2`, 15.6 | 0.75 | 0.284 | 0.80–0.90 |
| `r_s=2`, 1.56 | 0.058 | 0.799 | 1.01–1.13 |

### Row checks

Set before the count below was run:

- Exactly one upward zero of `Re ε`.
- Width over `ω̄` at most 0.1, with width `|Im ε / (∂Re ε/∂ω̄)|`.
- `ω̄` at least 0.9 of the plasma frequency.

Rows with a root, and rows that pass, out of 80 values of `q̄` from 0.05 to 4:

| State, `Γ` | StandardRPA | ZetaRPA | PolyLog |
|------------|-------------|---------|---------|
| `r_s=1`, 31.2 | 12 / 11 | 16 / 15 | 80 / 0 |
| `r_s=2`, 15.6 | 15 / 15 | 18 / 17 | 80 / 0 |
| `r_s=5`, 6.24 | 18 / 16 | 20 / 17 | 80 / 6 |
| `r_s=2`, 1.56 | 11 / 9 | 11 / 9 | 80 / 6 |

The PolyLog rows that pass were not checked against the reference, so they are not accepted as plasmons.

### Rules

| # | Rule | Present code |
|---|------|--------------|
| P1 | PolyLog is never used in two-component dispersion or `S(q, ω)` | Followed. The command line refuses it without `--scalar-diagnostic` |
| P2 | PolyLog roots are written only when `--pathway polylog-rpa` **and** `--scalar-diagnostic` are both given | **Not followed.** Every scalar run writes the column |
| P3 | They go to a separate file, not beside StandardRPA and ZetaRPA roots | **Not followed** |
| P4 | Each row carries the number of upward zeros, width over `ω̄`, `Im ε`, and one status: `multiple_zeros`, `strongly_damped`, `below_plasma_frequency`, `evaluator_unverified`, or `checks_passed` | **Not followed** |
| P5 | Status is `evaluator_unverified` unless `Li_s` at that root agrees with an independent reference within 1% | **Not followed** |
| P6 | No row is labelled a plasmon. For `f ≥ 1` this holds whatever the status | **Not followed** in `scripts/plot_pathway_ab_dispersion.py`, which plots it as a dispersion branch |
| P7 | It does not appear as a branch in tracked figures | Applies from the next regeneration |

---

## 6. Guards

| Item | Value |
|------|-------|
| Repository `simulator/src` and `simulator/tests` | Unchanged |
| `ctest` at the baseline code, `BUILD_PHASE1=OFF` / `ON` | 25/25, exit `0` / 38/38, exit `0`. Built outside the repository |
| Ladder log | Unchanged, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |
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

**Fact.** A and B fail the neutrality limit at 1e4 K and 1e5 K. Fallback loses all 76 two-component rescues. PolyLog returns roots at `q̄=0.1` that differ from the reference in all four states.

**Inference.** Neutrality needs `W_ee = W_ii = W_ei` as `q → 0`. Constant weights that differ by species cannot meet that. Weights that depend on `q` and tend to 1 as `q → 0` can.

**Proposal.** Each needs its own directive or ruling:

- **Interim: C, flag.** Keep the locked weights and mark ZetaRPA two-component rows below the 1% limit as not neutral. Use StandardRPA for static `S(q)` in figures there.
- Do not adopt B. It changes a locked weight without restoring neutrality.
- Prototype `W_ab(q)` with `W_ab → 1` as `q → 0`, outside the repository. Check that it keeps the rescues, because all 76 lie inside the C range.
- Apply P2 to P6 in code, then regenerate the tracked data and figures.

---

## 8. Non-claims

- The 1% range limit and the P5 limit are working choices, not derived values.
- `q`-dependent weights were not tested.
- A finite `χ` at a rescued point does not show that it is correct.
- The evaluator was compared at four `f` values and `q̄` = 0.1, 0.35, and 1 only.
- Does not change any locked weight, lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
