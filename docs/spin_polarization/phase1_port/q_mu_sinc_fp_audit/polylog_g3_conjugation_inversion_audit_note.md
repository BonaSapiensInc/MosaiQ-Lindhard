# PolyLog G3 inversion-sheet conjugation audit

**Status:** `Q_MU_POLYLOG_G3_CONJUGATION_INVERSION_AUDIT_NOTE`. **Documentation only.** Records the already-completed off-repository inversion+Lerch conjugation and inversion-sheet audit, and the G6 accumulator summary. No code, test, data, figure, quadrature, out-of-repository harness, or tolerance draft is changed. Prior notes stay unedited. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`. FP256 stays NO-GO. This note does **not** lift HOLD, does **not** set `T_min`, does **not** authorize FP256, and does **not** add or modify a Hurwitz, Lerch, or PolyLog evaluator in the repository. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`polylog_hurwitz_lerch_g1_g6_review_note.md`](polylog_hurwitz_lerch_g1_g6_review_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-26<br>
**Baseline HEAD (parent / pre-commit):** `a45e12d4dde4d7b7caa273f8aa18203081f3abe5`

---

## 1. Result

- **Off-repo origin.** The declared `inversion+Lerch` candidate was evaluated outside this repository. The declared parameter set used `U=64`. `h` is unused, because this candidate is not a Mellin mesh. Path rule unchanged: `|z|<1` Lerch series; `|z|=1` two-term Hurwitz; `|z|>1` DLMF 25.12.13 plus Lerch series of `1/z`. Every G3 sweep point here has `|z|>1`. Path label on every declared row: `inversion+Lerch`.
- **Software FP128 and diagnostic FP256 are not native hardware results.** Native IEEE binary128 and binary256 were unavailable. Software FP128 is 113-bit. Diagnostic FP256 is 237-bit and NO-GO. Neither row is a native hardware result, and neither row authorizes FP256 in the product.
- **No `±π` value-branch jump.** Value-phase is `arg(eval)−arg(Li_hp)`, wrapped to `(−π, π]`. No declared G3 row shows a value-phase jump onto the opposite sheet. The `−1e-3` and `−1e-4` raw phases `+5.921` rad wrap to about `−0.362` rad, the same offset as `−1e-2`.
- **50-dps `Li_hp` conjugation gap `0`.** At `s=0.058`, `Re z=1.01`, `Im z ∈ {±1e-2, ±1e-3, ±1e-4}`, `|Li_hp(s, conj z) − conj(Li_hp(s, z))| = 0` at 50 dps on every pair.
- **`−Im` residuals invariant across working precision.** `−Im` residuals versus live 50-dps `Li_hp` are `20.8563724547`, `28.7726754599`, and `28.9064711527`. Those gaps are invariant across FP64, software FP128, and diagnostic FP256.
- **Inversion-argument sheet mismatch.** `a = ln(z)/(2π i)` formed from principal `ln(z)` breaks conjugation. On `Im z<0`, `a(−Im z) = −conj(a(+Im z))` and `Re(a)<0`. That mismatch amplifies Hurwitz `ζ(1−s, a)` conjugation gaps `624.2680542`, `861.2214460`, and `865.2262532`.
- **Terms that preserve conjugation.** Principal `ln(z)`, unused `log(−z)`, and Lerch `Li_s(1/z)` preserve conjugation.
- **Negative controls.** A diagnostic replacement of `exp(+ i π s)` by `exp(− i π s)` on `−Im` at `|Im z|=1e-4` raises `|eval−Li_hp|` to `57.61146792`. mpmath principal-`a` assembly of DLMF 25.12.13 reproduces the `−Im` miss.
- **Unadopted off-repo variant.** On `Im z<0`, forming `a` from `ln(z)` with argument in `(0, 2π]` restored conjugacy and restored the `−Im` residual versus `Li_hp` to the `+Im` floor: about `1e-13` at FP64, `1e-31` at software FP128, and `1e-50` at diagnostic FP256. That variant is not adopted into the repository because it switches the half-plane convention.
- **G6 accumulator summary, `s=2.0`, `z=2+0.01 i`.** Cancellation `790.462588`. Euler–Maclaurin integral `2592.063381`. Bernoulli `B2` contributes `1/12`. Kahan residual `1.7148409e-12`. Neumaier residual `6.2067854e-12`.
- **Decision.** Keep Q-μ on HOLD. Keep FP256 NO-GO. Do not add or modify a Hurwitz, Lerch, or PolyLog evaluator from this audit. Do not adopt the `arg ∈ (0, 2π]` inversion-argument variant.
- **This documentation commit did not rerun the prototype.** Figures below are the already-measured figures from the completed off-repository conjugation and G3–G6 diagnostics. No recorded residual was remeasured in this commit.
- **This note does not lift HOLD, does not set `T_min`, does not set `allow_promote=1`, and does not authorize FP256.**

---

## 2. Off-repo origin and precision labels

The already-completed diagnostics used the same candidate and parameter set as [`polylog_hurwitz_lerch_g1_g6_review_note.md`](polylog_hurwitz_lerch_g1_g6_review_note.md). `(U, h)` was not tuned per point.

| Parameter | Value | Role |
|-----------|------:|------|
| `U` | 64 | Euler–Maclaurin cutoff after the Hurwitz real-part shift |
| `h` | unused | This candidate is not a Mellin mesh; recorded so the set is explicit |
| `shift_min_re` | 8 | Hurwitz real-part shift target |
| `M_bernoulli` | 18 | Maximum Bernoulli pairs `B2…B36`, with declared early stop if a correction grows |
| `lerch_series_radius` | 1 | Series used only for `|z|<1` |
| `unit_circle_tol` | `1e-12` | `| |z|−1 |` threshold for the two-term Hurwitz path |

Declared `|z|>1` assembly, principal branches:

`Li_s(z) = (2π)^s exp(π i s / 2) / Γ(s) · ζ(1−s, ln(z)/(2π i)) − exp(π i s) Li_s(1/z)`.

`log(−z)` is not formed on the declared `inversion+Lerch` path. Reference is mpmath 1.3.0 `polylog(s,z)` at 50 digits. `s=0.058` is the decimal value.

| Requested precision | Machine status | How the row was filled |
|---------------------|----------------|------------------------|
| FP64 | Available: native IEEE binary64 | Native `complex` / `float` candidate |
| FP128 | Native IEEE binary128 / `_Float128` / libquadmath unavailable. Apple `long double` is 80-bit extended, not binary128 | Software diagnostic: mpmath working precision 113 bits. Row is labeled software, not native FP128 |
| FP256 | Native IEEE binary256 unavailable | Off-repo diagnostic only: mpmath working precision 237 bits. Does not authorize FP256 in the product. FP256 stays NO-GO |

No native FP128 or FP256 row was recorded. Because no in-repo Hurwitz, Lerch, or PolyLog evaluator was added or modified, the candidate remained an off-repository diagnostic. Nothing from that candidate is written into `simulator/src/` or `simulator/tests/` by this note.

---

## 3. Independent 50-dps `Li_hp` conjugacy

mpmath 1.3.0 `polylog` at 50 dps. `s=0.058`. `Re z=1.01`.

| Im z | `Li_hp` (50 dps) | `|Li_hp|` |
|------|------------------|----------:|
| `+1e-2` | `−35.541621370034037575 + 45.693771103850806117 i` | 57.88892439 |
| `−1e-2` | `−35.541621370034037575 − 45.693771103850806117 i` | 57.88892439 |
| `+1e-3` | `−76.953270116744238198 + 21.607009450182037785 i` | 79.92914762 |
| `−1e-3` | `−76.953270116744238198 − 21.607009450182037785 i` | 79.92914762 |
| `+1e-4` | `−78.859917669504466906 + 15.187806428884684648 i` | 80.30912824 |
| `−1e-4` | `−78.859917669504466906 − 15.187806428884684648 i` | 80.30912824 |

`|Li_hp(s, conj z) − conj(Li_hp(s, z))| = 0` at 50 dps on every pair.

---

## 4. G3 symmetry and `±π` check

`|eval(−)−conj(eval(+))|` tests candidate conjugacy. `|eval(−)−eval(+)|` compares the two half-planes without conjugation. Residuals are versus live 50-dps `Li_hp`. All figures in this section are already measured in the completed off-repository conjugation audit.

| `|Im z|` | precision | `Li_hp` conj gap | `|eval(−)−conj(eval(+))|` | `|eval(−)−eval(+)|` | `+Im` residual | `−Im` residual |
|--------:|-----------|-----------------:|--------------------------:|--------------------:|---------------:|---------------:|
| 1e-2 | FP64 | 0 | 20.8563724547 | 77.1961051089 | 2.7856537747e-13 | 20.8563724547 |
| 1e-3 | FP64 | 0 | 28.7726754599 | 14.8120241249 | 1.89096502114e-13 | 28.7726754599 |
| 1e-4 | FP64 | 0 | 28.9064711527 | 1.49516419488 | 1.17185710042e-13 | 28.9064711527 |
| 1e-2 | FP128 software | 0 | 20.8563724547 | 77.1961051089 | 2.01501979347e-31 | 20.8563724547 |
| 1e-3 | FP128 software | 0 | 28.7726754599 | 14.8120241249 | 6.55372425300e-31 | 28.7726754599 |
| 1e-4 | FP128 software | 0 | 28.9064711527 | 1.49516419488 | 2.12024507075e-31 | 28.9064711527 |
| 1e-2 | FP256 diagnostic | 0 | 20.8563724547 | 77.1961051089 | 4.99247771114e-50 | 20.8563724547 |
| 1e-3 | FP256 diagnostic | 0 | 28.7726754599 | 14.8120241249 | 6.54906416011e-50 | 28.7726754599 |
| 1e-4 | FP256 diagnostic | 0 | 28.9064711527 | 1.49516419488 | 9.10170750476e-50 | 28.9064711527 |

FP128 rows are software 113-bit. FP256 rows are diagnostic 237-bit, non-native. Raising working precision reduces the `+Im` residual and leaves the `−Im` residual and the candidate conjugacy gap unchanged. `Li_hp` conjugacy holds. Candidate conjugacy fails. The `−Im` residual equals `|eval(−)−conj(eval(+))|` at every precision, because `+Im` already matches `Li_hp`.

Measured cancellation at `z=1.01+1e-4 i` in the conjugation audit is `5.40925089612`.

### Declared candidate residuals and `±π` check

A `±π` value-branch jump is recorded only when the value-phase, wrapped to `(−π, π]`, is near `±π`.

| Im z | precision | `|eval−Li_hp|` | value-phase rad | wrapped rad | `±π` jump | cancel ratio | path |
|------|-----------|---------------:|----------------:|------------:|-----------|-------------:|------|
| `+1e-2` | FP64 | 2.7856537747e-13 | 3.10862446895e-15 | 3.11e-15 | none | 5.41439896 | inversion+Lerch |
| `−1e-2` | FP64 | 20.8563724547 | −0.36182658574 | −0.36182658574 | none | 5.40181246 | inversion+Lerch |
| `+1e-3` | FP64 | 1.89096502114e-13 | −4.4408920985e-16 | −4.44e-16 | none | 5.40981017 | inversion+Lerch |
| `−1e-3` | FP64 | 28.7726754599 | +5.92127854528 | −0.36190676190 | none | 5.40854058 | inversion+Lerch |
| `+1e-4` | FP64 | 1.17185710042e-13 | −4.4408920985e-16 | −4.44e-16 | none | 5.40925090 | inversion+Lerch |
| `−1e-4` | FP64 | 28.9064711527 | +5.92127765148 | −0.36190765570 | none | 5.40912392 | inversion+Lerch |
| `+1e-2` | FP128 software | 2.01501979347e-31 | 1.92592994439e-33 | 0 | none | 5.41439896 | inversion+Lerch |
| `−1e-2` | FP128 software | 20.8563724547 | −0.36182658574 | −0.36182658574 | none | 5.40181246 | inversion+Lerch |
| `+1e-3` | FP128 software | 6.55372425300e-31 | −3.08148791102e-33 | 0 | none | 5.40981017 | inversion+Lerch |
| `−1e-3` | FP128 software | 28.7726754599 | +5.92127854528 | −0.36190676190 | none | 5.40854058 | inversion+Lerch |
| `+1e-4` | FP128 software | 2.12024507075e-31 | 7.70371977755e-34 | 0 | none | 5.40925090 | inversion+Lerch |
| `−1e-4` | FP128 software | 28.9064711527 | +5.92127765148 | −0.36190765570 | none | 5.40912392 | inversion+Lerch |
| `+1e-2` | FP256 diagnostic | 4.99247771114e-50 | −5.80205574315e-53 | 0 | none | 5.41439896 | inversion+Lerch |
| `−1e-2` | FP256 diagnostic | 20.8563724547 | −0.36182658574 | −0.36182658574 | none | 5.40181246 | inversion+Lerch |
| `+1e-3` | FP256 diagnostic | 6.54906416011e-50 | −2.13188806312e-52 | 0 | none | 5.40981017 | inversion+Lerch |
| `−1e-3` | FP256 diagnostic | 28.7726754599 | +5.92127854528 | −0.36190676190 | none | 5.40854058 | inversion+Lerch |
| `+1e-4` | FP256 diagnostic | 9.10170750476e-50 | +1.48023169342e-52 | 0 | none | 5.40925090 | inversion+Lerch |
| `−1e-4` | FP256 diagnostic | 28.9064711527 | +5.92127765148 | −0.36190765570 | none | 5.40912392 | inversion+Lerch |

No `±π` value-branch jump occurred. Distance from the wrapped `−Im` phase to `±π` is about `2.78` rad.

`−Im` candidate values at 50 dps, identical across the three working precisions at the printed digits:

| Im z | declared `eval(s, −Im z)` |
|------|---------------------------|
| `−1e-2` | `−49.5303300563030074 − 30.2243075946812458 i` |
| `−1e-3` | `−79.6373272112535904 + 7.0402014199126904 i` |
| `−1e-4` | `−79.1308533343952209 + 13.7173949779170005 i` |

---

## 5. Term-level attribution at 50 dps

Prefactor and branch-phase terms are separated from the Lerch and Hurwitz summation cores. Gaps are `|piece(−Im) − conj(piece(+Im))|` unless noted. Measured at mpmath 50 dps with the reconstructed candidate.

### 5.1 Prefactor and branch-phase terms

| term | `|Im z|` | `+Im` value | `−Im` value | conj gap | status |
|------|--------:|-------------|-------------|---------:|--------|
| `arg(z)` | 1e-2 | `+0.00990066658799` | `−0.00990066658799` | 0.01980133318 | odd, as principal arg |
| `arg(z)` | 1e-3 | `+0.000990098686371` | `−0.000990098686371` | 0.001980197373 | odd |
| `arg(z)` | 1e-4 | `+0.0000990099006666` | `−0.0000990099006666` | 0.0001980198013 | odd |
| `ln(z)` | 1e-2 | `0.00999934325334 + 0.00990066658799 i` | conjugate | 0 | conjugates |
| `ln(z)` | 1e-3 | `0.00995082100095 + 0.000990098686371 i` | conjugate | 0 | conjugates |
| `ln(z)` | 1e-4 | `0.00995033575465 + 0.0000990099006666 i` | conjugate | 0 | conjugates |
| `a=ln(z)/(2π i)` | 1e-2 | `0.00157574002738 − 0.00159144490644 i` | `−0.00157574002738 − 0.00159144490644 i` | 0.004479130953 | **breaks**; `a(−)=−conj(a(+))` |
| `a=ln(z)/(2π i)` | 1e-3 | `0.000157579100085 − 0.00158372235012 i` | `−0.000157579100085 − 0.00158372235012 i` | 0.003183085079 | **breaks**; `a(−)=−conj(a(+))` |
| `a=ln(z)/(2π i)` | 1e-4 | `0.0000157579151061 − 0.00158364512078 i` | `−0.0000157579151061 − 0.00158364512078 i` | 0.003167447035 | **breaks**; `a(−)=−conj(a(+))` |
| `Re(a)` | 1e-2 | `+0.00157574002738` | `−0.00157574002738` | — | sign flip with `Im z` |
| `Re(a)` | 1e-3 | `+0.000157579100085` | `−0.000157579100085` | — | sign flip with `Im z` |
| `Re(a)` | 1e-4 | `+0.0000157579151061` | `−0.0000157579151061` | — | sign flip with `Im z` |
| `log(−z)` unused | 1e-2 | `0.00999934325334 − 3.13169198700 i` | conjugate | 0 | conjugates; not on path |
| `log(−z)` unused | 1e-3 | `0.00995082100095 − 3.14060255490 i` | conjugate | 0 | conjugates; not on path |
| `log(−z)` unused | 1e-4 | `0.00995033575465 − 3.14149364369 i` | conjugate | 0 | conjugates; not on path |
| `exp(+ i π s)` | all | `0.983445204995 + 0.181205763627 i` | same | 0.3624115273 vs own conjugate | independent of `z` |
| `exp(− i π s)` | all | `0.983445204995 − 0.181205763627 i` | same | 0.3624115273 vs own conjugate | independent of `z` |
| `exp(+ i π s / 2)` | all | `0.995852701205 + 0.090980203904 i` | same | 0.1819604078 vs own conjugate | independent of `z` |
| `(2π)^s` | all | `1.11248568755` | same | 0 | real |
| `Γ(s)` | all | `16.7186571838` | same | 0 | real |

Principal `ln(z)` conjugates. Division by `2π i` then sends the lower-half-plane argument to `a(−Im z) = −conj(a(+Im z))`, with `Re(a)<0`. That is the first conjugacy break. `|a(−)+conj(a(+))|=0` at 50 dps on all three pairs. `log(−z)` is unused on `inversion+Lerch` and conjugates when formed as a side measurement.

### 5.2 Lerch / Hurwitz summation core

| term | `|Im z|` | `+Im` value | `−Im` declared value | conj gap | note |
|------|--------:|-------------|----------------------|---------:|------|
| Lerch `Li_s(1/z)` | 1e-2 | `42.1288530139 − 38.5980376209 i` | conjugate | 0 | Lerch core conjugates |
| Lerch `Li_s(1/z)` | 1e-3 | `78.4901293363 − 7.40601056890 i` | conjugate | 0 | Lerch core conjugates |
| Lerch `Li_s(1/z)` | 1e-4 | `79.2020010637 − 0.747581948083 i` | conjugate | 0 | Lerch core conjugates |
| Hurwitz `ζ(1−s, a)` | 1e-2 | `213.833224793 + 212.390255845 i` | `−204.868205333 + 250.642913555 i` | 624.2680542 | core given principal `a` |
| Hurwitz `ζ(1−s, a)` | 1e-3 | `62.6690340930 + 425.063242742 i` | `−17.6689775104 + 432.402898261 i` | 861.2214460 | core given principal `a` |
| Hurwitz `ζ(1−s, a)` | 1e-4 | `26.9075342182 + 432.223682174 i` | `18.7980070724 + 432.964565983 i` | 865.2262532 | core given principal `a` |
| RHS | 1e-2 | `12.8839840000 + 15.3687070644 i` | `−15.0930984495 + 15.3687384069 i` | 41.56329747 | prefactor × Hurwitz |
| RHS | 1e-3 | `1.57948301909 + 28.5464676916 i` | `−3.78859767655 + 28.5464708256 i` | 57.34474622 | prefactor × Hurwitz |
| RHS | 1e-4 | `−0.833623339550 + 28.8044596303 i` | `−1.37549131999 + 28.8044599437 i` | 57.61146792 | prefactor × Hurwitz |
| declared `eval` | 1e-2 | matches `Li_hp(+)` | `−49.5303300563 − 30.2243075947 i` | 20.85637245 | assembly |
| declared `eval` | 1e-3 | matches `Li_hp(+)` | `−79.6373272113 + 7.04020141991 i` | 28.77267546 | assembly |
| declared `eval` | 1e-4 | matches `Li_hp(+)` | `−79.1308533344 + 13.7173949779 i` | 28.90647115 | assembly |

`ln(z)`, unused `log(−z)`, and Lerch `Li_s(1/z)` preserve conjugation. Hurwitz `ζ(1−s, a)` given principal `a` does not. The measured Hurwitz conjugation gaps are `624.2680542`, `861.2214460`, and `865.2262532`.

The Hurwitz value required for `eval(−Im)` to equal `conj(eval(+Im))`, given the conjugating Lerch core and the declared prefactors, is:

| `|Im z|` | required `ζ(1−s, ·)` on `−Im` | `|declared ζ − required|` |
|--------:|-------------------------------|--------------------------:|
| 1e-2 | `−16.6658756162 + 0.00255841154779 i` | 313.43373229 |
| 1e-3 | `−16.6681531820 + 0.00254099758108 i` | 432.401515505 |
| 1e-4 | `−16.6683807031 + 0.00254037478407 i` | 434.412223908 |

The candidate Hurwitz evaluator remains internally consistent on `Re(a)<0`: mpmath `ζ(1−s, a) − [ζ(1−s, a+1) + a^{−(1−s)}]` is `0`, `6.86e-49`, and `4.28e-50` at the three lower-half-plane arguments. The summation core therefore returns the analytic continuation of Hurwitz `ζ` at the principal inversion argument. That continued value is not the value that closes DLMF 25.12.13 onto principal `Li_hp` for `Im z<0`.

Cancellation ratios on `−Im` stay near `5.40`, the same order as `+Im`. The `20.86` to `28.91` gap does not grow when working precision rises from FP64 through software FP128 to diagnostic FP256. The discrepancy is invariant to working precision because `a` is on the lower-half-plane principal sheet, not because of cancellation or accumulator rounding.

---

## 6. Negative controls

A diagnostic replacement of `exp(+ i π s)` by `exp(− i π s)` on `−Im` at `z=1.01−1e-4 i` increased `|eval−Li_hp|` to `57.61146792`. The `z`-independent phase prefactors are not the breaking term.

The same `−Im` miss appears when DLMF 25.12.13 is assembled with mpmath `zeta` at principal `a`: residuals `20.85637245`, `28.77267546`, and `28.90647115`. The miss is therefore not an artifact of the reconstructed Euler–Maclaurin accumulator.

---

## 7. Unadopted off-repo variant

Breaking term: the inversion argument `a = ln(z)/(2π i)` formed from principal `ln(z)`.

One diagnostic variant, evaluated only off-repo and not written into the repository: change only that term. When `Im z<0`, form `a` from `ln(z)` with argument in `(0, 2π]`, equivalently `a ← a+1` after the principal logarithm. Prefactors `exp(± i π s)`, `exp(i π s / 2)`, `(2π)^s`, `Γ(s)`, the Lerch series of `1/z`, the Hurwitz algorithm, and the parameter set stay unchanged. `+Im` is unchanged because principal `arg(z)` is already positive.

| `|Im z|` | precision | variant `−Im` residual vs `Li_hp` | `|eval_var(−)−conj(eval(+))|` | variant `−Im` value-phase | `±π` jump |
|--------:|-----------|----------------------------------:|-----------------------------:|--------------------------:|-----------|
| 1e-2 | FP64 | 2.66997719621e-13 | 9.23705556488e-14 | −3.99680288865e-15 | none |
| 1e-3 | FP64 | 1.79227274879e-13 | 8.03887338846e-14 | 1.33226762955e-15 | none |
| 1e-4 | FP64 | 1.14364827673e-13 | 4.08562073062e-14 | 0 | none |
| 1e-2 | FP128 software | 1.96153104757e-31 | 7.89245997216e-32 | −3.85185988877e-34 | none |
| 1e-3 | FP128 software | 6.69704525396e-31 | 2.46826989320e-31 | 0 | none |
| 1e-4 | FP128 software | 2.12516573685e-31 | 6.77927340424e-32 | 0 | none |
| 1e-2 | FP256 diagnostic | 4.99247771091e-50 | 9.64599110448e-60 | 5.802055759e-53 | none |
| 1e-3 | FP256 diagnostic | 6.54906416102e-50 | 9.67103308625e-60 | 2.13188806382e-52 | none |
| 1e-4 | FP256 diagnostic | 9.10170750387e-50 | 9.67354220150e-60 | −1.4802316928e-52 | none |

The variant restored conjugacy and restored the `−Im` residual versus `Li_hp` to the `+Im` floor: about `1e-13` at FP64, `1e-31` at software FP128, and `1e-50` at diagnostic FP256. At 50 dps the variant Hurwitz value on `−Im` matches the required value in §5.2 to about `10^{−47}`. Variant `Re(a)` on `−Im` is `0.998424259973`, `0.999842420900`, and `0.999984242085`.

This variant is not adopted into the repository because it switches the half-plane convention. It remains a hypothesis test only. This note does not write that convention into `simulator/src/` or `simulator/tests/`.

---

## 8. G6 accumulator summary

G6 figures in this section are the already-measured figures from the completed off-repository G3–G6 diagnostic. G6: `s=2.0`, `z=2+0.01 i`. Path `inversion+Lerch`. Same inversion argument `a=ln(z)/(2π i) ≈ 0.000795768 − 0.110319789 i` as G1 at the same `z`.

| Quantity | G6 `s=2.0` |
|----------|-----------:|
| `|eval|` | 3.279172753 |
| FP64 `|eval−Li_hp|` naive | 1.6238790e-11 |
| residual arg rad | −3.13129925 |
| value-phase rad | 3.25029346e-12 |
| cancellation ratio | 790.462588 |
| max term | Hurwitz EM integral |
| EM integral `|T_i|` | 2592.063381 |
| max Bernoulli `|T_i|` | 0.083333333 |
| Bernoulli `B2` | `1/12` |
| `±π` value jump | none |

The measured G6 cancellation ratio `790.462588` equals `|EM integral| / |eval|`. After the shift to `Re(a)≥8` and `U=64` direct terms, `a_N≈72.000796−0.110320 i`. For Hurwitz argument `−1`, the Euler–Maclaurin integral term is `(a_N)^2 / (−2)`, magnitude `2592.063381`. The EM direct terms `(n+a)` grow to about `71` and cancel against that integral, leaving `|ζ(−1,a)|≈0.09455`. Internal Hurwitz cancellation is `max|T_i|/|ζ|≈27416`. After the inversion coefficient `39.478`, `|RHS|≈3.733` and `|Li(1/z)|≈0.582`; assembly cancellation is only `1.316`. Bernoulli does not produce the `790` ratio: `B2` contributes `1/12`, and later Pochhammer factors vanish at argument `−1`. Lerch terms of `1/z` stay below `0.50`. Coefficient/gamma magnitude `12.04` is secondary. The dominant G6 source is Euler–Maclaurin / accumulator cancellation after the order shift to Hurwitz argument `−1`.

### Naive versus compensated FP64 summation, G6

| Summation | `|eval−Li_hp|` | residual arg rad | value-phase rad |
|-----------|---------------:|-----------------:|----------------:|
| naive | 1.6238790e-11 | −3.13129925 | 3.25029346e-12 |
| Kahan | 1.7148409e-12 | +0.004820177 | −3.45390214e-13 |
| Neumaier | 6.2067854e-12 | −0.000814733 | −1.25811202e-12 |

Naive residual argument is near `−π`. Value-phase stays `3.25029346e-12` rad. Compensated summation reduces the G6 FP64 residual by about `2.6×` (Neumaier) to `9.5×` (Kahan) and moves the residual argument off `−π`. The residual remains well above G1 at the same `z`. Accumulator error is present and is not the whole G6 FP64 gap: power, gamma, and the large EM combination still round in binary64.

Software FP128 G6 residual `4.20699574119e-30` and diagnostic FP256 residual `3.41974987467e-51` continue to fall. Those rows do not authorize FP256.

The prior G1–G6 review recorded nearby G6 figures `790.46259` and FP64 residual `1.6239678e-11` from an earlier reconstruction. This note records the G3–G6 diagnostic figures named above. Neither set is a `T_min`, a HOLD lift, or an FP256 authorization.

---

## 9. Decision

Keep Q-μ on HOLD. Keep all three species `T_min="not_established"`. Keep `allow_promote=0`. Keep FP256 NO-GO. Do not add or modify a Hurwitz, Lerch, or PolyLog evaluator in the repository from this audit. Do not adopt the `Im z<0`, `arg ∈ (0, 2π]` inversion-argument variant into the repository; that variant switches the half-plane convention. Do not treat software FP128 or diagnostic FP256 rows as native hardware results. Do not adopt ZetaRPA Option C as a method, Q2, Q4, Option B, or the ion `fd_only` draft.

---

## 10. Governance

| Item | Value |
|------|-------|
| Prior notes | Unedited, including [`polylog_hurwitz_lerch_g1_g6_review_note.md`](polylog_hurwitz_lerch_g1_g6_review_note.md), [`polylog_joint_uh_gate_review_note.md`](polylog_joint_uh_gate_review_note.md), [`polylog_sample1_unmeasured_3item_ro_note.md`](polylog_sample1_unmeasured_3item_ro_note.md), [`polylog_sample1_cancellation_review_note.md`](polylog_sample1_cancellation_review_note.md), [`polylog_mellin_left_tail_restoration_note.md`](polylog_mellin_left_tail_restoration_note.md), [`polylog_4step_quadrature_comparison_note.md`](polylog_4step_quadrature_comparison_note.md), [`polylog_9sample_error_decomposition_note.md`](polylog_9sample_error_decomposition_note.md), and [`q_mu_scoping_audit_note.md`](q_mu_scoping_audit_note.md) |
| Keldysh | Keldysh RO tracking is excluded/deferred per governance. No live SHA recorded here. MosaiQ-Keldysh was not opened |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Spin-RG integration | NO-GO |
| Ion `fd_only` draft | Not adopted |
| Q2, Q4, Option B | Not adopted |
| Option C | Flag only |
| FP256 | NO-GO. Diagnostic 237-bit only |
| Hurwitz / Lerch / PolyLog in repo | None added. This note adds none and modifies none |
| Locked ZetaRPA weights | Unchanged by this note |
| `evaluate_lindhard` | Four-argument. Unchanged |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Ladder log | Locked sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. Re-hashed on this machine at the already-known out-of-repository path. Match. Size 168874, mode `0644`, mtime `2026-12-25 06:22:40 KST`. Not rewritten. No absolute machine path is recorded here |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Seal reference only. Not re-checked. Contents not read |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| Push | none |

---

## 11. Fact / Inference / Proposal

**Fact.** At HEAD `a45e12d4dde4d7b7caa273f8aa18203081f3abe5` with parent `1be1f7a66e294ce745d1c5760c25f2bfa3e48c28`, the declared `inversion+Lerch` candidate was evaluated outside this repository with one parameter set `U=64`, `h` unused. Software FP128 is 113-bit. Diagnostic FP256 is 237-bit and NO-GO. Native IEEE binary128 and binary256 are unavailable. Independent 50-dps `Li_hp` conjugacy gap is `0` on `s=0.058`, `Re z=1.01`, `Im z ∈ {±1e-2, ±1e-3, ±1e-4}`. Candidate conjugacy fails: `−Im` residuals `20.8563724547`, `28.7726754599`, and `28.9064711527` are invariant across FP64, software FP128, and diagnostic FP256. No `±π` value-branch jump occurred. Principal `ln(z)` conjugates. `a = ln(z)/(2π i)` is the first conjugacy break. Hurwitz `ζ(1−s, a)` conjugation gaps are `624.2680542`, `861.2214460`, and `865.2262532`. Unused `log(−z)` and Lerch `Li_s(1/z)` conjugate. An `exp(± i π s)` sign swap at `|Im z|=1e-4` raises the residual to `57.61146792`. mpmath principal-`a` assembly reproduces the `−Im` miss. The off-repo `arg ∈ (0, 2π]` variant restored conjugacy and `+Im`-floor residuals about `1e-13` at FP64, `1e-31` at software FP128, and `1e-50` at diagnostic FP256. That variant is not adopted. G6 cancellation is `790.462588`, Euler–Maclaurin integral `2592.063381`, Bernoulli `1/12`, Kahan residual `1.7148409e-12`, and Neumaier residual `6.2067854e-12`. This documentation commit did not rerun the prototype. The ladder-log hash matches the lock. Dual-Res was not re-checked. Keldysh RO tracking is excluded/deferred per governance. This note does not lift HOLD, does not set `T_min`, and does not authorize FP256. FP256 stays NO-GO. Q-μ stays HOLD. No repository Hurwitz, Lerch, or PolyLog evaluator is added or modified.

**Inference.** The `−Im` discrepancy is a principal-sheet mismatch in the inversion argument `a = ln(z)/(2π i)`, inherited by Hurwitz `ζ(1−s, a)`. It is not cancellation, not Lerch or Euler–Maclaurin accumulator rounding, and not a `±π` jump of the polylogarithm value. Cancellation stays near `5.41` on both half-planes of the G3 sweep. G6 is limited by Euler–Maclaurin / accumulator cancellation after the order shift to Hurwitz argument `−1`. Compensated summation reduces the G6 FP64 residual and does not close the remaining binary64 gap. These readings are algorithm observations only. None of them is a `T_min`, a HOLD lift, or an FP256 authorization.

**Proposal.** Keep Q-μ on HOLD, `allow_promote=0`, Option C flag only, Q2/Q4/Option B non-adopted, and the ion `fd_only` draft non-adopted. Keep FP256 NO-GO. Do not add or modify a Hurwitz, Lerch, or PolyLog evaluator in `simulator/src/core/` from this note. Do not adopt the `arg ∈ (0, 2π]` inversion-argument variant from this diagnostic, because it switches the half-plane convention. Do not treat software FP128 or diagnostic FP256 rows as native hardware results. If a later directive asks for an in-repo prototype, that order would still need a declared single parameter set, a 50-dps `Li_hp` comparison, an explicit `± Im z` inversion-argument check, and the G6 cancellation decomposition, without editing the tree from this audit. Do not push this branch from this note.

---

## 12. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not edit prior notes, `simulator/src/**`, or `simulator/tests/**`.
- Does not rerun the prototype, CTest, or an ion run.
- Does not authorize FP256 or a repository Hurwitz, Lerch, or PolyLog implementation.
- Does not treat software FP128 or diagnostic FP256 as native hardware results.
- Does not adopt the `arg ∈ (0, 2π]` inversion-argument variant.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
