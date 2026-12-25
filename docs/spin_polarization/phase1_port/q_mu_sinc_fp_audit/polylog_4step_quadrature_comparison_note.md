# PolyLog 4-step quadrature comparison

**Status:** `Q_MU_POLYLOG_4STEP_QUADRATURE_COMPARISON_NOTE`. **Documentation only.** Records the already-completed out-of-repository 4-step PolyLog quadrature comparison. No code, test, data, figure, quadrature, or tolerance draft is changed. Prior notes stay unedited. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`. FP256 stays NO-GO. This note does **not** lift HOLD, does **not** set `T_min`, and does **not** authorize FP256. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`polylog_9sample_error_decomposition_note.md`](polylog_9sample_error_decomposition_note.md) · [`q_mu_scoping_audit_note.md`](q_mu_scoping_audit_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-26<br>
**Baseline HEAD (parent / pre-commit):** `87e309cf9f79ba63ea906f140123564583067dba`

---

## 1. Result

- **Branch-cut hypothesis refuted as the primary bottleneck.** `evaluate_polylog_reference` stays within `2.81e-15` of 50-digit `Li_hp` across all 9 samples. Measured max `|ref − Li_hp|` is `2.806780e-15`.
- **Sample 7 `abs=1.899699e-07` and `rel=9.140814e-08` is primarily driven by Mellin left-tail truncation at `U=12.8`.** A sinc mesh contribution of the same order sits on the HEAD path: `|fine − coarse|=1.29e-07`.
- **This documentation commit did not rerun the quadrature comparison.** Figures below are the already-completed out-of-repository measurements. No prototype, mpmath run, or binary was executed from this note.
- **This note does not lift HOLD, does not set `T_min`, does not set `allow_promote=1`, and does not authorize FP256.**

---

## 2. Samples and independent `Li_hp`

The 9 `(s,z)` pairs are those in `simulator/tests/test_polylog_precision.cpp`. Near-cut priority: samples 2, 3, 6, 7, and 8. Eight samples take the Mellin path. Sample 5 takes the series path.

| # | s | z | HEAD path | δ |
|---|---|---|-----------|---|
| 1 | 0.058 | -3+0.5i | Mellin | -0.30 |
| **2** | 0.754 | 4+0.01i | Mellin | -0.30 |
| **3** | 1.5336 | 6+0.02i | Mellin | -0.30 |
| 4 | 2.4577 | 0.9-0.8i | Mellin | +0.30 |
| 5 | 0.5 | 0.5 | series | n/a |
| **6** | 1.5336 | 1.2+0.05i | Mellin | -0.30 |
| **7** | 0.058 | 2+0.01i | Mellin | -0.30 |
| **8** | 0.754 | 4-0.01i | Mellin | +0.30 |
| 9 | 1.2 | -1.5+0.25i | Mellin | -0.30 |

Independent `Li_hp` was mpmath 1.3.0 `polylog(s,z)` at 50 decimal digits, principal branch, cut `[1, ∞)`. Samples 1–4 match the archived 30-digit anchors to `< 4e-17`. An independent z=1 Jonquière expansion at the same precision agrees with mpmath to `< 2e-17` on all 9 samples.

`Li_hp`, 30+ digits:

| # | Li_hp |
|---|-------|
| 1 | -0.790979836238166697472456077858 + 0.035216468923048366556644854332 i |
| 2 | -1.559823147006900082490453969935 + 2.373962830424436769047166776051 i |
| 3 | -0.250954024552454710156102031968 + 4.824282544055534199859579541737 i |
| 4 | 0.782703603013161902534967880579 - 1.108748049641145697723686102369 i |
| 5 | 0.806126723042852261324757813215 |
| 6 | 2.171743438844059574060749465947 + 1.389568719977408497509001476703 i |
| 7 | -2.060025740625330400130651093421 + 0.274700141685662414184846664512 i |
| 8 | -1.559823147006900082490453969935 - 2.373962830424436769047166776051 i |
| 9 | -0.974566912243133943973494690822 + 0.111198391867082496528122992589 i |

Archived baseline, prior evaluator-versus-reference only: `max_abs=1.899699e-07`, `max_rel=9.140814e-08`. Those figures are not `Li_hp` gaps.

---

## 3. Step 1. Sinc baseline, current HEAD evaluator

HEAD `evaluate_complex_polylog` and `evaluate_polylog_reference` on all 9 samples. Mellin cost is the HEAD pair: coarse 1025 nodes + fine 2049 nodes = **3074** integrand evaluations. Sample 5 series cost is 37 terms. An out-of-repository replica of the HEAD Mellin sum matched the HEAD Mellin values to 0 on the eight Mellin samples.

| # | \|eval − Li_hp\| | \|ref − Li_hp\| | rel eval | rel ref | \|eval − ref\| | \|fine − coarse\| | cost |
|---|-----------------:|----------------:|---------:|--------:|---------------:|------------------:|-----:|
| 1 | 3.508549e-09 | 1.666780e-15 | 4.431310e-09 | 2.105148e-15 | 3.508548e-09 | 4.866371e-08 | 3074 |
| **2** | 7.256572e-10 | 1.195747e-15 | 2.554632e-10 | 4.209555e-16 | 7.256584e-10 | 2.071083e-09 | 3074 |
| **3** | 8.029762e-14 | 1.019049e-15 | 1.662200e-14 | 2.109481e-16 | 8.037164e-14 | 2.418497e-13 | 3074 |
| 4 | 1.110223e-15 | 1.294731e-15 | 8.180345e-16 | 9.539840e-16 | 1.616509e-15 | 1.694682e-15 | 3074 |
| 5 | 1.165623e-12 | 1.110223e-16 | 1.445955e-12 | 1.377231e-16 | 1.165734e-12 | n/a series | 37 |
| **6** | 4.814199e-13 | 4.440892e-16 | 1.867236e-13 | 1.722445e-16 | 4.811095e-13 | 1.173836e-12 | 3074 |
| **7** | **1.899699e-07** | 1.777224e-15 | **9.140814e-08** | 8.551498e-16 | **1.899699e-07** | **1.290033e-07** | 3074 |
| **8** | 7.256572e-10 | 1.195747e-15 | 2.554632e-10 | 4.209555e-16 | 7.256584e-10 | 2.071083e-09 | 3074 |
| 9 | 2.129757e-12 | 2.806780e-15 | 2.171249e-12 | 2.861462e-15 | 2.129912e-12 | 6.595622e-12 | 3074 |

Newly measured maxima:

- evaluator vs reference: `max_abs=1.899699101e-07`, `max_rel=9.140813714e-08`, both on sample 7. These match the archived prior evaluator-versus-reference figures `1.899699e-07` and `9.140814e-08`.
- evaluator vs `Li_hp`: `max_abs=1.899699118e-07`, `max_rel=9.140813796e-08`, sample 7.
- reference vs `Li_hp`: `max_abs=2.806780e-15`, `max_rel=2.861462e-15`, sample 9.

The recorded ~`1e-7` / ~`1e-8` gap is the evaluator gap against a reference that already agrees with `Li_hp` at ~`1e-15`.

### 3.1 Sensitivity, out of repository, checkout unchanged

δ probes on the replica Mellin sum, `|δ|` in `{0.10, 0.20, 0.25, 0.30, 0.35, 0.40, 0.50}`:

| # | \|eval−Li_hp\| at \|δ\|=0.10 | at 0.30 | at 0.50 |
|---|-----------------------------:|--------:|--------:|
| **2** | 7.270710e-10 | 7.256572e-10 | 7.229007e-10 |
| **3** | 8.062316e-14 | 8.029762e-14 | 8.189391e-14 |
| **6** | 4.878972e-13 | 4.814199e-13 | 4.727256e-13 |
| **7** | 1.913645e-07 | 1.899699e-07 | 1.872744e-07 |
| **8** | 7.270710e-10 | 7.256572e-10 | 7.229007e-10 |
| 1 | 2.345884e-09 | 3.508549e-09 | 6.068250e-09 |

Sample 7 moves by about 2% across that δ range. Near-cut samples 2, 3, 6, and 8 are likewise insensitive to δ about 0.30.

U and mesh probes on the replica, default δ:

| # | U=12.8, h=0.025 | U=12.8, h=0.0125 | U=16, h=0.025 | U=20, h=0.025 | U=9.6, h=0.025 |
|---|----------------:|-----------------:|--------------:|--------------:|---------------:|
| **2** | 7.256572e-10 | 2.080901e-10 | 6.195990e-11 | 3.028900e-12 | 1.761341e-08 |
| **3** | 8.029762e-14 | 2.166614e-14 | 1.807312e-15 | 2.669734e-15 | 1.370618e-11 |
| **6** | 4.814199e-13 | 1.936249e-13 | 1.734224e-15 | 9.930137e-16 | 3.898433e-10 |
| **7** | 1.899699e-07 | 1.588367e-07 | 4.053462e-08 | **2.838986e-08** | 4.437572e-06 |
| **8** | 7.256572e-10 | 2.080901e-10 | 6.195990e-11 | 3.028900e-12 | 1.761341e-08 |
| 1 | 3.508549e-09 | 9.936429e-09 | 1.301036e-08 | 1.067712e-08 | 3.914606e-07 |

HEAD `PolylogPolicy` probes, still without editing the checkout, reproduced the same U/mesh movement on the Mellin samples. Sample 5 stayed on the series path. Setting `sinc_N=512`, `sinc_h=0.0125` shrinks U to 6.4 and is a truncation failure, not a refinement: sample 7 residual `1.297754e-04`.

On sample 7, `|fine−coarse|=1.290033e-07` (`1.29e-07`) is the same order as the residual `1.899699e-07`. The `1e-6` guard is not the binding cap, and the h versus h/2 difference is not already well below the recorded residual. Raising U to 20 lowers sample 7 to `2.84e-08`.

---

## 4. Step 2. Segmented Gauss–Legendre and Clenshaw–Curtis

Same Mellin integrand, contour `Im u = δ`, `U=12.8`, left-tail restoration as in HEAD. Uniform panels. Clustered panels densify `Re u` around the nearest Mellin pole `u = log(Log z)`.

| # | GL 128×16 \|eval−hp\| | GL cost | CC 128×16 \|eval−hp\| | CC cost | GL clustered \|eval−hp\| | clustered cost |
|---|----------------------:|--------:|----------------------:|--------:|-------------------------:|---------------:|
| 1 | 1.390404e-08 | 2048 | 1.390404e-08 | 2176 | 1.390404e-08 | 1312 |
| **2** | 3.689652e-11 | 2048 | 3.689352e-11 | 2176 | 3.689864e-11 | 1312 |
| **3** | 9.016761e-15 | 2048 | 5.551115e-16 | 2176 | 1.349743e-14 | 1312 |
| 4 | 3.695559e-15 | 2048 | 9.420555e-16 | 2176 | 2.710400e-15 | 1312 |
| 5 | 3.450710e-09 | 2048 | 3.450710e-09 | 2176 | 3.450711e-09 | 1312 |
| **6** | 1.049827e-13 | 2048 | 1.039899e-13 | 2176 | 1.039920e-13 | 1312 |
| **7** | **1.485649e-07** | 2048 | 1.485649e-07 | 2176 | 1.485649e-07 | 1312 |
| **8** | 3.689652e-11 | 2048 | 3.689352e-11 | 2176 | 3.689864e-11 | 1312 |
| 9 | 6.834263e-14 | 2048 | 6.887727e-14 | 2176 | 6.835094e-14 | 1312 |

Doubling panels from 64×16 to 128×16 does not move sample 7. Clustered near-pole partitioning does not move sample 7. Near-cut breakdown is not observed: GL residuals on samples 2, 3, 6, and 8 are smaller than the HEAD sinc residuals.

The GL sample-7 residual `1.485649e-07` equals the omitted left-tail scale at `U=12.8`, `|z/Γ(s) · e^{−U(s+1)} / ((s+1)(1−z)^2)| = 1.485646e-07`. The same identity holds for sample 1: GL `1.390404e-08` versus scale `1.390404e-08`. Raising U on GL tracks that scale. Raising GL U to 20 lowers sample 7 to `7.31e-11`.

| # | GL U=12.8 | GL U=16 | GL U=20 | GL U=24 |
|---|----------:|--------:|--------:|--------:|
| 1 | 1.390404e-08 | 4.707516e-10 | 6.834871e-12 | 9.728571e-14 |
| 7 | 1.485649e-07 | 5.030002e-09 | **7.305426e-11** | 1.063925e-12 |

---

## 5. Step 3. DE / tanh-sinh

Tanh-sinh on the truncated Mellin interval `[-U,U]`, plus the same left-tail restoration. End-weight damping is present: mapped endpoint weights fall below `1e-20`. That damping does not by itself control the near-cut oscillatory phase.

A coarse first prototype with h=0.08 to 0.12 was under-resolved and is not used as the method result. The completed tanh-sinh figures below use smaller t-steps.

| # | TS h=0.008, U=12.8 | cost | TS h=0.006, U=12.8 | cost | TS U=20, h=0.008 | sinh-sinh h=0.03 | cost |
|---|-------------------:|-----:|-------------------:|-----:|-----------------:|-----------------:|-----:|
| 1 | 1.390404e-08 | 981 | not rerun | n/a | 1.051502e-12 | 2.604418e-01 | 105 |
| **2** | 3.589193e-05 | 981 | **7.042415e-07** | 1307 | 2.509110e-03 | 8.593891e-07 | 105 |
| **3** | 7.183705e-05 | 981 | 1.402142e-06 | 1307 | 5.075713e-03 | 1.239174e-11 | 105 |
| 4 | 3.140185e-16 | 981 | not rerun | n/a | 1.484212e-11 | 3.308049e-11 | 105 |
| 5 | 3.450711e-09 | 981 | not rerun | n/a | 6.972201e-14 | 8.604371e-05 | 105 |
| **6** | 2.901616e-09 | 981 | 2.798963e-12 | 1307 | 5.591433e-06 | 4.411555e-12 | 105 |
| **7** | 3.386893e-06 | 981 | **1.547461e-07** | 1307 | 2.446254e-04 | 6.903674e-01 | 105 |
| **8** | 3.589193e-05 | 981 | **7.042415e-07** | 1307 | 2.509110e-03 | 8.593891e-07 | 105 |
| 9 | 6.964266e-14 | 981 | not rerun | n/a | 2.861584e-12 | 6.005225e-11 | 105 |

Oscillatory degradation is present on samples 2, 3, and 8. At h=0.006, sample 7 is `1.547461e-07`; samples 2 and 8 stay near `7.04e-07`.

Phase probe on the HEAD contour, max node-to-node jump of the integrand: sample 7 `9.413277e-02` at h=0.0125, versus sample 3 `2.948124e-02` and sample 1 `1.912965e-03`. Near-cut samples 2, 3, 7, and 8 need a much smaller tanh-sinh step than samples 4 and 9. Raising U to 20 at fixed t-step undersamples the mapped interval and makes the near-cut residuals worse.

Infinite-line sinh-sinh, with HEAD right-tail zeroing and no left-tail restoration, reaches ~`1e-11` on samples 3, 4, 6, and 9, stalls near `8.6e-07` on samples 2 and 8, and fails on the small-s samples 1 and 7. That failure is a prototype limitation on the slowly decaying left tail at `s=0.058`, not a `Li_hp` measurement.

Tanh-sinh at h=0.006 brings sample 7 to `1.547461e-07`, the same order as HEAD sinc, and does not beat steps 1–2 on the worst sample. On samples 2 and 8 it remains worse than sinc at the tested steps.

---

## 6. Step 4. Contour shift, steepest-descent, Hankel

Three out-of-repository prototypes.

**Branch-aware Mellin contour shift** with clustered GL, `|δ|` in `{0.20, 0.30, 0.45, 0.60}`, cost 1248:

| # | \|δ\|=0.20 | \|δ\|=0.30 | \|δ\|=0.45 | \|δ\|=0.60 |
|---|----------:|----------:|----------:|----------:|
| **2** | 3.689877e-11 | 3.689854e-11 | 3.689902e-11 | 3.690152e-11 |
| **3** | 1.510923e-14 | 1.515292e-14 | 1.172758e-14 | 1.156552e-14 |
| **6** | 1.054504e-13 | 1.050475e-13 | 1.069363e-13 | 1.085333e-13 |
| **7** | 1.485649e-07 | 1.485649e-07 | 1.485649e-07 | 1.485649e-07 |
| **8** | 3.689877e-11 | 3.689854e-11 | 3.689902e-11 | 3.690152e-11 |

Shifting δ does not reduce the sample-7 residual beyond steps 1–3. **Delta shift leaves sample 7 at the GL floor.**

**Steepest-descent-style return** of the right tail from `Im u = δ` toward the real axis after `Re u = 4`, cost 896: sample 7 `1.485649e-07`, sample 2 `3.689899e-11`, sample 3 `1.435068e-14`, sample 6 `1.056074e-13`, sample 8 `3.689899e-11`. No reduction of the worst residual beyond the `U=12.8` GL floor. **Steepest-descent return leaves sample 7 at the GL floor.**

**Hankel / t-plane bypass** of `Li_s(z) = z/Γ(s) ∫_0^∞ t^{s−1}/(e^t − z) dt`. Near-cut poles use a semicircle into the half-plane opposite `Im z`, with radius `min(0.20, 0.45 Re Log z)` so the arc stays in `Re t > 0`. For `s < 2`, `t = v^{1/s}` near t=0. mpmath quadrature of the same bypass recovers samples 2, 3, and 8 to ~`1e-16`, so the contour identity is available. The C++ prototype:

| # | Hankel \|eval − Li_hp\| | cost | vs HEAD sinc |
|---|------------------------:|-----:|--------------|
| 1 | 5.358628e-15 | 5120 | smaller |
| **2** | 2.792658e-13 | 5504 | smaller |
| **3** | 5.195947e-10 | 5504 | larger than HEAD `8.029762e-14` |
| 4 | 1.401181e-13 | 5120 | larger |
| 5 | 4.218847e-15 | 5120 | smaller than HEAD series |
| **6** | 6.104040e-11 | 5504 | larger than HEAD `4.814199e-13` |
| **7** | **4.490574e-15** | **5504** | far smaller than `1.899699e-07` |
| **8** | 2.795029e-13 | 5504 | smaller |
| 9 | 1.368260e-11 | 5120 | larger |

Hankel C++ sample 7 is `4.49e-15` at 5504 evaluations. Prototype incompleteness remains on sample 3 at `5.20e-10` and sample 6 at `6.10e-11`. Because mpmath already attains ~`1e-16` on sample 3 with the same bypass, the remaining sample-3 and sample-6 C++ gaps are recorded as prototype incompleteness, not as a completed method comparison. No missing Hankel number was invented.

Contour deformation therefore can remove the recorded worst residual. It does not, in the completed C++ runs, uniformly beat the current evaluator on every near-cut sample.

---

## 7. Branch-cut hypothesis verdict

**Refuted as the primary bottleneck** of the recorded 9-sample maximum.

The worst row is near-cut sample 7, so a cut-only reading is available. The controlled measurements separate the causes:

- `evaluate_polylog_reference` matches `Li_hp` to `≤ 2.81e-15` on all 9 samples, including the near-cut rows. The reference is not the bottleneck.
- Near-cut samples 2, 3, 6, and 8 have HEAD residuals `7.26e-10`, `8.03e-14`, `4.81e-13`, and `7.26e-10`, all far below `9.14e-08`.
- Sample 7 residual is almost unchanged when `|δ|` moves from 0.10 to 0.50, and unchanged under near-pole panel clustering.
- Sample 7 residual falls when U rises, and the GL residual equals the omitted left-tail scale.

Primary bottleneck: Mellin left-tail truncation at the coded `U=12.8` on the small-s sample with `|1−z|≈1`. Secondary on the HEAD sinc path: mesh error of the same order as `|fine−coarse|`. Singular-term splitting is already the reference method and is not the bottleneck. The evaluator Mellin path does not use that splitting; that fact does not make the reference the source of `9.14e-08`.

---

## 8. FP256 NO-GO re-check

Prior gate: FP256 stays NO-GO unless all of the following hold.

| Gate clause | Measured | Holds? |
|-------------|----------|--------|
| Reference gap far below `1e-8` relative on all 9 samples | max \|ref−Li_hp\| rel `2.861462e-15` | yes |
| Evaluator gap stays near the recorded size after mesh, U, and δ refinements | mesh: sample 7 `1.90e-07` → `1.59e-07`; U=20: `2.84e-08`; δ: stays ~`1.87e-07` to `1.91e-07` | no, U refinement moves the gap |
| \|fine−coarse\| already well below the recorded residual | sample 7 `1.290033e-07` versus residual `1.899699e-07` | no |

**FP256 stays NO-GO.** The reference is already accurate enough. The remaining gap is algorithmic, not an FP64 floor. No physics pass and no `T_min` is claimed.

---

## 9. Governance

| Item | Value |
|------|-------|
| Prior notes | Unedited, including [`q_mu_scoping_audit_note.md`](q_mu_scoping_audit_note.md) and [`polylog_9sample_error_decomposition_note.md`](polylog_9sample_error_decomposition_note.md) |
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

## 10. Fact / Inference / Proposal

**Fact.** At HEAD `87e309cf9f79ba63ea906f140123564583067dba` with parent `f12e418d794971190e1fa8bc44f347350b0ba6e5`, the 9 samples match `simulator/tests/test_polylog_precision.cpp`. mpmath `Li_hp` was obtained at 50 digits in the already-completed out-of-repository comparison. This documentation commit did not rerun that comparison. HEAD evaluator versus reference recovers sample 7 as the worst row, with `max_abs=1.899699101e-07` and `max_rel=9.140813714e-08`, matching the archived prior evaluator-versus-reference figures. Evaluator versus `Li_hp` on that row is `1.899699118e-07` abs and `9.140813796e-08` rel. Reference versus `Li_hp` is at most `2.806780e-15` abs. HEAD Mellin cost is 3074 evaluations. Sample 7 `|fine−coarse|=1.290033e-07`. δ variation about 0.30 leaves sample 7 near `1.90e-07`. Raising U to 20 lowers the HEAD-style sample-7 residual to `2.84e-08`. GL at `U=12.8` gives sample 7 `1.485649e-07`, equal to the omitted left-tail scale, and that GL residual falls with U: GL U=20 gives `7.305426e-11`. Tanh-sinh needs a small step on near-cut samples and does not beat the `U=12.8` floor on sample 7 at the tested steps: h=0.006 sample 7 is `1.547461e-07`, and samples 2 and 8 stay near `7.042415e-07`. Hankel C++ reaches `4.490574e-15` on sample 7 at 5504 evaluations and remains incomplete relative to HEAD on samples 3 (`5.195947e-10`) and 6 (`6.104040e-11`). Delta shift and steepest-descent return leave sample 7 at the GL floor. The ladder-log hash matches the lock. Dual-Res was not re-checked. Keldysh was not opened. The quadrature comparison was not rerun. This note does not lift HOLD, does not set `T_min`, and does not authorize FP256.

**Inference.** The recorded gap is an evaluator gap, not a reference gap. The primary measured cause on the worst sample is left-tail truncation at `U=12.8`, with a sinc mesh contribution of comparable size. The branch-cut hypothesis does not explain why samples 2, 3, 6, and 8 are already far below `1e-8` while sample 7 is not, nor why sample 7 ignores δ and tracks U. FP256 is not indicated. Hankel shows the sample-7 value is reachable at ~`1e-15` by a different contour, which is an algorithm observation only. None of these measurements is a `T_min`, a HOLD lift, or a physics pass.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Keep `allow_promote=0`, Option C flag only, Q2/Q4/Option B non-adopted, and the ion `fd_only` draft non-adopted. Keep FP256 NO-GO. Do not patch `simulator/src/core/ComplexPolylogarithm.cpp` from this note. If a later directive authorizes an algorithm study, the first measured lever is the Mellin left tail and U, not a wider reference tolerance and not FP256. Do not adopt Q2/Q4/Option B from this comparison. Do not push this branch from this note.

---

## 11. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not edit prior notes, `simulator/src/**`, or `simulator/tests/**`.
- Does not rerun the quadrature comparison, CTest, or the 9-sample test.
- Does not authorize FP256 or an algorithm patch.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
