# PolyLog 9-sample error decomposition

**Status:** `Q_MU_POLYLOG_9SAMPLE_ERROR_DECOMPOSITION_NOTE`. **Documentation only.** Records the already-completed read-only PolyLog 9-sample error decomposition. No code, test, data, figure, quadrature, or tolerance draft is changed. Prior notes stay unedited. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`. FP256 stays NO-GO. This note does **not** lift HOLD, does **not** set `T_min`, and does **not** authorize FP256. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`q_mu_scoping_audit_note.md`](q_mu_scoping_audit_note.md) · [`gamma_sweep_polylog_line_audit_note.md`](gamma_sweep_polylog_line_audit_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-26<br>
**Baseline HEAD (parent / pre-commit):** `f12e418d794971190e1fa8bc44f347350b0ba6e5`

---

## 1. Result

- **Almost every cited line was re-read at this HEAD and matches the file.** Two findings-source ranges do not match. Observed lines are recorded in §2.4. The three PolyLog files are unchanged between parent `3742476e3969b23bafc92529054609c6f66519c6` and HEAD `f12e418d794971190e1fa8bc44f347350b0ba6e5`.
- **Eight samples take the Mellin path. Sample 5 takes the series path.** None of the nine is `z=1`.
- **Archived maxima remain `max_abs=1.899699e-07` and `max_rel=9.140814e-08`.** Per-sample shares are unmeasured, because per-sample prints were not retained.
- **Archived mpmath comparison covers samples 1–4 only**, with abs error `≤1e-11` in `simulator/tests/test_complex_polylogarithm.cpp` 110–119. Samples 5–9 are unverified at that standard.
- **This note does not lift HOLD, does not set `T_min`, does not set `allow_promote=1`, and does not authorize FP256.** The out-of-repository check in §6 was not run.

---

## 2. Exact symbol and line inventory

Citations below are HEAD `f12e418d794971190e1fa8bc44f347350b0ba6e5` line numbers, re-read for this note.

### 2.1 `simulator/src/core/ComplexPolylogarithm.hpp`

| Symbol | Lines | Role verified |
|--------|------:|---------------|
| `PolylogPolicy` | 26–39 | `max_series_terms=4000`, `tolerance=1e-12`, `series_radius=0.75`, `sinc_N=512`, `sinc_h=0.025`, `pole_guard=1e-14`, `mellin_convergence=1e-6` |
| `evaluate_complex_polylog` | 46–49 | real `s>0`, complex `z`. Comment at 41–45. Template overload 61–73 is not on the 9-sample loop |
| `evaluate_polylog_reference` | 56–58 | independent z=1 expansion. Contract comment 51–55: refuses `|ln z|>5`, the cut, and `s` within `1e-6` of a positive integer. Header independence sentence at 53 |

### 2.2 `simulator/src/core/ComplexPolylogarithm.cpp`

| Symbol | Lines | Role verified |
|--------|------:|---------------|
| `is_finite_complex` | 22–25 | helper used by series, Mellin, and reference |
| `polylog_series` | 28–62 | `Li_s(z)=Σ z^n/n^s`; early stop on term size at 49–58; geometric remainder guard at 51–55; exhaustion empty at 61 |
| `mellin_integrand_complex` | 67–110 | `e^{u s}/(e^{e^u}−z)` on `u=x+iδ`; zeros `Re u>6.5` at 73–75; `pole_guard` at 87–88 and 101–102 |
| `mellin_trapezoid` | 114–154 | trapezoid on `Im u=δ`, `k=−N…N`, plus left-tail restoration. `U=N h` at 126. Left-tail comment at 112–113. Tail add at 146–148. `z * integral / Γ(s)` at 149. `pole_guard` on `1−z` at 143–145 |
| `polylog_sinc_mellin` | 160–198 | cut refusal at 164–166; `δ=∓0.30` at 180–183; coarse `h` and fine `h/2` at 185–189; guard at 193–196; returns the fine sum at 197 |
| `zeta_real` | 201–231 | helper used only by `evaluate_polylog_reference`. Functional-equation step 202–206. Euler–Maclaurin 208–229 |
| `evaluate_polylog_reference` | 235–259 | z=1 series `Li_s(z)=Γ(1−s)(−ln z)^{s−1}+Σ_k ζ(s−k)(ln z)^k/k!`. Domain refuse 237–240. Integer-`s` refuse 241–243. Radius refuse 244–248. Truncation `k=0…150` at 251–254 |
| `evaluate_complex_polylog` | 261–302 | dispatch: z=1 → ζ at 277–285; `|z|<1` → series at 290–297; else Mellin at 301 |

`evaluate_complex_polylog` at z=1 calls `riemann_zeta_borwein` (`simulator/src/core/ComplexPolylogarithm.cpp` 281–285; `simulator/src/core/RiemannZetaBorwein.hpp` 29–30). None of the 9 samples is z=1, so Borwein is not on this comparison path.

Dispatch facts used for classification:

- `|z|<1` tries `polylog_series` first (290–297). On success that value is returned.
- `|z|≥1`, and a failed series with `|z|≥series_radius`, go to `polylog_sinc_mellin` (299–301).
- Real `z` on the cut `[1,∞)` is refused in `polylog_sinc_mellin` (164–166) and in `evaluate_polylog_reference` (238).

### 2.3 `simulator/tests/test_polylog_precision.cpp`

| Symbol | Lines | Role verified |
|--------|------:|---------------|
| `Sample` / `samples[]` | 28–47 | the 9 `(s,z)` pairs. Array body 37–47. Sample literals 38–46 |
| comparison loop | 54–66 | abs/rel vs `evaluate_polylog_reference`; prints per-sample abs/rel at 64; asserts `rel<1e-6` at 65 |
| `Im Li_2(0.5)` check | 68–73 | abs against 0. Not one of the 9-sample maxima |
| complex Im check | 76–81 | `(s,z)=(2.4577, 0.9−0.8i)`, same point as sample 4 |
| `evaluate_lindhard` call | 84–88 | four-argument. Unchanged |
| recorded maxima print | 104–105 | `compared`, `max_abs`, `max_rel` |

### 2.4 Citation re-read against HEAD

Findings-source ranges were re-read at HEAD `f12e418d794971190e1fa8bc44f347350b0ba6e5`. The inventory in §§2.1–2.3 uses the observed HEAD lines.

| Findings-source citation | Observed HEAD line | Note |
|--------------------------|--------------------|------|
| `simulator/tests/test_polylog_precision.cpp` 53–64 “computes” abs/rel | line 53 is blank. The loop that computes abs/rel is 54–64. The pass gate is 65. The loop closes at 66 | recorded here. Other citations in that test file match |
| `zeta_real` still evaluates through the `x−1` denominator at line 212 | line 212 is the closing brace of the Euler–Maclaurin partial-sum loop. The `(x - 1.0)` denominator is line 213 | recorded here. `zeta_real` span 201–231 still matches |

No other cited line in the three inventory files, in `simulator/src/core/RiemannZetaBorwein.hpp` 29–30, or in `simulator/tests/test_complex_polylogarithm.cpp` 110–119 differed from the file.

---

## 3. The 9-sample path and region table

All `s` values are real and positive. None lies within `1e-6` of a positive integer, so `evaluate_polylog_reference` does not refuse them on the integer-`s` rule (`simulator/src/core/ComplexPolylogarithm.cpp` 241–243). All `|ln z|` values below are `<5`, so none is refused by the `|ln z|>5` rule (245–248). `|z|`, `|ln z|`, and `|1−z|` are ordinary principal-branch arithmetic on the listed literals, not evaluator outputs. This note did not re-run the evaluator.

| # | `s` | `z` (test lines) | `|z|` | `|ln z|` | `|1−z|` | Path at HEAD | Branch / region |
|---|-----|------------------|------:|---------:|--------:|--------------|-----------------|
| 1 | 0.058 | `{-3.0, 0.5}` (38) | 3.04138126514911 | 3.177492128992394 | 4.031128874149275 | Mellin, `polylog_sinc_mellin` 301; `δ=−0.30` because `Im z>0` (181–182) | `|z|≥1`, complex, off the real cut |
| 2 | 0.754 | `{4.0, 0.01}` (39) | 4.000012499980468 | 1.38629974030482 | 3.00001666662037 | Mellin; `δ=−0.30` | `|z|≥1`, near cut (`Re z>1`, `|Im z|=0.01`) |
| 3 | 1.5336 | `{6.0, 0.02}` (40) | 6.000033333240741 | 1.791768125332075 | 5.000039999840001 | Mellin; `δ=−0.30` | `|z|≥1`, near cut (`|Im z|=0.02`) |
| 4 | 2.4577 | `{0.9, -0.8}` (41) | 1.20415945787923 | 0.7500159734223037 | 0.806225774829855 | Mellin; `δ=+0.30` because `Im z<0` | `|z|≥1`, complex, off the real cut. Same point is reused for the extra Im check at test lines 76–81 |
| 5 | 0.5 | `{0.5, 0.0}` (42) | 0.5 | 0.6931471805599453 | 0.5 | series, `polylog_series` 290–292 | `|z|<series_radius`, real, interior disk. Mellin is not taken if the series returns |
| 6 | 1.5336 | `{1.2, 0.05}` (43) | 1.201041214946431 | 0.1878623504382664 | 0.206155281280883 | Mellin; `δ=−0.30` | `|z|≥1`, moderately off the cut (`|Im z|=0.05`). Closest of the nine to `|z|=1` from outside, and closest to z=1 |
| 7 | 0.058 | `{2.0, 0.01}` (44) | 2.000024999843752 | 0.6931777132313891 | 1.000049998750062 | Mellin; `δ=−0.30` | `|z|≥1`, near cut (`|Im z|=0.01`). Small `s` |
| 8 | 0.754 | `{4.0, -0.01}` (45) | 4.000012499980468 | 1.38629974030482 | 3.00001666662037 | Mellin; `δ=+0.30` | `|z|≥1`, near cut, opposite side of sample 2 |
| 9 | 1.2 | `{-1.5, 0.25}` (46) | 1.520690632574555 | 3.005813983130107 | 2.512468905280222 | Mellin; `δ=−0.30` | `|z|≥1`, complex, off the real cut |

No sample has `|z|=1`. No sample has `0.75≤|z|<1`, so the series-then-Mellin fallback at lines 293–297 is not exercised by this set. No Mellin sample has `Im z=0`, so the real-axis `δ=0` branch at lines 180–183 is not exercised by this set.

---

## 4. Archived mpmath scope, maxima, and unmeasured per-sample shares

### 4.1 Archived mpmath scope

`simulator/tests/test_complex_polylogarithm.cpp` 103–119 compares `evaluate_polylog_reference` to 30-digit mpmath values. The four cases at 110–114 are samples 1–4 of the 9-sample set. The loop at 116–119 asserts abs error `≤1e-11`. Samples 5–9 have no archived mpmath comparison. A `1e-11` reference residual on samples 1–4 is two to four orders below `9.140814e-08`, so on those four points a `9e-08` evaluator-versus-reference gap cannot be blamed on a reference error of the archived `1e-11` size, if that archived check still holds. Whether the recorded maximum sits on one of those four points is unmeasured.

This documentation note did not re-run that test.

### 4.2 Archived maxima

The recorded `PolyLogPrecisionTest` maxima, taken at parent `3742476e3969b23bafc92529054609c6f66519c6` after `fix(polylog): add high-precision Mellin path with cut shift`, and still attached to the unchanged HEAD sources, are:

- `compared=9`
- `max_abs=1.899699e-07`
- `max_rel=9.140814e-08`

`simulator/tests/test_polylog_precision.cpp` 54–64 computes, for each sample,

```
abs_err = |value − reference|
rel_err = abs_err / max(|reference|, 1e-300)
```

and prints `Li_s sample abs=… rel=…` at line 64. The archived record keeps only the maxima. Per-sample abs and rel were not retained in that record, were not found in the repository, and were not recomputed here. Which of the 9 samples attains either maximum is therefore unmeasured. Per-sample shares are unmeasured.

`max_abs / max_rel = 2.078260207460736` is an arithmetic identity on the two recorded maxima. It equals `|reference|` only if both maxima occur on the same sample. That coincidence is unmeasured. The four mpmath anchors in `simulator/tests/test_complex_polylogarithm.cpp` 110–114 have `|Li|` about 0.79, 2.84, 4.83, and 1.36, none equal to 2.078; samples 5–9 have no archived `|Li|`.

The same test also records, outside the 9-sample maxima: `Im Li_2(0.5)` abs `0` (lines 68–73) and complex Im abs `4.440892e-16` at `(s,z)=(2.4577, 0.9−0.8i)` (lines 76–81). Those two checks do not identify the 9-sample worst row.

The pass gate is `rel_err < 1.0e-6` (line 65), the same order as `PolylogPolicy::mellin_convergence`. A passing run only certifies that every sample is inside that gate.

The recorded maxima compare `evaluate_complex_polylog` with `evaluate_polylog_reference`, not with mpmath.

### 4.3 Assumptions and limitations of `evaluate_polylog_reference`

Declared contract, `simulator/src/core/ComplexPolylogarithm.hpp` 51–55: expansion about z=1,

`Li_s(z) = Γ(1−s) (−ln z)^{s−1} + Σ_k ζ(s−k) (ln z)^k / k!`.

Implemented limitations, `simulator/src/core/ComplexPolylogarithm.cpp` 235–259:

1. Domain refuse: non-finite `s` or `z`, `s≤0`, `z=0`, or the real cut `Im z=0` and `Re z≥1` (237–240).
2. Integer-`s` refuse: `s` within `1e-6` of a positive integer, where two terms diverge and cancel (241–243). None of the 9 samples hits this.
3. Radius refuse: `|ln z|>5` (245–248). All 9 samples are inside. The next singularity of this expansion in the `ln z` plane is at `|ln z|=2π≈6.283`, so `|ln z|=5` is inside the disk but not deep inside it. Samples 1 and 9 have `|ln z|≈3.18` and `3.01`.
4. Principal `std::log(z)` and `std::pow(−log_z, s−1)` (245, 249). Branch choice is the C++ principal branch.
5. `std::tgamma(1.0−s)` (249). For the 9 samples, `1−s` is not a non-positive integer.
6. Fixed truncation: `k=0…150` inclusive (251–254). There is no remainder test and no early stop on this sum.
7. `ζ(s−k)` comes from `zeta_real` (201–231): for negative argument, one functional-equation step (202–206); for non-negative argument, Euler–Maclaurin with cutoff `12.0` and Bernoulli terms through `B_12` (208–229). `zeta_real` has no residual check. Near `s−k=1` it is not used on these samples because integer `s` is already refused; `zeta_real` still evaluates through the `x−1` denominator at line 213.
8. Independence claim: the header says the reference shares no code with `evaluate_complex_polylog` (hpp 53). The reference does not call `polylog_series`, `mellin_trapezoid`, or `polylog_sinc_mellin`. Both paths use `std::` complex arithmetic in binary64.

---

## 5. Source-attribution matrix

The recorded quantity is `|evaluate_complex_polylog − evaluate_polylog_reference|`, maximized in relative form over 9 samples. The completed read-only audit did not recompute that difference and did not split it. This note does not recompute it either. Each cell is a source-plausible class, not a measured share.

### 5.1 Required contributors

| Contributor | Class | Why the class is assigned | Measured share of `9.140814e-08` |
|-------------|-------|---------------------------|----------------------------------|
| Trapezoid `h=0.025` / `h/2=0.0125`, `N=512` / `1024` | discretization | Fine mesh is the returned Mellin value (197). Guard only requires `h` vs `h/2` agreement at `1e-6` (193–196). Residual vs the independent reference can sit near `1e-8` and still pass. | unmeasured |
| Fixed contour `δ=∓0.30` | discretization | Contour placement is a constant, not adapted to `|Im z|` (180–183). Near-cut samples 2, 3, 7, 8 are the most exposed. | unmeasured |
| `h` vs `h/2` pass gate at `1e-6` | discretization (allowance, not a cause) | Gate does not set the residual; it only refuses larger internal disagreement. `mellin_convergence=1e-6` at hpp 38. | unmeasured; not a generated error by itself |
| Left-tail `e^{e^u}→1` restoration at `U=12.8` | truncation | Coded `U=N h=12.8` at cpp 126. Omitted next term scales as `e^{−U(s+1)}`. Source-plausible at `1e-8`–`1e-7` for small-`s` samples 7 and 1; negligible for `s≥0.754` on this set. | unmeasured |
| `evaluate_polylog_reference` vs true `Li_s` | reference | Archived mpmath check `≤1e-11` on samples 1–4 only (`simulator/tests/test_complex_polylogarithm.cpp` 110–119). Samples 5–9 unchecked at that standard in the archived record. `k≤150` and `zeta_real` have no remainder test. | unmeasured on 5–9; source-plausible `≪9e-08` on 1–4 if the archived `1e-11` check still holds |

### 5.2 Other mapped contributors

| Contributor | Class | Why the class is assigned | Measured share of `9.140814e-08` |
|-------------|-------|---------------------------|----------------------------------|
| Series early stop and remainder proxy | truncation | Sample 5 only, if series returns. Source remainder scale ~`1e-12`. Stop uses `tolerance=1e-12` at cpp 49; remainder reject threshold is `8×` that relative scale (54). | unmeasured; source-plausible negligible |
| Right limit / `Re u>6.5` zeroing | truncation | Double-exponential decay. Coarse and fine both have `U=12.8>6.5`. | unmeasured; source-plausible negligible |
| `|z|=1` series/Mellin switch | truncation / boundary | Not exercised by the 9 samples. | unmeasured |
| Which sample attains `max_rel` or `max_abs` | unmeasured | Per-sample prints were not archived. | unmeasured |
| Binary64 accumulation on 2049 Mellin nodes, `tgamma`, `exp`, `log` | unmeasured (FP) | No FP128/FP256 comparison was run. | unmeasured |
| Combined recorded maximum `9.140814e-08` / `1.899699e-07` | unmeasured split | Source audit maps possible contributors. It does not assign percentages. | no measured split |

### 5.3 Mesh, guard, `δ`, and left-tail facts used above

`mellin_trapezoid` (`simulator/src/core/ComplexPolylogarithm.cpp` 114–154):

- `U = N h` (126). Default coarse: `N=512`, `h=0.025`, `U=12.8`. Fine: `N=1024`, `h=0.0125`, `U=12.8`. The half-range product is the same on both rungs.
- End weights `1/2` on `u=±U+iδ` (127–132). Interior nodes `k=−N+1…N−1` (133–140). No adaptive node insertion and no early stop inside this loop.
- Integral `h * acc` (141), then left-tail add (146–148), then `z * integral / Γ(s)` (149).
- Fine mesh has 2049 nodes. Binary64 accumulation of that many terms is an unmeasured rounding contribution, expected well below `1e-8` unless cancellation is severe.

`polylog_sinc_mellin` always evaluates both meshes (185–189) and returns the fine value (197). There is no further halving, no `h` floor, and no “accept the last good coarse sum” path. If either mesh returns empty, or if the guard fails, the function returns empty (190–196). A recorded numerical comparison means both meshes succeeded and the guard passed.

Guard, lines 193–196:

```
diff = |fine − coarse|
fail if diff > mellin_convergence * (1 + |fine|)
```

with `mellin_convergence=1e-6`. What this guard can and cannot do for a residual near `1e-8`:

- It is a pass/fail gate, not a residual target. Passing only certifies that `|fine−coarse|` is at most about `1e-6 (1+|fine|)`.
- It does not cap the returned fine value at `1e-7` or `1e-8`. The fine value is returned unchanged (197).
- It can allow a true discretization residual smaller than the gate and still larger than `1e-8` to be reported as success. A recorded `9.140814e-08` vs the independent reference is compatible with that allowance.
- Consecutive `h` vs `h/2` differences are an internal consistency check. They are not a measurement of `|evaluator − reference|`.

| Mechanism | Present? | Lines | Can it cap the 9-sample residual near `1e-7` to `1e-8`? |
|-----------|----------|------:|--------------------------------------------------------|
| Series early stop | yes, sample 5 only if the series returns | `polylog_series` 49–58 | Unlikely as the source of `9e-08`. A successful series is required to advertise a remainder near `1e-11`, not `1e-8`. Sample 5’s share of the recorded maximum is unmeasured. |
| Mellin early stop | no | 133–140 | Not a cap. |
| Step-halving floor | no further halving after one `h/2` | 185–197 | The algorithm cannot refine past `h=0.0125`. That is a method limit, not a coded floor that freezes a residual at `1e-8`. |
| Guard threshold `1e-6` | yes | 193–196 | Allows, does not impose, a residual in the `1e-8`–`1e-6` window. |
| Fixed `δ=∓0.30` | yes, whenever `|Im z|≥1e-15` | 180–183 | Plausible contour/discretization influence, especially near-cut samples 2, 3, 7, 8. This note did not vary `δ`. Source reading alone does not show that `|δ|=0.30` forces a residual of `1e-8`. |
| Right-node zeroing `Re u>6.5` | yes | `mellin_integrand_complex` 73–75 | Coarse and fine both have `U=12.8>6.5`, so nodes with `Re u>6.5` contribute 0. Magnitude past `u≈6.5` is double-exponentially small; source-plausible as negligible at `1e-8`. Unmeasured. |
| `pole_guard=1e-14` | yes | 87–88, 101–102, 143–145 | A hit returns empty and would fail the test asserts at `simulator/tests/test_polylog_precision.cpp` 57–58. The archived pass means the guard did not fire on these 9 points. |

Left-tail restoration, comment and code at cpp 112–113 and 142–148:

```
tail = exp((−U + i δ) s) / (s (1 − z))
integral += tail
```

This restores `∫_{−∞}^{−U} e^{u s} du / (1−z)` on the shifted contour, which is the leading left-tail term as `e^{e^u}→1`. It does not restore the next correction. With `u=−U=−12.8`, `e^u≈2.75e-6`, so `e^{e^u}` is close to 1 but not equal to 1.

Leading omitted correction, inference from the source formula, not a measured residual: after replacing `1/(e^{e^u}−z)` by `1/(1−z)`, the next term scales as

`e^{−U(s+1)} / ((s+1) |1−z|^2)`

in the integral, then multiplies by `|z|/|Γ(s)|` for `Li_s`. Because `U` is fixed at 12.8, this scale is largest at small `s`.

Order-of-magnitude scales on the Mellin samples, using only `U=12.8` and the `|z|`, `|1−z|` values in §3, and writing `z * integral_correction` before dividing by `|Γ(s)|`:

| # | `s` | `|z| * e^{−U(s+1)} / ((s+1)|1−z|^2)` | after `/|Γ(s)|`, qualitative |
|---|-----|--------------------------------------|------------------------------|
| 7 | 0.058 | ~2.5e-6 | `Γ(0.058)` is O(10), so Li-scale ~1e-7 |
| 1 | 0.058 | ~2.3e-7 | Li-scale ~1e-8 |
| 2, 8 | 0.754 | ~4.5e-11 | far below `1e-8` before `Γ` |
| 9 | 1.2 | ~6.5e-14 | negligible at `1e-8` |
| 6 | 1.5336 | ~9.2e-14 | negligible at `1e-8` |
| 3 | 1.5336 | ~7.8e-16 | negligible at `1e-8` |
| 4 | 2.4577 | ~3.2e-20 | negligible at `1e-8` |

These scales are analytic bookkeeping on the coded `U` and the sample literals. They are not C++ residuals. They identify samples 7 and 1 as the only 9-sample points where left-tail truncation is source-plausible at the `1e-8` to `1e-7` level. Whether either sample attains `max_abs` or `max_rel` is unmeasured.

The left-tail formula also assumes `s>0` so that `e^{u s}→0` as `u→−∞`. All 9 samples satisfy that.

Series remainder for sample 5 (`polylog_series` 37–61): for `|z|=0.5`, the proxy is `|term|`. A successful return therefore carries an un-added remainder of order `1e-12` relative, far below `9.140814e-08`. Classification for sample 5 series truncation: source-plausible as negligible for the recorded maximum, unless the recorded maximum is later shown to sit on sample 5 and the remainder proxy is wrong. Both of those are unmeasured.

`evaluate_polylog_reference` truncates at `k=150` with no remainder test (251–254). For `|ln z|≤3.18`, `(ln z)^k/k!` at `k=150` is far below binary64. Source-plausible as negligible. `zeta_real` Euler–Maclaurin residual is unmeasured except through the `1e-11` mpmath check on samples 1–4.

Primary source-plausible candidates for a residual near `1e-8`, in the absence of a new measurement: Mellin discretization (including fixed `δ`), left-tail truncation on the two `s=0.058` samples, and an unidentified worst sample. Reference error is source-plausible as subdominant on samples 1–4. Series truncation on sample 5 is source-plausible as subdominant. FP64 rounding remains unmeasured and is not promoted to a cause.

---

## 6. Out-of-repository non-mutating check outline and FP256 NO-GO gate

Do not run these steps from this note. They would need a compile. Compile only outside the repository tree. Do not write into `simulator/output/`. Do not edit tracked files. Do not change `PolylogPolicy` defaults in the checkout. This documentation commit did not run the check.

### 6.1 Minimal ephemeral check

Build one out-of-repo binary that links the HEAD objects of `simulator/src/core/ComplexPolylogarithm.cpp` without rewriting them. Feed it the same 9 `(s,z)` pairs as `simulator/tests/test_polylog_precision.cpp` 37–47.

Print, for each sample:

1. `evaluate_complex_polylog` value, `evaluate_polylog_reference` value, abs, rel. This recovers the missing per-sample table and identifies the worst row.
2. An independent high-precision `Li_s(z)` (mpmath or equivalent) at the same `(s,z)`, plus `|evaluator − Li_hp|` and `|reference − Li_hp|`. This separates evaluator error from reference error.
3. Mellin internal diagnostics on the eight Mellin samples: `|fine−coarse|`, and the same comparison against `Li_hp`. This tests whether the `1e-6` guard conceals a `1e-8` discretization residual.
4. One-at-a-time policy probes, still out of repo, without changing the checkout: `sinc_h` and `sinc_N` refined together so `U=N h` stays 12.8, then `U` increased at fixed `h`, then `|δ|` varied about 0.30. If the residual vs `Li_hp` drops under mesh or `U` refinement, the cause is discretization or left-tail truncation. If it is stable under those refinements and `|reference − Li_hp|` is the same size as the recorded gap, the cause is the reference. If it is stable under mesh, `U`, `δ`, and a tightened reference, FP64 is the remaining hypothesis.

Stop after that table. Do not patch `simulator/src/core/ComplexPolylogarithm.cpp` in the same step.

### 6.2 FP256 go/no-go gate

**NO-GO for FP256** if any of the following is true on the worst sample:

- `|reference − Li_hp|` is within a small factor of the recorded `~1e-7` abs / `~1e-8` rel gap.
- Refining `h`/`N` at fixed `U`, or increasing `U` at fixed `h`, reduces `|evaluator − Li_hp|` by a clear factor (for example below `1e-10` abs).
- Varying `δ` at fixed mesh reduces the residual by a clear factor.
- Sample 5 is the worst row and its series residual vs `Li_hp` tracks the series remainder scale rather than an FP64 floor.

**GO to consider FP256** only if all of the following hold on every sample, and in particular on the worst sample:

- `|reference − Li_hp|` is `≪ 1e-8` relative, including samples 5–9.
- `|evaluator − Li_hp|` stays near the recorded `1e-8` relative / `1e-7` abs after mesh refinement, after `U` increase, and after `δ` probes that remain inside the analytic strip.
- `|fine−coarse|` is already well below the recorded residual, so the `1e-6` guard is not the binding limit.
- The remaining gap is stable under those algorithm refinements and is consistent with binary64 accumulation.

Until that gate is measured, FP256 and any algorithm-patch order stay unauthorized. Q-μ stays on HOLD. This note records FP256 as NO-GO.

---

## 7. Governance

| Item | Value |
|------|-------|
| Prior notes | Unedited, including [`q_mu_scoping_audit_note.md`](q_mu_scoping_audit_note.md) |
| Keldysh | Read-only tracking excluded / deferred. MosaiQ-Keldysh was not opened. No live SHA recorded here |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Spin-RG integration | NO-GO |
| Ion `fd_only` draft | Not adopted |
| Q2, Q4, Option B | Not adopted |
| Option C | Flag only |
| FP256 | NO-GO |
| Locked ZetaRPA weights | Unchanged by this note |
| `evaluate_lindhard` | Four-argument. Unchanged |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Ladder log | Locked sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. Re-hashed on this machine at the already-known out-of-repository path. Match. Size 168874, mode `0644`, mtime `2026-12-25 06:22:40 KST`. Not rewritten. No absolute machine path is recorded here |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Not re-checked. Contents not read. Locating the file would have required opening the skipped Keldysh tree |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| Push | none |

---

## 8. Fact / Inference / Proposal

**Fact.** At HEAD `f12e418d794971190e1fa8bc44f347350b0ba6e5` with parent `3742476e3969b23bafc92529054609c6f66519c6`, the three PolyLog files cited here are identical to that parent. Almost every cited line matches the file. Two findings-source ranges do not: test line 53 is blank, and the `zeta_real` `x−1` denominator is line 213 rather than 212. The 9-sample loop is `simulator/tests/test_polylog_precision.cpp` 37–66. Eight samples have `|z|≥1` and take `polylog_sinc_mellin`; sample 5 has `|z|=0.5` and takes `polylog_series`. The archived `PolyLogPrecisionTest` maxima are `max_abs=1.899699e-07` and `max_rel=9.140814e-08`. Per-sample abs/rel were printed by the test source and were not retained in the archived record. `evaluate_polylog_reference` is the z=1 expansion with `|ln z|≤5`, integer-`s` refusal, `k≤150`, and `zeta_real`. Mellin uses `sinc_N=512`, `sinc_h=0.025`, `U=12.8`, one `h/2` comparison, guard `1e-6`, left-tail restoration `e^{e^u}→1`, and `δ=∓0.30`. The recorded maxima compare the evaluator with that reference, not with mpmath. Archived mpmath covers samples 1–4 only, abs error `≤1e-11`. Samples 5–9 are unverified. The ladder-log hash matches the lock. Dual-Res was not re-checked. Keldysh was not opened. The out-of-repository check was not run. This note does not lift HOLD, does not set `T_min`, and does not authorize FP256.

**Inference.** A passing `rel<1e-6` run does not explain a residual of `9.140814e-08`; it only bounds it. The `h` vs `h/2` gate can allow that residual and does not cap the returned fine sum at `1e-8`. Series truncation on sample 5 is an implausible sole source of the recorded maximum if the remainder proxy is honest. Left-tail truncation at `U=12.8` is a source-plausible contributor on the two `s=0.058` Mellin samples and an implausible one for `s≥0.754` on this set. Reference error is an implausible sole source on samples 1–4 if the archived `1e-11` mpmath check still holds; it is unmeasured on samples 5–9. The split of `9.140814e-08` into discretization, truncation, and reference remains unmeasured. None of these source facts is a `T_min`, a HOLD lift, or an FP256 authorization.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Keep `allow_promote=0`, Option C flag only, Q2/Q4/Option B non-adopted, and the ion `fd_only` draft non-adopted. Keep FP256 NO-GO. Do not order FP256 or a PolyLog algorithm patch from this note. If a later directive authorizes a measurement, run only the out-of-repo check in §6 and apply the FP256 go/no-go gate there. Do not write that check into the repository. Do not push this branch from this note.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not edit prior notes, `simulator/src/**`, or `simulator/tests/**`.
- Does not run CTest, the 9-sample test, or the out-of-repository check.
- Does not authorize FP256 or an algorithm patch.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
