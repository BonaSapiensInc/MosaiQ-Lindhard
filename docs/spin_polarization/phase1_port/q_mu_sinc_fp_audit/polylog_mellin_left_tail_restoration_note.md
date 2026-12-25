# PolyLog Mellin left-tail restoration review

**Status:** `Q_MU_POLYLOG_MELLIN_LEFT_TAIL_RESTORATION_NOTE`. **Documentation only.** Records the already-completed read-only Mellin left-tail restoration review. No code, test, data, figure, quadrature, or tolerance draft is changed. Prior notes stay unedited. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`. FP256 stays NO-GO. This note does **not** lift HOLD, does **not** set `T_min`, and does **not** authorize FP256. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`polylog_4step_quadrature_comparison_note.md`](polylog_4step_quadrature_comparison_note.md) · [`polylog_9sample_error_decomposition_note.md`](polylog_9sample_error_decomposition_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-26<br>
**Baseline HEAD (parent / pre-commit):** `f8022849e6d8232de66c1949b5c2408867d23fd0`

---

## 1. Result

- **`U` is not a `PolylogPolicy` field.** It is computed as `N * h` at `simulator/src/core/ComplexPolylogarithm.cpp` line 126. Default coarse `N=512`, `h=0.025` gives `U=12.8`. The fine call at lines 188–189 doubles `N` and halves `h`, which holds `U=12.8`.
- **The coded restoration already supplies the leading left tail.** Lines 146–148 add `exp((-U+iδ)s)/(s(1-z))`. The remaining `U=12.8` floor on the quadrature-accurate GL path is the omitted next-order correction after that restoration.
- **Sample 7 GL tracks `exp(-U(s+1))` from `U=12.8` to `U=20`:** `1.485649e-07` to `7.305426e-11`. Sample 7 sinc falls only from `1.899699e-07` to `2.838986e-08`, capped by the HEAD mesh floor `|fine-coarse|=1.290033e-07`.
- **Halving `sinc_h` while leaving `sinc_N=512` shrinks `U` to `6.4` and is a truncation failure:** sample 7 residual `1.297754e-04`.
- **This documentation commit did not rerun quadrature, mpmath, CTest, or an ion run.** Figures below are the already-recorded comparison figures. No recorded residual was remeasured.
- **This note does not lift HOLD, does not set `T_min`, does not set `allow_promote=1`, and does not authorize FP256.**

---

## 2. Exact symbol and line inventory

Citations below are HEAD `f8022849e6d8232de66c1949b5c2408867d23fd0` line numbers, re-read for this note. `git diff` of `simulator/src/core/ComplexPolylogarithm.hpp`, `simulator/src/core/ComplexPolylogarithm.cpp`, `simulator/tests/test_polylog_precision.cpp`, `simulator/tests/test_cli_dispersion_polylog.cpp`, and `simulator/tests/test_cli_gamma_sweep_contract.cpp` is empty between parent `87e309cf9f79ba63ea906f140123564583067dba` and this HEAD. HEAD `f8022849` is a documentation commit only. Every scoped citation re-read at this HEAD matches the file. No line correction was required.

### 2.1 `simulator/src/core/ComplexPolylogarithm.hpp`

| Symbol | Lines | Default | Role verified |
|--------|------:|---------|---------------|
| `PolylogPolicy` | 26–39 | | Mellin mesh, pole, and convergence policy |
| `sinc_N` | 32 | `512` | half-range node count, `k = -N … N` |
| `sinc_h` | 34 | `0.025` | uniform step in the `u` variable |
| `mellin_convergence` | 38 | `1.0e-6` | required `h` versus `h/2` agreement |

There is no stored `U`, `mellin_U`, or equivalent field on `PolylogPolicy`.

### 2.2 `simulator/src/core/ComplexPolylogarithm.cpp`

| Symbol | Lines | Role verified |
|--------|------:|---------------|
| `mellin_integrand_complex` | 67–110 | `f(u) = e^{u s} / (e^{e^u} − z)` on `u = x + i δ` |
| right-node zeroing `Re u > 6.5` | 73–75 | integrand forced to `0` |
| overflow-safe right-tail rewrite | 80–94 | `e^{u s − e^u} / (1 − z e^{−e^u})` when `|e^u| ≥ 40` and `Re(e^u) > 0` |
| ordinary denominator | 100 | `e^{e^u} − z` |
| left-tail comment | 112–113 | `∫_{−∞}^{−U} e^{u s} du / (1 − z)` as `e^{e^u} → 1` |
| `mellin_trapezoid` | 114–154 | trapezoid on `Im u = δ`, plus left-tail restoration |
| `U = N * h` | 126 | `const double U = static_cast<double>(N) * h;` |
| left/right nodes | 127–128 | `u = −U + i δ` and `u = U + i δ` |
| trapezoid weights | 132–141 | endpoint `1/2`, interior `k = −N+1 … N−1`, then `h * acc` |
| `1 − z` pole refuse | 142–145 | empty if `|1 − z| < pole_guard` |
| restoration formula | 146–148 | see quote below |
| Li assembly | 149 | `z * integral / Γ(s)` |
| `polylog_sinc_mellin` | 160–198 | cut refuse, `δ`, coarse/fine, guard |
| cut refuse | 164–166 | real `z ∈ [1, ∞)` |
| delta sign rule | 178–183 | see quote below |
| coarse mesh | 185–187 | `h = sinc_h`, `N = sinc_N` |
| fine mesh | 188–189 | `h/2`, `2N` |
| `h` versus `h/2` gate | 193–196 | fail if `|fine − coarse| > mellin_convergence * (1 + |fine|)` |
| returned value | 197 | fine sum |

Restoration formula, lines 146–148, reconfirmed at this HEAD:

```
const std::complex<double> tail =
    std::exp(std::complex<double>{-U, delta} * s) / (s * one_minus_z);
