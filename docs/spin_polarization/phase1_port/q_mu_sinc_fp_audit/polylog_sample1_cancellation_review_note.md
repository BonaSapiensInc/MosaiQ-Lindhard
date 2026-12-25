# PolyLog sample-1 cancellation review

**Status:** `Q_MU_POLYLOG_SAMPLE1_CANCELLATION_REVIEW_NOTE`. **Documentation only.** Records the already-completed read-only sample-1 sinc `U=12.8` versus `U=20` review. No code, test, data, figure, quadrature, or tolerance draft is changed. Prior notes stay unedited. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`. FP256 stays NO-GO. This note does **not** lift HOLD, does **not** set `T_min`, and does **not** authorize FP256. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`polylog_mellin_left_tail_restoration_note.md`](polylog_mellin_left_tail_restoration_note.md) · [`polylog_4step_quadrature_comparison_note.md`](polylog_4step_quadrature_comparison_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-26<br>
**Baseline HEAD (parent / pre-commit):** `1d9a1f56891829a2fd05c66a8a34f1786c12729f`

---

## 1. Result

- **Sample 1 takes the Mellin path.** `s=0.058`, `z=-3+0.5i`. `|z| ≈ 3.04`, so `evaluate_complex_polylog` returns at `simulator/src/core/ComplexPolylogarithm.cpp` line 301. Sample 1 `Im z = +0.5` selects `δ = −0.30` at lines 180–183.
- **The recorded sample-1 sinc residual is the fine return at line 197.** Default policy `sinc_N=512`, `sinc_h=0.025` still returns a fine mesh with `h=0.0125`.
- **Raising sinc `U` from `12.8` to `20` at fixed `h=0.025` worsened sample 1 from `3.508549e-09` to `1.067712e-08`, while GL improved from `1.390404e-08` to `6.834871e-12`.**
- **Discretization / `|fine−coarse|` is the supported cause.** At `U=12.8` a fine-mesh contribution `1.622124e-08` cancels against the omitted-tail piece `1.390404e-08` and leaves `3.508549e-09`. At `U=20`, `|fine−coarse|=3.205156e-08`, the residual is `1.067712e-08`, and policy-`h` halving gives `2.664232e-09` then `6.610096e-10`.
- **Restoration / `U` coupling is weaker** as the cause of the sinc worsening. GL tracks that coupling.
- **Binary64 accumulation is weaker:** `2.734488e-16` at `U=12.8` and `9.122469e-16` at `U=20`.
- **This documentation commit did not rerun quadrature, mpmath, CTest, or an ion run.** Figures below are the already-recorded comparison figures and the already-completed out-of-repository sample-1 diagnostics. No recorded residual was remeasured in this commit.
- **This note does not lift HOLD, does not set `T_min`, does not set `allow_promote=1`, and does not authorize FP256.**

---

## 2. Exact symbol and line inventory

Citations below are HEAD `1d9a1f56891829a2fd05c66a8a34f1786c12729f` line numbers, re-read for this note. `git diff` of `simulator/src/core/ComplexPolylogarithm.cpp` is empty between parent `f8022849e6d8232de66c1949b5c2408867d23fd0` and this HEAD. HEAD `1d9a1f5` is a documentation commit only. Every scoped citation re-read at this HEAD matches the file. No line correction was required.

Sample 1 identity is `simulator/tests/test_polylog_precision.cpp` line 38: `{0.058, {-3.0, 0.5}}`.

### 2.1 `simulator/src/core/ComplexPolylogarithm.cpp`

| Symbol | Lines | Role verified |
|--------|------:|---------------|
| `mellin_integrand_complex` | 67–110 | `f(u) = e^{u s} / (e^{e^u} − z)` on `u = x + i δ` |
| right-node zeroing `Re u > 6.5` | 73–75 | integrand forced to `0` |
| ordinary denominator | 100 | `e^{e^u} − z` |
| `mellin_trapezoid` | 114–154 | trapezoid on `Im u = δ`, plus left-tail restoration |
| `U = N * h` | 126 | `const double U = static_cast<double>(N) * h;` |
| restoration formula | 146–148 | `tail = exp((-U+iδ)s) / (s(1-z))`, then `integral += tail` |
| `polylog_sinc_mellin` | 160–198 | cut refuse, `δ`, coarse/fine, guard |
| delta sign rule | 180–183 | `Im z > 0` gives `δ = −0.30` |
| `h` versus `h/2` gate | 193–196 | fail if `|fine − coarse| > mellin_convergence * (1 + |fine|)` |
| returned value | 197 | fine sum |
| Mellin dispatch | 301 | `return polylog_sinc_mellin(s, z, policy);` |

Right-node zeroing, lines 73–75, reconfirmed at this HEAD:

```
    if (u.real() > 6.5) {
        return std::complex<double>{0.0, 0.0};
    }
