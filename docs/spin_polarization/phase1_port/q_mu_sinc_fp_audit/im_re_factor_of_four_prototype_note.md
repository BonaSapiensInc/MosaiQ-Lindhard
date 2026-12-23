# Factor of four and `7/40`: prototype outside production

**Status:** `Q_MU_IM_RE_FACTOR_OF_FOUR_PROTOTYPE_NOTE`. Prototype comparison only. **No repository code is changed, nothing is adopted, and no figure regeneration is approved.** The rulings on production `Im χ` and on `7/40` are both `PENDING_USER_RULING`. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`im_re_factor_of_four_review_note.md`](im_re_factor_of_four_review_note.md) · [`f_full_production_transition_note.md`](f_full_production_transition_note.md) · [`../../02_stage0_spec_card.md`](../../02_stage0_spec_card.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `78a4be8c6a9113e5d8e544164f93d4b61c88a36b`

---

## 1. Result

- **Dividing `Im χ` by four makes the response causal.** The coupled f-sum and the static Kramers–Kronig check then hold to `2.3e-6` or better at every state tried. Production misses both, by up to a factor of 7.5 on the f-sum.
- **`7/40` has to change with it.** Alone, the division drops `S_ee` at large `q̄` from 0.999 to 0.250. With `7/10` it returns to 0.999.
- **The origin of `7/40` is now confirmed numerically.** It is a rounded form of `0.700554/4`: the locked `k_F` prefactor times the factor of four.
- **The suite passes 34 of 38 with either change.** Three failures only encode the old prefactor. The fourth, `SumRulesTest`, also has two checks that need new right-hand sides.
- **A separate problem appeared: the fixed frequency grid is not reliable for `S(q)` at `q̄<=1`,** in any variant. Changing the constants does not fix it.

---

## 2. Variants

Each variant is a full copy of the source outside the repository, built with `BUILD_PHASE1=ON`.

| Variant | `imaginary_lindhard` prefactor | Static `S` calibration |
|---------|-------------------------------|------------------------|
| A. Production | `−π/q̄` | `7/40` |
| B. Option 2 only | `−π/(4q̄)` | `7/40` |
| C. Option 2 and rescaling | `−π/(4q̄)` | `7/10` |

B and C differ only in the constant, so their response, f-sum ratios, roots, and SCR values are identical. Unless stated, the state is `r_s=2`, 10000 K, two components, standard RPA.

---

## 3. Static `S_ee(q)`

"Grid" is the engine's own function. "Resolved" integrates the same response with panels that follow each root of `Re ε`, reaches down to `ω̄=0`, and adds an undamped plasmon by its weight.

| `q̄` | A grid | B grid | C grid | A resolved | B resolved | C resolved |
|-----|--------|--------|--------|------------|------------|------------|
| 0.1 | 0.00002 | 0.00001 | 0.00003 | 0.0098 | 0.0132 | 0.0529 |
| 0.35 | 0.0047 | 0.0057 | 0.0227 | 0.0246 | 0.0282 | 0.1129 |
| 0.5 | 0.0024 | 0.0040 | 0.0161 | 0.0394 | 0.0435 | 0.1739 |
| 1 | 0.0620 | 0.1188 | 0.4753 | 0.0617 | 0.1112 | 0.4446 |
| 2 | 0.6697 | 0.2241 | 0.8963 | 0.6704 | 0.2244 | 0.8976 |
| 4 | 0.9876 | 0.2483 | 0.9933 | 0.9875 | 0.2483 | 0.9934 |
| 8 | 0.9988 | 0.2497 | 0.9989 | 0.9988 | 0.2497 | 0.9989 |
| 16 | 0.9992 | 0.2498 | 0.9992 | 0.9992 | 0.2498 | 0.9992 |

- **A and C agree at large `q̄` and part below about 4.** At `q̄=1`, C is seven times A. Production screens too strongly there.
- **The grid misses narrow features at small `q̄`.** Its values are too low at `q̄<=0.5`. They can also be too high: at `r_s=1`, 10000 K, `q̄=1`, C gives 1.240 on the grid and 0.351 resolved. A gives 0.367 and 0.074.
- `S_ii` changes in the same way. Resolved at `q̄=1`, it is 0.0115 in A, 0.0193 in B, and 0.0770 in C.
- The code integrates `ω̄>0` only, so `S_ii` without coupling starts near 0.5 at small `q̄` rather than 1. This holds in A and C alike, and is not addressed here.

---

## 4. Where `7/40` comes from

The code uses `k_F = 1.70448/r_s`. The exact prefactor is `(9π/4)^{1/3} = 1.91916`. The density is not reduced to match, so the reduced response carries a factor `(1.91916/1.70448)^3 = 1/0.700554`.

| Check, no coupling | Result |
|--------------------|--------|
| Electron f-sum / `q̄²`, normalized with C's constant | 0.999209 for all `q̄` and all four states |
| `0.7 / 0.700554` | 0.999209 |

So the exact constant for variant C would be **0.700554**, and `7/10` is that value rounded, 0.08% low. The same holds for `7/40` against 0.175139 in production.

**Consequence:** the constant also hides the `k_F` prefactor. If that prefactor were corrected later, the calibration would become 1. The prefactor is locked and was not changed here.

---

## 5. Causality checks

| Check on the electron response | A | B and C |
|--------------------------------|---|---------|
| f-sum with coupling / without, `q̄=0.1` | 0.2500 | 0.999998 |
| Same, `q̄=1` | 0.1331 | 1.00000000 |
| Same, `q̄=2` | 0.7515 | 1.00000000 |
| Same, `q̄=8` | 0.99991 | 1.00000000 |
| Static KK, integral / expected, `q̄=0.1` | 0.716 | 0.99999999 |
| Same, `q̄=2` | 2.768 | 1.00000000 |
| Same, `q̄=8` | 3.9995 | 1.00000000 |

- Both checks should give 1. Neither uses `7/40`.
- Four states were run: `r_s=2` at 10000 K and 100000 K, `r_s=5` at 10000 K, and `r_s=1` at 10000 K. In B and C every ratio is within `2.3e-6` of 1. The largest deviations occur where an undamped plasmon is added by its weight.
- The ion f-sum and the two-component Zeta f-sum, run at the first state, behave the same way.

---

## 6. Plasmon and PolyLog roots

Scalar extractor, at `q̄` = 0.1, 0.2, 0.35, 0.5, 1 and `Γ` = 1, 10, 30, 100, so 20 points per path.

| Path | Root, A against B and C | Damping `Im ε` |
|------|-------------------------|----------------|
| RPA | Unchanged at all 20 | Four times smaller |
| Zeta | Unchanged at all 20 | Four times smaller |
| PolyLog | See below | Changes |

PolyLog finds a root at 7 points in A and 7 in B and C, but not the same ones:

| `q̄`, `Γ` | A | B and C |
|-----------|---|---------|
| 0.2, 100 | 0.73999 | 0.73999 |
| 0.35, 10 | 1.26996 | 1.26996 |
| 0.35, 100 | none | **0.77387** |
| 0.5, 10 | 1.87050 | **none** |
| 0.5, 30 | 1.72724 | 1.72724 |
| 0.5, 100 | 1.30030 | **1.06806** |
| 1, 30 | 3.40209 | **3.32341** |
| 1, 100 | 2.80995 | **2.04828** |

Roots with almost no damping stay. The others move, appear, or vanish.

---

## 7. SCR `⟨m²⟩`

| Quantity | A | B and C |
|----------|---|---------|
| Longitudinal `⟨m²⟩` at `λ=0` | `2.333699e-5` | `5.834247e-6` |
| `⟨m²⟩` at the solved `λ` | `1.983644e-5` | `4.959110e-6` |
| Solved `λ`, target 0.85 of the `λ=0` value | 1.675019 | 1.675019 |

- `⟨m²⟩` drops by exactly four. `λ` does not move because the target is relative.
- **A fixed target would behave differently.** Production's `1.98e-5` is above the new `λ=0` value, so the solver would return `λ=0`.
- The transverse path has its own `Im χ` model and does not change. The ratio of longitudinal to transverse fluctuations therefore drops by four.

---

## 8. Test suite

No limit was changed in any run.

| Run | Passed |
|-----|--------|
| A | 38 of 38 |
| B | 34 of 38 |
| C | 34 of 38 |
| C, with the old prefactor replaced in four tests | **37 of 38** |

The last run is a diagnostic in a separate copy. It shows which failures come only from the expected value.

| Failing test in B and C | Cause | With the new prefactor |
|-------------------------|-------|------------------------|
| `Stage0CardTest` | Expects production to be four times the partner | Passes |
| `T0LimitTest` | Expects `−π/q̄` at `τ=0` | Passes. The gap to the test's independent `T=0` form falls from 2.36 to `5.4e-5` |
| `Phase1KkShiftGammaAudit` | Compares `Im χ` with the frozen audit rung, bit for bit | Passes against a quarter of the frozen value |
| `SumRulesTest` | Applies the `1/4` itself, so it counts twice | f-sum passes at `3.0e-16`. **Perfect screening (66% against 20%) and compressibility (76% against 6%) still fail** |

The ladder log is byte-identical in A, B, and C, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`.

---

## 9. What a production change would need

| Decision | Options |
|----------|---------|
| `Im χ` | `−π/(4q̄)`, as in B and C |
| Calibration | `7/10`, which keeps the large-`q̄` values within 0.02% of today's, or 0.700554, which makes the limit exact |
| `SCR` copy of the calibration in `ScrLambda.hpp` | Used only for a mismatch check. It would need the same constant |
| Perfect screening and compressibility | New right-hand sides, or replacement by the static KK check of §5 |
| Frozen audit rung | Stays at the old prefactor. The drift guard would compare against a quarter of it |
| `S(q)` at `q̄<=1` | A frequency grid that resolves narrow peaks. A separate change |

---

## 10. Guards

| Item | Value |
|------|-------|
| Repository code, tests, CMake | Unchanged. All builds are outside the repository |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Comparison driver sha256 | `c367695b9871b5ff2a9d1139044c87d38ef704fd49c2e890ba30b7458a68b096`. Not committed |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 11. Fact / Inference / Proposal

**Fact.** With `Im χ` divided by four, the f-sum and static KK checks hold at all four states. With `7/40` unchanged, `S_ee` tends to 0.25; with `7/10`, to 0.999. RPA and Zeta roots do not move, and five of the PolyLog points do. Both changed variants pass 34 of 38 tests.

**Inference.** Production `S(q)` below `q̄` of about 4 is distorted by over-strong screening, not only by its scale. The perfect-screening check probably passes today by coincidence: its right-hand side appears to lack a factor `1/n`, and its `χ` is not multiplied by the density of states before it meets the potential.

**Proposal.** Adopt variant C's kernel with 0.700554 rather than `7/10`, in one production commit with the test changes of §8. Replace the two failing sum rules with the static KK check instead of refitting them. Treat the frequency grid as the next, separate step, and regenerate `S(q)` figures only after it.

---

## 12. Non-claims

- Does not change production `Im χ`, `7/40`, the `k_F` prefactor, or any test.
- Does not approve a variant, a constant, or a figure regeneration.
- The variant with 0.700554 was not built. Its `S(q)` follows from C by a constant factor.
- Covers four states. PolyLog, SCR, and Zeta were checked at one state only.
- Does not lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
