# `q`-dependent ZetaRPA weights: prototype outside production

**Status:** `Q_MU_ZETA_Q_DEPENDENT_WEIGHT_PROTOTYPE`. **Documentation only. No repository code, test, data, or figure changed, and no `W_ab(q)` form is adopted.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`zeta_rpa_small_q_and_polylog_criteria_note.md`](zeta_rpa_small_q_and_polylog_criteria_note.md) · [`kf_im_re_transition_step4_note.md`](kf_im_re_transition_step4_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `6189c06dc051d23b0a375c61abc6a96e822ff1b1`

---

## 1. Result

- **The quartic form Q4 meets every limit** when it is applied to the two-component matrix only. It is neutral at all five states, and it keeps 76 of 76 two-component and 400 of 400 scalar rescues. Both suites pass.
- **The quadratic form Q2 does not.** It misses the neutrality limit at `r_s=1` (0.0264 against 0.025), and its `S_ee` is 19% to 33% below StandardRPA at 1e4 K.
- **The rescues are weaker than the counts suggest.** The largest rescued `|χ_ee|` is 0.29 with the locked weights, 6.9 with Q2, and 167 with Q4. All count as rescued because the limit is `1e6`.
- **Applying either form to the scalar path as well breaks three existing tests**, which assume a constant weight.

---

## 2. Form, fixed before scoring

`W_ab(q) = 1 + (W_ab − 1) g(q̄)`

`W_ab` are the current locked weights, including the mean regime for `W_ei`. One `g` is used for all three channels.

| Name | `g(q̄)` | Crossover `κ` |
|------|---------|----------------|
| Q2 | `q̄² / (q̄² + κ²)` | 1, which is `k_F` |
| Q4 | `q̄⁴ / (q̄⁴ + κ⁴)` | 1, which is `k_F` |

`κ` = 0.5 and 2 were run for sensitivity only and were not scored. `κ=1` was not fitted or derived. It is the natural unit of `q̄`.

**Expected before scoring.** The term that breaks neutrality is `v² χ_e χ_i (W_ee W_ii − W_ei²)`. With `q`-dependent weights the bracket starts as `g (W_ee + W_ii − 2 W_ei)`, and `v²` grows as `1/q⁴`.

- Q2 leaves a `1/q²` term, the same order as the StandardRPA terms. `S` is neutral as `q → 0`, but at a shifted value.
- Q4 leaves a finite term, which is negligible. `S` returns to StandardRPA.

### Limits, fixed before scoring

| Check | Limit |
|-------|-------|
| Neutrality at `q̄=0.02` | `(max − min) / S_ee ≤ 0.025` |
| Value at `q̄=0.02` | `S_ee` within 0.025 of StandardRPA, relative. Added because a small spread alone was not sufficient for option A |
| Rescue | 76 of 76 and 400 of 400 |
| Large `q̄` | Each `S_ab` within 0.01 of option A at `q̄=4` |
| Continuity, `q̄` from 0.05 to 6 in steps of 0.05 | Largest step in each `S_ab` at most 1.5 times that of StandardRPA |
| Plasmon at `q̄` = 0.02, 0.05, 0.1, for 1e4 K | `1e-3` relative, target with `W_ab(q)` |

---

## 3. Neutrality at `q̄=0.02`

Spread, then `S_ee` relative to StandardRPA. Bold fails.

| State | StandardRPA | A | Q2 | Q4 |
|-------|-------------|---|----|----|
| `r_s=1`, 1e4 K | 0.0178 | **0.937**, **−99%** | **0.0264**, **−33%** | 0.0178, −0.02% |
| `r_s=2`, 1e4 K | 0.0032 | **0.743**, **−100%** | 0.0046, **−30%** | 0.0032, −0.02% |
| `r_s=5`, 1e4 K | 0.0004 | **0.168**, **−100%** | 0.0005, **−19%** | 0.0004, −0.01% |
| `r_s=2`, 1e5 K | 0.0006 | **0.034**, **−97%** | 0.0006, −1.4% | 0.0006, 0.00% |
| `r_s=2`, 1e6 K | 0.0039 | 0.0049, **−11%** | 0.0039, −0.01% | 0.0039, 0.00% |

- **The Q2 miss at `r_s=1` is not a remaining neutrality gap.** `S_ee − S_ii` is 0.00044 for both StandardRPA and Q2. Q2 lowers `S_ee`, so the ratio rises.
- The value check treats StandardRPA as correct at small `q̄`. A real local-field correction can shift this value, so this check alone does not show that Q2 is wrong.

| Sensitivity, 1e4 K, `S_ee` relative to StandardRPA | `κ=0.5` | `κ=1` | `κ=2` |
|-----------------------------------------------------|---------|-------|-------|
| Q2, `r_s` = 1 / 2 / 5 | −65% / −63% / −49% | −33% / −30% / −19% | −11% / −10% / −6% |
| Q4, `r_s` = 1 / 2 / 5 | −0.3% / −0.3% / −0.2% | −0.02% / −0.02% / −0.01% | 0.00% |

---

## 4. Rescue

| Option | Neutral at 1e4 K | Two-component rescue | Largest rescued `\|χ_ee\|` | Smallest `\|ε\|` |
|--------|------------------|----------------------|-----------------------------|-------------------|
| A, locked | No | 76/76 | 0.29 | 0.30 |
| B, `W_ei = √(W_ee W_ii)` | No | 76/76 | 0.29 | Not recorded |
| C, fallback to StandardRPA | Yes | 0/76 | — | — |
| C, flag | No, but marked | 76/76 | 0.29 | 0.30 |
| Q2, `κ=1` | Not at `r_s=1` | 76/76 | 6.9 | 0.012 |
| **Q4, `κ=1`** | **Yes** | **76/76** | **167** | **0.0005** |
| Q4, `κ=0.5`, not scored | Yes | 76/76 | 10.7 | 0.008 |
| Q4, `κ=2`, not scored | Yes | 76/76 | 2660 | 0.00003 |

- The largest values are all at `q̄=0.2`, the lowest `q̄` in the sweep. `g` is 0.038 there for Q2 and 0.0016 for Q4, so the weights are almost 1.
- **Neutrality and strong rescue pull against each other.** A weight close enough to 1 to be neutral moves the pole only slightly.
- No form makes any of the other 724 points extreme.

| Scalar Phase Z1 sweep | Rescued | Largest `\|χ\|`, experimental weight |
|------------------------|---------|----------------------------------------|
| Current code, or matrix only | 400/400. Identical rescue file | 6.9 |
| Q2 in the scalar path | 400/400 | 164 |
| Q4 in the scalar path | 400/400 | 3956 |

---

## 5. Larger `q̄`, continuity, and plasmon

`S_ee`, `S_ii`, `S_ei` at `r_s=2`, 1e4 K:

| `q̄` | StandardRPA | A | Q2 | Q4 |
|------|-------------|---|----|----|
| 0.1 | 0.0999, 0.0938, 0.0931 | 0.0074, 0.0025, 0.0017 | 0.0675, 0.0615, 0.0607 | 0.0994, 0.0933, 0.0926 |
| 0.5 | 0.240, 0.107, 0.090 | 0.158, 0.048, 0.029 | 0.208, 0.081, 0.063 | 0.229, 0.098, 0.080 |
| 1 | 0.540, 0.148, 0.080 | 0.473, 0.123, 0.054 | 0.503, 0.133, 0.065 | 0.503, 0.133, 0.065 |
| 2 | 0.947, 0.271, 0.038 | 0.922, 0.268, 0.036 | 0.927, 0.269, 0.036 | 0.924, 0.268, 0.036 |
| 4 | 0.9965, 0.5704, 0.0041 | 0.9948, 0.5688, 0.0042 | 0.9949, 0.5689, 0.0042 | 0.9949, 0.5688, 0.0042 |

- **Large `q̄`: both pass.** The largest difference from A at `q̄=4` is 0.0004, over all states and channels.
- **Continuity: both pass.** The largest step is at most 1.10 times that of StandardRPA for Q2 and 1.05 times for Q4. There is no jump, unlike option C with fallback.
- **Plasmon: both pass.** The largest error is `1.2e-4`. At 1e6 K every path, including StandardRPA, exceeds `1e-3` from `q̄=0.05`, as recorded before.
- **The plasmon now tends to the StandardRPA plasma frequency as `q → 0`.** At `r_s=1`, `q̄=0.1`, in Ha: StandardRPA 1.7476, Q4 1.7477, Q2 1.7563, A 2.4766.
- **The ion mode is acoustic again.** At `r_s=2` and `q̄` = 0.02, 0.05, 0.1, in `ω̄`: StandardRPA and Q4 both give 0.0006, 0.0016, 0.0032. Q2 gives 0.0007, 0.0019, 0.0038. The false ion mode of A at `r_s=5` is gone.
- **The Step 4 two-component roots do not change**, because `extract()` uses StandardRPA `ε` there.

---

## 6. Tests

| Build, `κ=1` | `OFF` | `ON` |
|--------------|-------|------|
| Q2, matrix only | 25/25, exit `0` | 38/38, exit `0` |
| Q4, matrix only | 25/25, exit `0` | 38/38, exit `0` |
| Q2, matrix and scalar | 22/25, exit `8` | 35/38, exit `8` |
| Q4, matrix and scalar | 22/25, exit `8` | 35/38, exit `8` |

The same three tests fail in all four failing runs. Test copies with only the expected weight changed to `W(q)` were then run:

| Test | What it assumes | Q2 | Q4 |
|------|-----------------|----|----|
| `ZetaRPATest` | The applied weight equals the constant weight | Passes | Passes |
| `SumRulesTest` | Scalar Zeta plasma frequency scales with the constant weight | Passes, up to `1.3e-4` | Passes, up to `1.3e-4` |
| `ZetaRPADielectricTest` | The same, and an RPA `ε` above 0.5 at the Zeta root | Passes | **Still fails** the 0.5 check |

At `q̄=0.5` the Q4 weight is too close to 1 for the shift that the last check expects.

**Passing in the matrix-only scope is weak evidence.** The previous note showed that no current test separates the ZetaRPA options. That scope also leaves the scalar and matrix paths with different `W_ee` at the same `q̄`.

---

## 7. Guards

| Item | Value |
|------|-------|
| Repository `simulator/src` and `simulator/tests` | Unchanged |
| Ladder log | Byte-identical in all four `ON` builds, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |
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

**Fact.** Q4 with `κ=1`, in the matrix only, meets all six limits. Q2 misses the neutrality limit at `r_s=1` and the value limit at all three 1e4 K states. Both keep every rescue, with a larger response than the locked weights.

**Inference.**

- To return to StandardRPA as `q → 0`, `W − 1` must fall faster than `q²`.
- **The rescue count does not measure whether a pole is removed.** In the scalar path, ZetaRPA at `v` is RPA at `W v`. The pole moves to another `v`. The sweep places `v` on the RPA pole, so any weight different enough from 1 passes.

**Proposal.** Each needs its own directive or ruling:

- **Keep option C, flag, as the interim rule.** Do not adopt Q4 yet: `κ` has no physical basis so far, and it sets the size of the rescued response.
- Derive the small-`q̄` form and `κ` from a physical condition, such as the compressibility sum rule. That would also decide between the Q2 and Q4 behavior.
- Replace the rescue count with a check that does not depend on where `v` is placed.
- Rule on scope. If the scalar path also changes, three tests need new expected values.
- Tracked data and figures wait for these rulings.

---

## 9. Non-claims

- Neutrality at `q̄=0.02` and agreement with StandardRPA do not show that `S(q)` is correct between `q̄` = 0.1 and 2, where the forms differ most.
- `κ=1` was fixed in advance, but it is a choice. Only two shapes of `g` were tried.
- Does not change any locked weight, lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
