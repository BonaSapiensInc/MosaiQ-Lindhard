# PolyLog sample-1 3-item RO review

**Status:** `Q_MU_POLYLOG_SAMPLE1_UNMEASURED_3ITEM_RO_NOTE`. **Documentation only.** Records the already-completed read-only sample-1 compiled C++ rerun, complex phase of `ref − Li_hp`, and C++ `long double` sum. No code, test, data, figure, quadrature, C++ harness, or tolerance draft is changed. Prior notes stay unedited. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`. FP256 stays NO-GO. This note does **not** lift HOLD, does **not** set `T_min`, and does **not** authorize FP256. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`polylog_sample1_cancellation_review_note.md`](polylog_sample1_cancellation_review_note.md) · [`polylog_mellin_left_tail_restoration_note.md`](polylog_mellin_left_tail_restoration_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-26<br>
**Baseline HEAD (parent / pre-commit):** `b714f34cc382c675c0df047fcfb29a44dc34a809`

---

## 1. Result

- **Sample 1 is `s=0.058`, `z=-3+0.5i`, coded `δ=−0.30`, policy `h=0.025`, compared at `U=12.8` versus `U=20`.** Identity is `simulator/tests/test_polylog_precision.cpp` line 38.
- **Compiled C++ rerun recovers the recorded residual shift.** Compiled `evaluate_complex_polylog` `|eval − Li_hp|` is `3.508549e-09` at `U=12.8` and `1.067712e-08` at `U=20`. `|fine−coarse|` is `4.866371e-08` and `3.205156e-08`. `|fine−coarse|` came from an out-of-repo copy of the HEAD mesh. The replica fine return matched compiled `evaluate_complex_polylog`.
- **Complex phase of `evaluate_polylog_reference` is U-independent.** Newly measured compiled `|ref − Li_hp| = 1.664011e-15` and `arg(ref − Li_hp) = +0.042387` rad on both U rows.
- **C++ `long double` same-node accumulation stays far below the residual.** `|binary64 fine − ld sum|` is `2.151738e-16` at `U=12.8` and `6.238681e-16` at `U=20`.
- **Verdict: the prior sample-1 cancellation-release conclusion holds unchanged.** Discretization is supported. Restoration / `U` coupling and binary64 accumulation remain weaker. FP256 stays NO-GO. Q-μ stays on `HOLD`.
- **This documentation commit did not rerun quadrature, the C++ harness, mpmath, CTest, or an ion run.** Figures below are the already-measured figures from the completed out-of-repository 3-item check. No recorded residual was remeasured in this commit.
- **This note does not lift HOLD, does not set `T_min`, does not set `allow_promote=1`, and does not authorize FP256.**

---

## 2. Sample and mesh identity

Citations below are HEAD `b714f34cc382c675c0df047fcfb29a44dc34a809` line numbers, re-read for this note. `git diff` of `simulator/src/core/ComplexPolylogarithm.cpp` is empty between parent `1d9a1f56891829a2fd05c66a8a34f1786c12729f` and this HEAD. HEAD `b714f34` is a documentation commit only. Every scoped citation re-read at this HEAD matches the file.

Sample 1 identity is `simulator/tests/test_polylog_precision.cpp` line 38: `{0.058, {-3.0, 0.5}}`. Sample 1 takes the Mellin path at `simulator/src/core/ComplexPolylogarithm.cpp` line 301. Sample 1 `Im z = +0.5` selects `δ = −0.30` at lines 180–183. `U = N * h` is line 126. Restoration is lines 146–148. `|fine−coarse|` is line 193. The recorded Sinc residual is the fine return at line 197.

Default coarse mesh: `N = 512`, `h = 0.025`, so `U = 12.8`. Default fine mesh: `N = 1024`, `h = 0.0125`, same `U`. The `U=20`, `h=0.025` probe is coarse `N=800`, `h=0.025` and fine `N=1600`, `h=0.0125`.

---

## 3. Compiled C++ rerun

The public API returns the fine sum. Compiled `evaluate_complex_polylog` gives:

| Probe | `\|eval − Li_hp\|` | `\|fine−coarse\|` |
|-------|-------------------:|------------------:|
| `U=12.8`, `h=0.025` | `3.508549e-09` | `4.866371e-08` |
| `U=20`, `h=0.025` | `1.067712e-08` | `3.205156e-08` |

`|fine−coarse|` is not returned by the public API. It came from an out-of-repo copy of the HEAD mesh in `simulator/src/core/ComplexPolylogarithm.cpp` lines 67–198: `mellin_integrand_complex`, `mellin_trapezoid`, and the coarse/fine pair inside `polylog_sinc_mellin`. The copy used the compiled public functions only as the fidelity check. At both U values the replica fine return matched compiled `evaluate_complex_polylog`. `|fine−coarse|` is then `|fine − coarse|` of those two replica returns.

Compiled residual shift: `3.508549e-09` → `1.067712e-08`. That recovers the recorded `U=12.8` and `U=20` residuals and the recorded `U=12.8` `|fine−coarse|`.

---

## 4. Complex phase of `ref − Li_hp`

`evaluate_polylog_reference` is U-independent. Both U rows use the same `ref`. Newly measured compiled figures against the independent `Li_hp` value:

| Probe | `\|ref − Li_hp\|` | `arg(ref − Li_hp)` |
|-------|------------------:|-------------------:|
| `U=12.8`, `h=0.025` | `1.664011e-15` | `+0.042387` rad |
| `U=20`, `h=0.025` | `1.664011e-15` | `+0.042387` rad |

The newly measured compiled figure of this check is `|ref − Li_hp| = 1.664011e-15`. The prior recorded figure `|ref − Li_hp| = 1.666780e-15` is the earlier recorded value, not the result of this check. The compiled reference remains U-independent, so reference phase cannot drift between the two U rows.

---

## 5. C++ `long double` same-node sum

The same binary64 fine nodes as HEAD were accumulated in `long double`:

| Probe | `\|binary64 fine − ld sum\|` |
|-------|-----------------------------:|
| `U=12.8`, `h=0.025` | `2.151738e-16` |
| `U=20`, `h=0.025` | `6.238681e-16` |

Those bounds sit seven orders below the `1e-8` evaluator residual.

---

## 6. Verdict

The prior sample-1 cancellation-release conclusion holds unchanged:

| Hypothesis | Rank | Newly measured figures |
|------------|------|------------------------|
| discretization / `\|fine−coarse\|` | **supported** | compiled residuals `3.508549e-09` then `1.067712e-08`; replica `\|fine−coarse\|` `4.866371e-08` then `3.205156e-08` |
| restoration / `U` coupling | **weaker** | raising `U` still releases the default-mesh cancellation and leaves the residual on the `h=0.0125` fine-mesh floor |
| binary64 accumulation | **weaker** | same-node `long double` difference `2.151738e-16` and `6.238681e-16` |

Raising `U` from `12.8` to `20` at fixed `h=0.025` still worsens sample 1. Reference phase does not move with `U`. Binary64 and `long double` accumulation remain far below the `1e-8` residual.

FP256 stays NO-GO. The remaining gap is algorithmic, not an FP64 floor. Q-μ remains on `HOLD`. `T_min` stays `"not_established"` for all three species. This note does not lift HOLD, does not set `allow_promote=1`, and does not authorize FP256.

---

## 7. Governance

| Item | Value |
|------|-------|
| Prior notes | Unedited, including [`polylog_sample1_cancellation_review_note.md`](polylog_sample1_cancellation_review_note.md), [`polylog_mellin_left_tail_restoration_note.md`](polylog_mellin_left_tail_restoration_note.md), [`polylog_4step_quadrature_comparison_note.md`](polylog_4step_quadrature_comparison_note.md), [`polylog_9sample_error_decomposition_note.md`](polylog_9sample_error_decomposition_note.md), and [`q_mu_scoping_audit_note.md`](q_mu_scoping_audit_note.md) |
| Keldysh | Read-only tracking excluded / deferred per governance. MosaiQ-Keldysh was not opened. No live SHA recorded here |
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
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Seal reference only. Not re-checked. Contents not read |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| Push | none |

---

## 8. Fact / Inference / Proposal

**Fact.** At HEAD `b714f34cc382c675c0df047fcfb29a44dc34a809` with parent `1d9a1f56891829a2fd05c66a8a34f1786c12729f`, `simulator/src/core/ComplexPolylogarithm.cpp` is identical to that parent. Sample 1 is `s=0.058`, `z=-3+0.5i` at `simulator/tests/test_polylog_precision.cpp` line 38, with coded `δ=−0.30` and policy `h=0.025`. Compiled `evaluate_complex_polylog` gives sample-1 `|eval − Li_hp| = 3.508549e-09` at `U=12.8` and `1.067712e-08` at `U=20`. `|fine−coarse|` is `4.866371e-08` and `3.205156e-08`. Those `|fine−coarse|` figures came from an out-of-repo copy of the HEAD mesh, and the replica fine return matched compiled `evaluate_complex_polylog`. Compiled `evaluate_polylog_reference` is U-independent. Newly measured compiled `|ref − Li_hp| = 1.664011e-15` and `arg(ref − Li_hp) = +0.042387` rad on both U rows. Same-node `|binary64 fine − ld sum|` is `2.151738e-16` at `U=12.8` and `6.238681e-16` at `U=20`. This documentation commit did not rerun the quadrature or the C++ harness. The ladder-log hash matches the lock. Dual-Res was not re-checked. Keldysh was not opened. This note does not lift HOLD, does not set `T_min`, and does not authorize FP256.

**Inference.** The compiled C++ rerun reproduces the prior sample-1 cancellation-release reading. Raising `U` from 12.8 to 20 still removes the omitted-tail piece that had been cancelling the fine-mesh error, so the Sinc residual grows to the remaining mesh floor. Reference phase does not move with `U`, and `|ref − Li_hp|` stays at the newly measured compiled `1.664011e-15`, so reference phase drift does not contribute to the residual shift. Binary64 accumulation remains far below the `1e-8` residual. Discretization stays supported. Restoration / `U` coupling and binary64 accumulation stay weaker. These readings are algorithm observations only. None of them is a `T_min`, a HOLD lift, or an FP256 authorization.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Keep `allow_promote=0`, Option C flag only, Q2/Q4/Option B non-adopted, and the ion `fd_only` draft non-adopted. Keep FP256 NO-GO. Do not patch `simulator/src/core/ComplexPolylogarithm.hpp` or `simulator/src/core/ComplexPolylogarithm.cpp` from this note. Do not treat a larger `U` at fixed `h=0.025` as a sample-1 Sinc improvement. Do not push this branch from this note.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not edit prior notes, `simulator/src/**`, or `simulator/tests/**`.
- Does not rerun the quadrature, the C++ harness, CTest, or the 9-sample test.
- Does not authorize FP256 or an algorithm patch.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