```

For both `U=12.8` and `U=20`, `Re(+U + i δ) = U > 6.5`, so the coded right endpoint is `0`.

Delta sign rule, lines 180–183:

```
    double delta = 0.0;
    if (std::abs(z.imag()) >= 1.0e-15) {
        delta = (z.imag() > 0.0) ? -0.30 : 0.30;
    }
```

Sample 1 has `Im z = +0.5`, so `δ = −0.30`. `Re z = −3 < 0`. Sample 1 is off the principal cut `[1, ∞)`. The cut refuse at lines 164–166 does not fire.

Default coarse mesh: `N = 512`, `h = 0.025`, so `U = 12.8`. Default fine mesh: `N = 1024`, `h = 0.0125`, same `U`. The `U=20`, `h=0.025` probe is coarse `N=800`, `h=0.025` and fine `N=1600`, `h=0.0125`. Fixed `h=0.025` therefore still returns a `h=0.0125` fine sum. `|fine−coarse|` is line 193. The `1e-6` gate at lines 193–196 does not cap the returned fine value.

---

## 3. Hypothesis ranking

Ranking uses the already-recorded comparison figures in [`polylog_4step_quadrature_comparison_note.md`](polylog_4step_quadrature_comparison_note.md) and [`polylog_mellin_left_tail_restoration_note.md`](polylog_mellin_left_tail_restoration_note.md), plus the already-completed out-of-repository sample-1 diagnostics. This documentation commit did not remeasure those residuals.

| Hypothesis | Rank | Recorded or already-measured figures |
|------------|------|--------------------------------------|
| discretization / `\|fine−coarse\|` | **supported** | cancellation at `U=12.8` between `1.622124e-08` and `1.390404e-08` yielding `3.508549e-09`; `U=20` `\|fine−coarse\|=3.205156e-08`, residual `1.067712e-08`, `h`-halving `2.664232e-09` then `6.610096e-10` |
| restoration / `U` coupling | **weaker** | GL `1.390404e-08` to `6.834871e-12` |
| binary64 accumulation | **weaker** | `2.734488e-16` at `U=12.8`, `9.122469e-16` at `U=20` |

Citations used by every row: integrand lines 67–110, zeroing 73–75, trapezoid 114–154, `U=N*h` line 126, delta lines 180–183, fine return line 197, Mellin dispatch line 301.

### 3.1 Discretization: supported

Recorded sample-1 sinc `|eval − Li_hp|` is `3.508549e-09` at `U=12.8`, `h=0.025` and `1.067712e-08` at `U=20`, `h=0.025`. Recorded sample-1 sinc residual at default `U=12.8` sits below the recorded GL `U=12.8` floor `1.390404e-08`. Raising sinc `U` to 16 and 20 moved that residual to `1.301036e-08` and `1.067712e-08`. Mesh refinement at fixed `U=12.8` also raised the residual, to `9.936429e-09`. Recorded `|fine−coarse|` at `U=12.8` is `4.866371e-08`.

Already-completed sample-1 diagnostics, same restoration as HEAD:

- `U=12.8` omitted Li remainder after restoration: `1.390404e-08`, matching recorded GL `1.390404e-08`.
- `U=12.8` fine-mesh contribution: `1.622124e-08`. That equals `|fine−coarse|/3 = 4.866371e-08 / 3`.
- The two `O(10^{−8})` pieces nearly cancel and leave the recorded `3.508549e-09` residual.
- `U=20` `|fine−coarse|`: `3.205156e-08`. `|fine−coarse|/3 = 1.068385e-08`, matching the returned residual `1.067712e-08` within the remaining omitted-tail scale.
- `U=20` policy-`h` halving: `1.067712e-08 → 2.664232e-09` at policy `h=0.0125`, then `→ 6.610096e-10` at policy `h=0.00625`. That is trapezoid `h²` scaling after the omitted tail has left the `1e-8` scale.

Raising `U` from 12.8 to 20 removes the omitted-tail piece that had been cancelling the `h=0.0125` fine-mesh error. The sinc residual grows to the remaining mesh floor.

### 3.2 Restoration / `U` coupling: weaker

The coded restoration at lines 146–148 is common to the recorded GL path and the sinc path. Recorded GL sample 1 is `1.390404e-08` at `U=12.8` and `6.834871e-12` at `U=20`. That GL movement tracks the omitted-tail scale. Raising `U` makes the leading restoration more accurate on this `Re z < 0` sample. Restoration coupling therefore explains the GL improvement. It does not explain why sinc worsens at fixed `h=0.025`.

### 3.3 Binary64 accumulation: weaker

The `U=12.8 → 20` probe lengthens the returned fine sum from `N=1024` to `N=1600` at the same fine `h=0.0125`. Already-measured `|binary64 fine − 50-dps same-mesh fine|` is `2.734488e-16` at `U=12.8` and `9.122469e-16` at `U=20`. The 50-dps same-mesh residuals remain `3.508549e-09` and `1.067712e-08`. The observed sinc worsening is seven orders above that binary64 mesh difference.

---

## 4. Unmeasured items and later-order boundaries

Still unmeasured for sample 1:

- Compiled HEAD C++ `evaluate_complex_polylog` rerun of the same probes.
- Complex phase of `ref − Li_hp` on sample 1.
- C++ `long double` sum of the same node values.

No patch order is opened by this list. This review does not edit `simulator/src/core/ComplexPolylogarithm.hpp` or `simulator/src/core/ComplexPolylogarithm.cpp`.

If a later directive authorizes a separate patch, that order would need both levers on sample 1: `U`, which controls the omitted tail, and `h`, which controls the residual that remains after `U=20`. Raising `U` at fixed `h=0.025` is not a sample-1 sinc improvement.

FP256 stays NO-GO. The remaining gap is algorithmic, not an FP64 floor. Q-μ remains on `HOLD`. `T_min` stays `"not_established"` for all three species. This note does not lift HOLD, does not set `allow_promote=1`, and does not authorize FP256.

---

## 5. Governance

| Item | Value |
|------|-------|
| Prior notes | Unedited, including [`q_mu_scoping_audit_note.md`](q_mu_scoping_audit_note.md), [`polylog_9sample_error_decomposition_note.md`](polylog_9sample_error_decomposition_note.md), [`polylog_4step_quadrature_comparison_note.md`](polylog_4step_quadrature_comparison_note.md), and [`polylog_mellin_left_tail_restoration_note.md`](polylog_mellin_left_tail_restoration_note.md) |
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

**Fact.** At HEAD `1d9a1f56891829a2fd05c66a8a34f1786c12729f` with parent `f8022849e6d8232de66c1949b5c2408867d23fd0`, `simulator/src/core/ComplexPolylogarithm.cpp` is identical to that parent. Sample 1 is `s=0.058`, `z=-3+0.5i` at `simulator/tests/test_polylog_precision.cpp` line 38. Sample 1 takes the Mellin path at line 301 with `δ=−0.30` from lines 180–183. The integrand is lines 67–110. Right-node zeroing is lines 73–75. The trapezoid is lines 114–154. `U` is `N * h` at line 126. The recorded sinc residual is the fine return at line 197. Scoped citations matched; no line correction was required. Recorded sample-1 sinc `|eval − Li_hp|` is `3.508549e-09` at `U=12.8`, `h=0.025` and `1.067712e-08` at `U=20`, `h=0.025`. Recorded GL sample 1 is `1.390404e-08` at `U=12.8` and `6.834871e-12` at `U=20`. Recorded `|fine−coarse|` at `U=12.8` is `4.866371e-08`. Already-measured `|fine−coarse|` at `U=20`, `h=0.025` is `3.205156e-08`. Already-measured `U=20` `h` refinement gives `2.664232e-09` at policy `h=0.0125` and `6.610096e-10` at policy `h=0.00625`. Already-measured `U=12.8` fine-mesh contribution is `1.622124e-08`. Already-measured `|binary64 − 50-dps|` on the returned fine meshes is `2.734488e-16` and `9.122469e-16`. Compiled C++ rerun, complex phase of `ref − Li_hp`, and C++ `long double` sum remain unmeasured. This documentation commit did not rerun the quadrature comparison. The ladder-log hash matches the lock. Dual-Res was not re-checked. Keldysh was not opened. This note does not lift HOLD, does not set `T_min`, and does not authorize FP256.

**Inference.** Sample 1 at the default sinc mesh is a cancellation of a `1.62e-08` fine-mesh error against a `1.39e-08` omitted-tail error, leaving `3.51e-09`. Raising `U` to 20 removes the omitted-tail piece, which is why GL improves, and leaves the sinc residual equal to the remaining `h=0.0125` mesh error `1.07e-08`. The `U=20` residual then falls by about 4 on each policy-`h` halving. Restoration coupling and binary64 accumulation do not account for the sinc worsening. These readings are algorithm observations only. None of them is a `T_min`, a HOLD lift, or an FP256 authorization.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Keep `allow_promote=0`, Option C flag only, Q2/Q4/Option B non-adopted, and the ion `fd_only` draft non-adopted. Keep FP256 NO-GO. Do not patch `simulator/src/core/ComplexPolylogarithm.hpp` or `simulator/src/core/ComplexPolylogarithm.cpp` from this note. If a later directive authorizes a separate patch, that order would need both levers on sample 1: `U` and `h`. Do not treat a larger `U` at fixed `h=0.025` as a sample-1 sinc improvement. Do not push this branch from this note.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not edit prior notes, `simulator/src/**`, or `simulator/tests/**`.
- Does not rerun the quadrature comparison, CTest, or the 9-sample test.
- Does not authorize FP256 or an algorithm patch.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