integral += tail;
```

with `one_minus_z = 1 − z` at line 142. The comment at lines 112–113 states the same leading asymptotic: `∫_{−∞}^{−U} e^{u s} du / (1 − z)` as `e^{e^u} → 1`. The coded antiderivative evaluates that integral on the shifted contour `u = x + i δ`, using `s > 0` so the contribution at `−∞` vanishes. The add sign on line 148 is `integral += tail`.

Delta sign rule, lines 178–183:

```
// Shift away from the cut: Im(z) > 0 puts the nearby pole above the real
// u-axis, so the contour moves down, and conversely.
double delta = 0.0;
if (std::abs(z.imag()) >= 1.0e-15) {
    delta = (z.imag() > 0.0) ? -0.30 : 0.30;
}
```

`Im z > 0` selects `δ = −0.30`. `Im z < 0` selects `δ = +0.30`. `|Im z| < 1e-15` keeps `δ = 0`. Sample 7 has `Im z = +0.01`, so `δ = −0.30`. Sample 8 has `Im z = −0.01`, so `δ = +0.30`.

Branch and phase handling used by this scope:

- Integrand phase is the contour phase `u = x + i δ` inside `std::exp(u * s)` at line 104, and inside the overflow-safe exponent `u * s − e^u` at line 81.
- Restoration phase is the same contour phase: `std::exp({−U, delta} * s)` at line 147. The denominator `s * (1 − z)` does not add a further branch cut.
- Denominator signs are `e^{e^u} − z` at line 100, and the algebraically equivalent `1 − z e^{−e^u}` at line 86.
- Principal `std::tgamma(s)` is taken at line 173. The 9-sample `s` values are positive and off the non-positive integer poles of `Γ`.
- Cut refusal at lines 164–166 uses the principal real cut `[1, ∞)`. None of the scoped samples lies on that cut.

### 2.3 Coupling among `U`, `N`, and `h`

Default coarse mesh: `N = 512`, `h = 0.025`, so `U = 12.8`. Default fine mesh: `N = 1024`, `h = 0.0125`, so `U = 12.8` again. The fine call at lines 188–189 doubles `N` and halves `h`, which holds `U` fixed. Coarse nodes = `2N+1 = 1025`. Fine nodes = `2049`. Pair cost = 3074, matching the recorded comparison.

Because `U = N h`, changing only one of `sinc_N` or `sinc_h` changes the truncation:

- Halving `sinc_h` while leaving `sinc_N = 512` shrinks `U` to `6.4`. The recorded comparison classifies that as a truncation failure, sample 7 residual `1.297754e-04`.
- Raising `U` at fixed `h = 0.025` requires a larger `N`. The recorded `U=20`, `h=0.025` probe is the pair `N = 800` coarse and `N = 1600`, `h = 0.0125` fine, still with `U = N h`.
- `mellin_convergence` does not depend on `U`. It only compares the coarse and fine sums at the current `U`.

Default `U=12.8` is therefore an emergent product of the two policy fields, not an independently stored bound.

Adjacent source fact only: `evaluate_polylog_rpa` consumes `PolylogPolicy polylog_policy{}` (`simulator/src/engine/PolyLogRPA.hpp` line 41; `simulator/src/engine/PolyLogRPA.cpp` line 57), so production PolyLog-RPA currently uses the same default `sinc_N=512`, `sinc_h=0.025` pair. A later order would need an explicit decision on whether that default pair changes. That decision is outside this review.

---

## 3. `U=12.8` versus `U=20` reconciliation

Recorded source: [`polylog_4step_quadrature_comparison_note.md`](polylog_4step_quadrature_comparison_note.md). Sample identities from `simulator/tests/test_polylog_precision.cpp` lines 37–46. Default contour `δ = ∓0.30` as in §2.2. No residual in this section was remeasured.

### 3.1 Sample 7 primary, `s=0.058`, `z=2+0.01i`

| Quantity | Recorded value | Notes |
|----------|---------------:|-------|
| HEAD sinc \|eval − Li_hp\| at `U=12.8`, `h=0.025` | `1.899699e-07` | recorded comparison figure |
| HEAD sinc at `U=20`, `h=0.025` | `2.838986e-08` | recorded `U=20` probe; assignment rounding `2.84e-08` |
| HEAD sinc at `U=16`, `h=0.025` | `4.053462e-08` | recorded intermediate probe |
| HEAD sinc at `U=12.8`, `h=0.0125` | `1.588367e-07` | mesh refinement at fixed `U` |
| GL \|eval − Li_hp\| at `U=12.8` | `1.485649e-07` | recorded comparison figure |
| GL at `U=20` | `7.305426e-11` | recorded GL `U=20`; assignment rounding `7.31e-11` |
| GL at `U=16` / `U=24` | `5.030002e-09` / `1.063925e-12` | recorded GL U ladder |
| remaining h-mesh floor, HEAD mesh | `\|fine−coarse\|=1.290033e-07` | same order as the HEAD residual |
| `U=6.4` truncation failure | `1.297754e-04` | `sinc_N=512`, `sinc_h=0.0125`; not a refinement |

Omitted next-order tail scale `exp(-U(s+1))` at `s=0.058`, `s+1=1.058`:

| U | `exp(-U(s+1))` |
|--:|---------------:|
| 12.8 | `1.314045514991e-06` |
| 16 | `4.449006193584e-08` |
| 20 | `6.461431773106e-10` |
| 24 | `9.384140804010e-12` |

From `U=12.8` to `U=20`, that scale drops by `2.033675447075e+03`. Recorded movement:

| Path | `U=12.8` | `U=20` | drop factor |
|------|----------:|-------:|------------:|
| GL sample 7 | `1.485649e-07` | `7.305426e-11` | `2.033624e+03` |
| sinc sample 7 | `1.899699e-07` | `2.838986e-08` | `6.691470e+00` |

The GL drop matches the omitted-tail scale drop. The already recorded Li-scale identity `|z/Γ(s) · e^{−U(s+1)} / ((s+1)(1−z)^2)|` recomputes to `1.485646e-07` at `U=12.8` and `7.305227e-11` at `U=20`, matching the recorded GL residuals `1.485649e-07` and `7.305426e-11` to the printed digits of that identity. Intermediate GL drops also track the scale: `U=12.8→16` GL drop `29.54` versus scale drop `29.54`; `U=16→20` GL drop `68.85` versus scale drop `68.85`. Those identity recomputations are analytic bookkeeping from the sample literals and the coded `U` values. They are not new residual measurements.

The sinc drop does not match that scale. After `U=20`, the sinc residual remains about `389` times the GL residual. Mesh refinement at fixed `U=12.8` only reduces the sinc residual from `1.899699e-07` to `1.588367e-07`. The remaining floor at the HEAD mesh is the recorded `|fine−coarse|=1.290033e-07`. Raising `U` on the sinc path lowers sample 7, and it does not remove the mesh contribution.

### 3.2 Samples 1, 2, and 8 secondary

Sinc `|eval − Li_hp|` from the recorded U/mesh probes, default `δ`:

| # | s | z | U=12.8, h=0.025 | U=12.8, h=0.0125 | U=16, h=0.025 | U=20, h=0.025 |
|---|---|---|----------------:|-----------------:|--------------:|--------------:|
| 1 | 0.058 | -3+0.5i | `3.508549e-09` | `9.936429e-09` | `1.301036e-08` | `1.067712e-08` |
| 2 | 0.754 | 4+0.01i | `7.256572e-10` | `2.080901e-10` | `6.195990e-11` | `3.028900e-12` |
| 8 | 0.754 | 4-0.01i | `7.256572e-10` | `2.080901e-10` | `6.195990e-11` | `3.028900e-12` |

GL U probes were recorded for sample 1; samples 2 and 8 were recorded at GL `U=12.8` only:

| # | GL U=12.8 | GL U=16 | GL U=20 | GL U=24 |
|---|----------:|--------:|--------:|--------:|
| 1 | `1.390404e-08` | `4.707516e-10` | `6.834871e-12` | `9.728571e-14` |
| 2 | `3.689652e-11` | not recorded | not recorded | not recorded |
| 8 | `3.689652e-11` | not recorded | not recorded | not recorded |

`exp(-U(s+1))` at `s=0.754`, `s+1=1.754`: `U=12.8` gives `1.776510292114e-10`; `U=20` gives `5.820356347168e-16`; drop factor `3.052236299894e+05`. The already recorded omitted Li-scale for sample 1 at `U=12.8` recomputes to `1.390403e-08`, matching recorded GL `1.390404e-08`. Sample 2/8 Li-scale at `U=12.8` recomputes to `3.689316e-11`, matching recorded GL `3.689652e-11`.

Secondary readings:

- Sample 1 on GL tracks the omitted-tail scale, as sample 7 does. Recorded GL sample 1 drops `U=12.8→20` by `2.034280e+03`, matching the `s=0.058` scale drop.
- Sample 1 on the HEAD sinc path is the case where raising `U` did not reduce the residual. `U=12.8` residual `3.508549e-09` becomes `1.301036e-08` at `U=16` and `1.067712e-08` at `U=20`. Mesh refinement at fixed `U=12.8` also raises that residual, to `9.936429e-09`. HEAD sinc sample 1 at `U=12.8` sits below the GL `U=12.8` floor `1.390404e-08`, so the sinc residual is not tail-floor limited at the default mesh. Raising `U` on sinc does not improve this row.
- Samples 2 and 8 show secondary `U` sensitivity on the sinc path: `7.256572e-10` at `U=12.8` falls to `3.028900e-12` at `U=20`, a drop of `2.395778e+02`. That drop is far smaller than the `s=0.754` scale drop `3.05e+05`. Mesh refinement at fixed `U` also helps, `7.256572e-10` to `2.080901e-10`. GL at `U=12.8` is already `3.689652e-11`, below the HEAD sinc residual, so the default sinc residual on these rows is not equal to the GL tail floor. Recorded GL U=20 figures for samples 2 and 8 are absent; none were invented.

Raising `U` reduced every recorded sinc residual in this table except sample 1. Samples 2 and 8 reduced; sample 7 reduced; sample 1 increased.

### 3.3 Remaining h-mesh floor

At the HEAD mesh, sample 7 `|fine−coarse|=1.290033e-07`. That difference is the same order as the HEAD residual `1.899699e-07`. The `1e-6` gate at `simulator/src/core/ComplexPolylogarithm.cpp` lines 193–196 is not the binding cap: the recorded difference is inside `1e-6 * (1+|fine|)`, and the fine value is still returned. After the recorded `U=20` sinc probe, the sample 7 residual `2.838986e-08` remains far above the GL `U=20` residual `7.305426e-11`. The recorded comparison did not print `|fine−coarse|` at `U=20`; that floor at the raised `U` is unmeasured here. The HEAD-mesh floor `1.290033e-07` remains the recorded mesh diagnostic for the default pair.

Restoration-term impact in this scope: the coded restoration at lines 146–148 already restores the leading left tail. The remaining `U=12.8` floor on the quadrature-accurate GL path is the omitted next-order correction after that restoration, visible as sample 7 GL `1.485649e-07`. Raising `U` to 20 with the same restoration reduces that omitted correction. On the sinc path, restoration is unchanged across the recorded probes; the residual movement is the combination of omitted-tail reduction and the remaining h-mesh error.

---

## 4. Patch-scoping boundaries, no edits

This review does not open or execute a patch. It does not edit `simulator/src/core/ComplexPolylogarithm.hpp`, `simulator/src/core/ComplexPolylogarithm.cpp`, or the named tests.

A separately authorized later left-tail order on those two source files would need to verify, without assuming a patch design here:

**h versus U joint measurement.** `U` is `N * h` at line 126. A later change that increases `U` by raising `sinc_N` at fixed `sinc_h` lengthens the node interval. A change that decreases `sinc_h` without raising `sinc_N` shrinks `U` and is the recorded truncation failure. A change that halves `h` and doubles `N` is already the fine rung and keeps `U=12.8`. The recorded sample-7 figures show that `U=20` at `h=0.025` lowers the sinc residual only to `2.838986e-08`, while GL at the same `U` reaches `7.305426e-11`. Any later order would need to measure both levers, `U` and `h`, on sample 7 and on sample 1, where raising `U` on the current sinc path did not reduce the residual.

**`|fine−coarse|` gate behavior.** The gate at lines 193–196 is a pass/fail check at `mellin_convergence=1e-6`. It does not cap the returned fine sum. At the HEAD mesh, sample 7 `|fine−coarse|=1.290033e-07` passes the gate and remains comparable to the residual. A later left-tail change would need to remeasure `|fine−coarse|` after any `U` or `h` change, confirm that both meshes still succeed, and confirm that a smaller omitted-tail error does not leave the gate hiding a remaining mesh residual. The gate threshold itself is not a residual target.

**Regression scope.** `PolyLogPrecisionTest` (`simulator/tests/CMakeLists.txt` line 55; body `simulator/tests/test_polylog_precision.cpp` lines 37–65) asserts that every 9-sample `|eval − reference| / |reference|` is `< 1e-6`. A later Mellin change must keep those nine points inside that gate, including sample 7, and must not break the `τ=0` finite check at lines 84–101. `CliDispersionPolyLogContract` (`simulator/tests/CMakeLists.txt` lines 80–84; body `simulator/tests/test_cli_dispersion_polylog.cpp`) checks CLI layout, PolyLog quarantine, and Zeta byte identity; a later Mellin change must keep `--pathway polylog-rpa --scalar-diagnostic` successful and must not alter the Zeta scalar bytes. `CliGammaSweepContract` (`simulator/tests/CMakeLists.txt` lines 93–97; body `simulator/tests/test_cli_gamma_sweep_contract.cpp` lines 142–151) requires that `--pathway polylog-rpa` gamma-sweep still refuse and write none of the sweep files. This review did not run those tests.

**FP256 NO-GO and Q-μ HOLD.** FP256 stays NO-GO. The remaining gap is algorithmic, not an FP64 floor. Q-μ remains on `HOLD`. `T_min` stays `"not_established"` for all three species. This note does not lift HOLD, does not set `allow_promote=1`, and does not authorize FP256.

---

## 5. Governance

| Item | Value |
|------|-------|
| Prior notes | Unedited, including [`q_mu_scoping_audit_note.md`](q_mu_scoping_audit_note.md), [`polylog_9sample_error_decomposition_note.md`](polylog_9sample_error_decomposition_note.md), and [`polylog_4step_quadrature_comparison_note.md`](polylog_4step_quadrature_comparison_note.md) |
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

## 6. Fact / Inference / Proposal

**Fact.** At HEAD `f8022849e6d8232de66c1949b5c2408867d23fd0` with parent `87e309cf9f79ba63ea906f140123564583067dba`, the PolyLog sources and the three named tests are identical to that parent. `U` is computed as `N * h` at `simulator/src/core/ComplexPolylogarithm.cpp` line 126 and is not a `PolylogPolicy` field. Default `sinc_N=512` and `sinc_h=0.025` give `U=12.8`; the fine call at lines 188–189 keeps that `U`. Restoration is lines 146–148: `tail = exp((-U+iδ)s) / (s(1-z))`, then `integral += tail`. Delta rule is lines 180–183: `Im z > 0` gives `δ = -0.30`; `Im z < 0` gives `δ = +0.30`. Setting `sinc_N=512`, `sinc_h=0.0125` shrinks `U` to `6.4` and is a truncation failure: sample 7 residual `1.297754e-04`. Recorded sample 7 sinc residual is `1.899699e-07` at `U=12.8`, `h=0.025`, and `2.838986e-08` at `U=20`, `h=0.025`. Recorded GL sample 7 residual is `1.485649e-07` at `U=12.8` and `7.305426e-11` at `U=20`. Recorded sample 7 `|fine−coarse|=1.290033e-07` at the HEAD mesh. Recorded sinc sample 1 residual rises from `3.508549e-09` at `U=12.8` to `1.067712e-08` at `U=20`. Recorded sinc samples 2 and 8 fall from `7.256572e-10` to `3.028900e-12`. `exp(-U(s+1))` at `s=0.058` drops by `2.033675e+03` from `U=12.8` to `U=20`; the recorded GL sample 7 drop is `2.033624e+03`; the recorded sinc sample 7 drop is `6.691470`. This documentation commit did not rerun the quadrature comparison. The ladder-log hash matches the lock. Dual-Res was not re-checked. Keldysh was not opened. This note does not lift HOLD, does not set `T_min`, and does not authorize FP256.

**Inference.** The coded restoration already supplies the leading left tail. On a quadrature-accurate GL path, the remaining sample-7 and sample-1 `U=12.8` residuals track the omitted next-order scale `exp(-U(s+1))`, and raising `U` to 20 reduces those GL residuals with that scale. On the default sinc path, sample 7 is limited by both that omitted tail and a mesh error of the same order as `|fine−coarse|=1.290033e-07`; raising `U` to 20 lowers the sinc residual but leaves it far above the GL `U=20` floor. Sample 1 on the sinc path is not tail-floor limited at the default mesh, and raising `U` did not reduce that residual. Samples 2 and 8 show secondary `U` sensitivity, with a sinc drop much smaller than the `s=0.754` tail-scale drop, consistent with a mesh contribution sitting above the GL `U=12.8` residual. These readings are algorithm observations only. None of them is a `T_min`, a HOLD lift, or an FP256 authorization.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Keep `allow_promote=0`, Option C flag only, Q2/Q4/Option B non-adopted, and the ion `fd_only` draft non-adopted. Keep FP256 NO-GO. Do not patch `simulator/src/core/ComplexPolylogarithm.hpp` or `simulator/src/core/ComplexPolylogarithm.cpp` from this note. If a later directive authorizes a left-tail order, that order would need the `h` versus `U` trade-off, the post-change `|fine−coarse|` remeasurement, sample 1 sinc non-improvement, and the three named regression tests in §4, still without editing those tests from this review. Do not push this branch from this note.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not edit prior notes, `simulator/src/**`, or `simulator/tests/**`.
- Does not rerun the quadrature comparison, CTest, or the 9-sample test.
- Does not authorize FP256 or an algorithm patch.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
