# `k_F`, `Im χ`, and `v`: joint prototype outside production

**Status:** `Q_MU_KF_IM_RE_PROTOTYPE_NOTE`. Prototype comparison only. **No repository code is changed, nothing is adopted, and no figure regeneration is approved.** The rulings on the `k_F` prefactor, `Im χ`, `v`, and the `S(q)` normalization are all `PENDING_USER_RULING`. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`kf_lock_consistency_audit_note.md`](kf_lock_consistency_audit_note.md) · [`im_re_factor_of_four_prototype_note.md`](im_re_factor_of_four_prototype_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `4d20765f3b4ff948439fdd524210a342056071ec`

---

## 1. Result

- **With three corrections and no fitted constant, the response matches independent theory.** The corrections are `k_F = 1.91916/r_s`, `Im χ` prefactor `−π/(4q̄)`, and `v` divided by `k_F²`. The normalization is then `3/(2π)` alone.
- **The missing `k_F²` in `v` is confirmed.** Without it the plasmon frequency is wrong by a factor that depends on `r_s`: 1.90 at `r_s=1`, 0.96 at `r_s=2`, 0.39 at `r_s=5`. With it, all three agree with theory to `1.2e-4`.
- **The suite passes 32 of 38.** Five failures encode old values. The sixth, `SumRulesTest`, also has two checks whose right-hand sides or units are wrong.
- **Three further problems were found. The corrections do not fix them:**
  1. `S(q)` integrates positive frequencies only, so it is up to a factor of 2 low at small `q̄`.
  2. `S_ei` is low by `√(m_i/m_e) = 42.85`.
  3. The plasmon extractor returns the lowest zero of `Re ε`, which is strongly damped and is not the plasmon.

---

## 2. Variants

Full copies of the source outside the repository, built with `BUILD_PHASE1=ON`.

| Variant | `k_F r_s` | `Im χ` prefactor | `v` on the density-of-states path | `S` factor beyond `3/(2π)` |
|---------|-----------|------------------|-----------------------------------|----------------------------|
| A. Production | 1.70448 | `−π/q̄` | `4π/(q̄²+0.01²)` | `7/40` |
| P1 | 1.91916 | `−π/(4q̄)` | As in A | None |
| P2 | 1.91916 | `−π/(4q̄)` | `4π/[k_F²(q̄²+0.01²)]` | None |

- All comparisons use the same absolute `q`, given as `Q = q/k_F` with the correct `k_F`.
- "Resolved" integrals follow narrow peaks, as in the earlier prototype. "Two-sided" also includes negative frequencies.

---

## 3. Units of `v` and `D`

`D = 3n/(2E_F)` is in atomic units: states per hartree per volume. For `Dv` to be dimensionless, `v` must be `4π/q²` with `q` in atomic units, and `q = k_F q̄`.

| Path | What it multiplies | Correct `v` | Code |
|------|--------------------|-------------|------|
| `StructureFactor.cpp`: `ε`, RPA, Zeta matrix, `S` | `D·χ̃` | `4π/(k_F² q̄²)` | `4π/q̄²` |
| Plasmon extractor and scalar pathways | `χ̃`, no `D` | `D·4π/(k_F² q̄²) = 4/(π k_F q̄²)` | `4π/q̄²` |
| `test_sum_rules.cpp`, `test_plasmon_pole_extractor.cpp` | `χ̃`, no `D` | As above | `4π/q̄²` |

- **One shared function cannot serve both paths.** The two need different factors.
- On the second path the code's `v` carries no `r_s` at all, so its coupling is the same at every density.
- The archived legacy code points the same way. `Potential.cpp` states that `q` is in `a_0^-1`, and `get_chiRPA` passes the absolute `q`. Its `get_dielectric` passes the reduced one, so the inconsistency may be old.

---

## 4. Checks against theory

### 4.1 Plasmon frequency

Highest zero of `Re ε` on the density-of-states path, in hartree, at `Q=0.1`, 10000 K. Theory is `ω_p² = 4πn(1 + m_e/m_i)` with the softening and the leading `q²` term.

| `r_s` | Theory | A | P1 | P2 |
|-------|--------|---|----|----|
| 1 | 1.7474 | 3.5260 | 3.3208 | **1.7476** |
| 2 | 0.6137 | 0.6254 | 0.5893 | **0.6138** |
| 5 | 0.1548 | 0.0645 | 0.0609 | **0.1549** |

**A looks right at `r_s=2` only by coincidence,** because `k_F²` is close to 1 there.

### 4.2 High-temperature limit

`r_s=2`, `10^7` K, two-sided. The reference is the two-component Debye–Hückel form, which tests `k_F`, `D`, `v`, `Im χ`, and the normalization together.

| `Q` | `S_ee` theory | A | P1 | P2 | `S_ei` theory | P2 |
|-----|---------------|---|----|----|---------------|----|
| 0.03 | 0.5187 | 0.2070 | 0.5201 | **0.5186** | 0.4813 | **0.4812** |
| 0.1 | 0.6410 | 0.2531 | 0.6493 | **0.6408** | 0.3590 | **0.3589** |
| 0.2 | 0.8046 | 0.5911 | 0.8141 | **0.8044** | 0.1954 | **0.1953** |
| 0.4 | 0.9308 | 0.9008 | 0.9352 | **0.9304** | 0.0692 | **0.0692** |

### 4.3 Causality and free electrons

Five states: `r_s=2` at `10^4`, `10^5`, and `10^7` K, and `r_s=1` and 5 at `10^4` K.

| Check | A | P1 and P2 |
|-------|---|-----------|
| f-sum with / without coupling, farthest from 1 | 0.090 | within `2.8e-6` |
| Static KK, integral / expected, farthest from 1 | 4.000 | within `3.8e-7` |
| Absolute free f-sum / `q²/2` | 0.999209, by way of `7/40` | 1.000000 |
| Free two-sided `S_ee` at `Q=1`, `r_s=2`, `10^4` K. Exact 0.69040 | 0.68985 | 0.69040 |

The free `S(q)` reference was computed separately from Fermi occupations, without any response function.

---

## 5. Static `S_ee(q)` at 10000 K

Resolved, two-sided.

| `Q` | `r_s=1` A | `r_s=1` P2 | `r_s=2` A | `r_s=2` P1 | `r_s=2` P2 | `r_s=5` A | `r_s=5` P2 |
|-----|-----------|------------|-----------|------------|------------|-----------|------------|
| 0.1 | 0.0076 | 0.0353 | 0.0183 | 0.1001 | 0.0999 | 0.0929 | 0.3500 |
| 0.5 | 0.0360 | 0.2298 | 0.0523 | 0.2445 | 0.2403 | 0.1198 | 0.4148 |
| 1 | 0.0433 | 0.5769 | 0.0980 | 0.5480 | 0.5404 | 0.4109 | 0.5793 |
| 2 | 0.5536 | 0.9707 | 0.8036 | 0.9504 | 0.9467 | 0.9339 | 0.8875 |
| 4 | 0.9806 | 0.9982 | 0.9927 | 0.9968 | 0.9965 | 0.9974 | 0.9914 |
| 8 | 0.9986 | 0.9999 | 0.9989 | 0.9998 | 0.9998 | 0.9991 | 0.9995 |

- **All variants look alike at `Q≥4`.** The normalization at large `q̄` cannot reveal these errors.
- At `Q=1`, production is too low by a factor of 13 at `r_s=1`, 5.5 at `r_s=2`, and 1.4 at `r_s=5`.
- At small `q̄`, P2 gives `S_ee ≈ S_ii ≈ S_ei`, as charge neutrality requires.

---

## 6. Problems the corrections do not fix

### 6.1 Positive frequencies only

`integrate_static_structure_factor` starts at `ω̄=0.01`. The negative-frequency part has weight `e^{−ω/T}` and is missing.

| P2, `S_ee` | Engine grid | Resolved, `ω>0` | Two-sided |
|------------|-------------|-----------------|-----------|
| `r_s=2`, `10^4` K, `Q=0.1` | 0.00002 | 0.0546 | 0.0999 |
| `r_s=2`, `10^4` K, `Q=1` | 0.509 | 0.521 | 0.540 |
| `r_s=5`, `10^4` K, `Q=1` | 0.456 | 0.475 | 0.579 |
| `r_s=2`, `10^7` K, `Q=0.4` | 0.478 | 0.478 | 0.930 |

For ions the loss is larger, because their frequencies are far below the temperature. The engine gives `S_ii = 0.468` at `Q=8` where the two-sided value is 0.856.

### 6.2 `S_ei`

The code divides `χ_ei` by `√(D_e D_i)` but applies the electron factor `3/(2π)`. The product should carry `√(D_i/D_e) = 42.85`. The `S_ei` values above include it, and only then match theory and neutrality.

### 6.3 Plasmon extractor

It scans upward and stops at the first zero of `Re ε`. `r_s=2`, `Q=0.1`, in hartree; theory 0.6137:

| | Root returned | `Im ε` there | Highest zero |
|---|---------------|--------------|--------------|
| A | 0.0754 | 5635 | 1.7705 |
| P2 kernel, code `v` | 0.0754 | 1583 | 1.8766 |
| P2 kernel, correct `v` | 0.0756 | 167 | **0.6138** |

The returned root lies inside the electron–hole continuum in every case. **Exported RPA and Zeta dispersion curves therefore do not show the plasmon at small `q̄`.** The true root is present once `v` is right, but the search does not reach it.

---

## 7. Scalar roots and SCR

Roots found at 20 points: `q̄` = 0.1, 0.2, 0.35, 0.5, 1 and `Γ` = 1, 10, 30, 100, at `r_s=2`.

| Path | A | P2 kernel, code `v` | P2 kernel, correct `v` |
|------|---|---------------------|------------------------|
| RPA | 20 | 20 | 16. None at `q̄=1` |
| Zeta | 20 | 20 | 18 |
| PolyLog | 7 | 12 | 15 |

- All roots move, because `τ` and `γ` change with `k_F`. Example, RPA at `q̄=0.5`: 0.8844, 0.7796, 0.8316 in units of each variant's own `E_F`.
- PolyLog is the most sensitive. Its results should not be used before `v` is ruled on.
- **SCR:** longitudinal `⟨m²⟩` goes from `2.333699e-5` to `5.834247e-6`, exactly a quarter. `λ=1.675019` is unchanged. This comes from `Im χ` alone, since the spin path uses neither the `k_F` literal nor `v`.

---

## 8. Test suite

No limit was changed.

| Run | Passed |
|-----|--------|
| A | 38 of 38 |
| P1 | 32 of 38 |
| P2 | 32 of 38 |
| P2, with the `Im χ` prefactor updated in four tests | 35 of 38 |

| Failing test | Cause |
|--------------|-------|
| `Stage0CardTest`, `T0LimitTest`, `Phase1KkShiftGammaAudit` | Old `Im χ` prefactor. Pass once updated |
| `FermiDiracTest` | Requires `γ > 1` at `τ=1e-4`. **Predicted, and confirmed** |
| `Stage2LongitudinalTest` | Requires the two `k_F` values to differ. **Predicted, and confirmed** |
| `SumRulesTest` | f-sum passes at `2.3e-15` once updated. Perfect screening (90% against 20%) and compressibility (88% against 6%) fail |

**P1 and P2 give the same test results.** No test detects the missing `k_F²`.

On `SumRulesTest`:

- It builds its own `ε` from `χ̃` without `D` and with the code's `v` (§3), so its screening is wrong in every variant.
- The perfect-screening right-hand side `q²/(8π)` lacks a factor `1/n`.
- Its printed absolute f-sum now gives 1.84159. The exact value is `q²/2 = 1.84158`, while the printed right-hand side is 1.77575. That side is wrong, not the integral.

The ladder log is byte-identical in P1 and P2, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`.

---

## 9. Guards

| Item | Value |
|------|-------|
| Repository code, tests, CMake | Unchanged. All builds are outside the repository |
| `0.700554` as a calibration constant | Not used |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold=0` / `mono_exception_open` | Untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Comparison driver sha256 | `ab65cd88f162dfc4898911cce7f53461795a7b59af534be342edf9533e039647`. Not committed |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 10. Fact / Inference / Proposal

**Fact.** With all three corrections and no fitted factor, the plasmon frequency at three densities, the Debye–Hückel limit, the free `S(q)`, the f-sum, and static KK all agree with theory. Leaving out the `k_F²` breaks the first two. Production fails every coupled check.

**Inference.** Production `ε`, RPA spectra, loss functions, dispersion curves, and `S(q)` below `Q` of about 4 are not reliable. Existing figures of these quantities most likely need to be replaced. Bare `Re χ`, the ladder records, and the `T_min` audits do not depend on `k_F` or `v` and are not affected.

**Proposal.** Rule on the changes in this order, with one commit each:

1. `k_F`, `Im χ`, `v` on both paths, and removal of `7/40`, together. Any subset leaves a mismatched state.
2. Replace the two failing sum rules with static KK and the plasmon frequency at two or more `r_s`, so that the suite can detect a wrong `v`.
3. Two-sided `S(q)`, the `S_ei` factor, and a grid that resolves narrow peaks.
4. An extractor that selects the weakly damped root.

Regenerate figures only after all four.

---

## 11. Non-claims

- Does not change any repository code, constant, or test, and does not approve any of the four steps.
- The correct `v` for the extractor and scalar paths was applied in the driver, not in a build of those paths.
- Zeta and PolyLog have no independent theory reference here. Only their roots were compared.
- Agreement with RPA-level theory is not a claim about real materials.
- Does not lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
