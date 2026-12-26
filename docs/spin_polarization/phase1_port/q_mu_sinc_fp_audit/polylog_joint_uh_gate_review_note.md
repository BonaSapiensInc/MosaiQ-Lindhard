# PolyLog joint `(U, h)` and gate review

**Status:** `Q_MU_POLYLOG_JOINT_UH_GATE_REVIEW_NOTE`. **Documentation only.** Records the already-completed read-only joint `(U, h)` and `h` versus `h/2` gate review. No code, test, data, figure, quadrature, out-of-repository harness, or tolerance draft is changed. Prior notes stay unedited. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`. FP256 stays NO-GO. This note does **not** lift HOLD, does **not** set `T_min`, and does **not** authorize FP256. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`polylog_sample1_unmeasured_3item_ro_note.md`](polylog_sample1_unmeasured_3item_ro_note.md) · [`polylog_sample1_cancellation_review_note.md`](polylog_sample1_cancellation_review_note.md) · [`polylog_mellin_left_tail_restoration_note.md`](polylog_mellin_left_tail_restoration_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-26<br>
**Baseline HEAD (parent / pre-commit):** `f0b20af728c8d18894d575b4110944c8388c1fe8`

---

## 1. Result

- **HEAD floor `1.290033e-07` governs sample 7 only at the default pair `(U=12.8, h=0.025)`.** It does not govern the joint `(U, h)` pairs measured here, and it does not govern sample 1.
- **Sample 7 default is co-limited.** After `U=20`, sample 7 is mesh-dominated. At fixed `U=12.8` with refined `h`, sample 7 is tail-dominated near `1.49e-07`.
- **Sample 1 default is cancellation-masked.** After `U=20`, sample 1 is mesh-dominated.
- **`U = N * h` at `simulator/src/core/ComplexPolylogarithm.cpp` line 126.** Halving `h` from `0.025` to `0.0125` while leaving `N=512` shrinks `U` from `12.8` to `6.4`. Sample 7 residual on that pair is `1.297754e-04`. The gate still passes.
- **Unexecuted regression scope:** `PolyLogPrecisionTest`, `CliDispersionPolyLogContract`, and `CliGammaSweepContract`. No patch comes from this audit.
- **This documentation commit did not rerun the quadrature or the out-of-repository harness.** Figures below are the already-measured figures from the completed joint `(U, h)` review. No recorded residual was remeasured in this commit.
- **This note does not lift HOLD, does not set `T_min`, does not set `allow_promote=1`, and does not authorize FP256.** FP256 stays NO-GO. Q-μ stays on `HOLD`.

---

## 2. Mesh identity and gate

Citations below are HEAD `f0b20af728c8d18894d575b4110944c8388c1fe8` line numbers, re-read for this note. `git diff` of `simulator/src/core/ComplexPolylogarithm.cpp`, `simulator/src/core/ComplexPolylogarithm.hpp`, `simulator/tests/test_polylog_precision.cpp`, `simulator/tests/test_cli_dispersion_polylog.cpp`, and `simulator/tests/test_cli_gamma_sweep_contract.cpp` is empty against the working tree at this HEAD. HEAD `f0b20af7` is a documentation commit only. Every scoped citation re-read at this HEAD matches the file.

Sample 7 identity is `simulator/tests/test_polylog_precision.cpp` line 44: `{0.058, {2.0, 0.01}}`. Sample 1 identity is line 38: `{0.058, {-3.0, 0.5}}`. Both take the Mellin path at `simulator/src/core/ComplexPolylogarithm.cpp` line 301. Both `Im z > 0` select coded `δ=−0.30` at lines 180–183.

`U` is not a `PolylogPolicy` field. It is computed in `mellin_trapezoid` at line 126:

```
const double U = static_cast<double>(N) * h;
```

Restoration uses that same `U` at lines 146–148. Policy defaults are `sinc_N=512` and `sinc_h=0.025` (`simulator/src/core/ComplexPolylogarithm.hpp` lines 32–34), so the default coarse product is `U=12.8`. The fine call at lines 188–189 halves `h` and doubles `N`, which holds `U` fixed. The `h` versus `h/2` gate sits at lines 193–196, with `mellin_convergence=1.0e-6` from `simulator/src/core/ComplexPolylogarithm.hpp` line 38. Fail if `|fine − coarse| > 1e-6 * (1 + |fine|)`. Line 197 returns the fine sum. `|fine−coarse|` is not part of the public API.

Because `U = N h` at line 126, changing only one of `sinc_N` or `sinc_h` changes the truncation. Halving `sinc_h` from `0.025` to `0.0125` while leaving `sinc_N=512` shrinks `U` from `12.8` to `6.4`. That pair is a truncation change. Already-measured sample 7 `|eval − Li_hp|` on `N=512`, `h=0.0125` is `1.297754e-04`. Already-measured sample 1 residual on the same pair is `1.212597e-05`. Already-measured omitted-tail scale at `U=6.4` is `1.296015e-04` for sample 7 and `1.212930e-05` for sample 1, so both `U=6.4` residuals track the omitted tail. The same pair still passes the gate at lines 193–196: sample 7 `|fine−coarse|=4.810124e-08` against threshold `3.078133e-06`, and sample 1 `|fine−coarse|=1.750378e-08` against threshold `1.791775e-06`. The `h` versus `h/2` check compares two meshes at the current `U`. It does not detect a shrunk `U`.

---

## 3. Joint `(U, h)` comparison tables

Policy `h` is `sinc_h`. The returned value is the fine mesh at `h/2` with `2N`, which keeps `U = N h`. Gate threshold is `1e-6 * (1 + |fine|)`. Gate margin is `threshold − |fine−coarse|`. Pass means `|fine−coarse| ≤ threshold`. All figures in this section are already measured in the completed joint `(U, h)` review. `Li_hp` is the independent 50-digit value.

50-digit `Li_hp` used for these residuals:

- sample 7: `-2.0600257406253304001306510934205153626870878692333 + 0.27470014168566241418484666451217251795560635268046 i`
- sample 1: `-0.79097983623816669747245607785790066073330061053765 + 0.035216468923048366556644854331756187196811886248185 i`

### 3.1 Sample 7, `s=0.058`, `z=2+0.01i`

| Pair | `N` | policy `h` | `U` | `\|eval − Li_hp\|` | `\|fine − coarse\|` | gate threshold | gate ratio | gate margin | gate |
|------|----:|-----------:|----:|-------------------:|--------------------:|---------------:|-----------:|------------:|------|
| baseline | 512 | 0.025 | 12.8 | `1.899699e-07` | `1.290033e-07` | `3.078260e-06` | `0.041908` | `2.949257e-06` | PASS |
| raise `U` | 800 | 0.025 | 20 | `2.838986e-08` | `8.496083e-08` | `3.078260e-06` | `0.027600` | `2.993300e-06` | PASS |
| joint `U=20`, `h=0.0125` | 1600 | 0.0125 | 20 | `7.149676e-09` | `2.124020e-08` | `3.078260e-06` | `0.006900` | `3.057020e-06` | PASS |
| joint `U=20`, `h=0.00625` | 3200 | 0.00625 | 20 | `1.839726e-09` | `5.310051e-09` | `3.078260e-06` | `0.001725` | `3.072950e-06` | PASS |
| `U` fixed, `N` scaled | 1024 | 0.0125 | 12.8 | `1.588367e-07` | `3.225083e-08` | `3.078260e-06` | `0.010477` | `3.046009e-06` | PASS |
| `U` fixed, `N` scaled | 2048 | 0.00625 | 12.8 | `1.511266e-07` | `8.062706e-09` | `3.078260e-06` | `0.002619` | `3.070198e-06` | PASS |

Supporting already-measured sample-7 figures: omitted-tail scale `1.485646e-07` at `U=12.8` and `7.305227e-11` at `U=20`. Coarse residual at baseline `3.167473e-07`. After `U=20`, each policy-`h` halving drops the returned residual by about 4: `2.838986e-08 → 7.149676e-09 → 1.839726e-09`. At fixed `U=12.8`, mesh refinement saturates near the tail scale: `1.899699e-07 → 1.588367e-07 → 1.511266e-07`.

The already-measured baseline `|fine−coarse|=1.290033e-07` recovers the recorded HEAD floor `1.290033e-07`. The already-measured baseline residual `1.899699e-07` recovers the recorded HEAD sample-7 residual.

### 3.2 Sample 1, `s=0.058`, `z=-3+0.5i`

| Pair | `N` | policy `h` | `U` | `\|eval − Li_hp\|` | `\|fine − coarse\|` | gate threshold | gate ratio | gate margin | gate |
|------|----:|-----------:|----:|-------------------:|--------------------:|---------------:|-----------:|------------:|------|
| baseline | 512 | 0.025 | 12.8 | `3.508549e-09` | `4.866371e-08` | `1.791763e-06` | `0.027160` | `1.743100e-06` | PASS |
| raise `U` | 800 | 0.025 | 20 | `1.067712e-08` | `3.205156e-08` | `1.791763e-06` | `0.017888` | `1.759712e-06` | PASS |
| joint `U=20`, `h=0.0125` | 1600 | 0.0125 | 20 | `2.664231e-09` | `8.012891e-09` | `1.791763e-06` | `0.004472` | `1.783751e-06` | PASS |
| joint `U=20`, `h=0.00625` | 3200 | 0.00625 | 20 | `6.610098e-10` | `2.003222e-09` | `1.791763e-06` | `0.001118` | `1.789760e-06` | PASS |
| `U` fixed, `N` scaled | 1024 | 0.0125 | 12.8 | `9.936429e-09` | `1.216593e-08` | `1.791763e-06` | `0.006790` | `1.779597e-06` | PASS |
| `U` fixed, `N` scaled | 2048 | 0.00625 | 12.8 | `1.290703e-08` | `3.041483e-09` | `1.791763e-06` | `0.001697` | `1.788722e-06` | PASS |

Supporting already-measured sample-1 figures: omitted-tail scale `1.390403e-08` at `U=12.8` and `6.836900e-12` at `U=20`. Coarse residual at baseline `5.125247e-08`. After `U=20`, each policy-`h` halving drops the returned residual by about 4: `1.067712e-08 → 2.664231e-09 → 6.610098e-10`. At fixed `U=12.8`, mesh refinement raises the residual toward the tail scale: `3.508549e-09 → 9.936429e-09 → 1.290703e-08`.

The already-measured baseline residual `3.508549e-09` and `|fine−coarse|=4.866371e-08` recover the recorded sample-1 default figures. The already-measured `U=20`, `h=0.025` residual `1.067712e-08` recovers the recorded raised-`U` figure.

Every measured pair on both samples passed the gate at lines 193–196. The largest already-measured gate ratio in this matrix is sample 7 baseline `0.041908`. The gate remains a loose pass/fail check. It does not cap the returned fine residual, and it does not keep `|fine−coarse|` below the HEAD floor `1.290033e-07`.

---

## 4. Regime classifications and floor scope

Classification uses the already-measured residual, `|fine−coarse|`, and omitted-tail scale at each pair. A residual is **cancellation-masked** when it sits well below both the mesh diagnostic and the tail scale. It is **mesh-dominated** when it tracks `|fine−coarse|/3` and sits far above the remaining tail. It is **tail-dominated** when it tracks the omitted-tail scale after the mesh contribution has fallen below that scale. A pair whose residual, mesh floor, and tail scale are the same order is **co-limited**.

### 4.1 Sample 7

| Pair | `\|eval − Li_hp\|` | tail scale | `\|fine − coarse\|` | class |
|------|-------------------:|-----------:|--------------------:|-------|
| `U=12.8`, `h=0.025` | `1.899699e-07` | `1.485646e-07` | `1.290033e-07` | co-limited |
| `U=20`, `h=0.025` | `2.838986e-08` | `7.305227e-11` | `8.496083e-08` | mesh-dominated |
| `U=20`, `h=0.0125` | `7.149676e-09` | `7.305227e-11` | `2.124020e-08` | mesh-dominated |
| `U=20`, `h=0.00625` | `1.839726e-09` | `7.305227e-11` | `5.310051e-09` | mesh-dominated |
| `U=12.8`, `h=0.0125` | `1.588367e-07` | `1.485646e-07` | `3.225083e-08` | tail-dominated |
| `U=12.8`, `h=0.00625` | `1.511266e-07` | `1.485646e-07` | `8.062706e-09` | tail-dominated |

At the default pair, sample 7 residual, HEAD mesh floor, and tail scale are the same order, so sample 7 default is co-limited. After `U=20`, sample 7 is mesh-dominated. Holding `U=12.8` and refining `h` drops `|fine−coarse|` below the tail scale, and the residual saturates tail-dominated near `1.49e-07` (`1.511266e-07` at policy `h=0.00625`, tail scale `1.485646e-07`).

### 4.2 Sample 1

| Pair | `\|eval − Li_hp\|` | tail scale | `\|fine − coarse\|` | class |
|------|-------------------:|-----------:|--------------------:|-------|
| `U=12.8`, `h=0.025` | `3.508549e-09` | `1.390403e-08` | `4.866371e-08` | cancellation-masked |
| `U=20`, `h=0.025` | `1.067712e-08` | `6.836900e-12` | `3.205156e-08` | mesh-dominated |
| `U=20`, `h=0.0125` | `2.664231e-09` | `6.836900e-12` | `8.012891e-09` | mesh-dominated |
| `U=20`, `h=0.00625` | `6.610098e-10` | `6.836900e-12` | `2.003222e-09` | mesh-dominated |
| `U=12.8`, `h=0.0125` | `9.936429e-09` | `1.390403e-08` | `1.216593e-08` | cancellation-masked, weaker |
| `U=12.8`, `h=0.00625` | `1.290703e-08` | `1.390403e-08` | `3.041483e-09` | tail-dominated |

The default sample-1 residual is cancellation-masked. Returning the fine value reports that cancelled `3.508549e-09` remainder. Raising `U` to 20 releases the cancellation and leaves a mesh-dominated residual. Holding `U=12.8` and refining to policy `h=0.00625` shrinks the mesh piece below the tail scale, so the residual becomes tail-dominated at `1.290703e-08`.

### 4.3 Whether HEAD floor `1.290033e-07` remains the governing bound

The HEAD floor `1.290033e-07` remains the governing mesh diagnostic for **sample 7 at the default pair** `U=12.8`, `h=0.025`. Already-measured `|fine−coarse|=1.290033e-07` recovers that floor, and the already-measured residual `1.899699e-07` is the same order.

That floor does **not** remain the governing bound after the joint `(U, h)` pairs measured here, and it does **not** govern sample 1:

- sample 7 at `U=20`, `h=0.025` has residual `2.838986e-08` and `|fine−coarse|=8.496083e-08`, both below `1.290033e-07`
- sample 7 at `U=20`, `h=0.00625` has residual `1.839726e-09`
- sample 7 at fixed `U=12.8` with refined `h` is governed by the tail scale `1.485646e-07`, while `|fine−coarse|` falls to `8.062706e-09`
- sample 1 default residual `3.508549e-09` sits below `1.290033e-07` because of cancellation; after `U=20` the sample-1 mesh floor is `|fine−coarse|=3.205156e-08`

So `1.290033e-07` still describes the default sample-7 mesh. It is not a global bound on the measured joint matrix, and it is not a sample-1 bound.

### 4.4 Unexecuted regression scope

A later Mellin change would need these named tests, which this audit did not run in-repo:

- `PolyLogPrecisionTest` (`simulator/tests/CMakeLists.txt` line 55; body `simulator/tests/test_polylog_precision.cpp` lines 37–65) asserts every 9-sample `|eval − reference| / |reference| < 1e-6`
- `CliDispersionPolyLogContract` (`simulator/tests/CMakeLists.txt` lines 80–84)
- `CliGammaSweepContract` (`simulator/tests/CMakeLists.txt` lines 93–97)

No unmeasured cell is filled in. No patch comes from this audit. Dual-Res seal re-hash was not performed. Contents unread. `dualres_reads=0`.

---

## 5. Governance

| Item | Value |
|------|-------|
| Prior notes | Unedited, including [`polylog_sample1_unmeasured_3item_ro_note.md`](polylog_sample1_unmeasured_3item_ro_note.md), [`polylog_sample1_cancellation_review_note.md`](polylog_sample1_cancellation_review_note.md), [`polylog_mellin_left_tail_restoration_note.md`](polylog_mellin_left_tail_restoration_note.md), [`polylog_4step_quadrature_comparison_note.md`](polylog_4step_quadrature_comparison_note.md), [`polylog_9sample_error_decomposition_note.md`](polylog_9sample_error_decomposition_note.md), and [`q_mu_scoping_audit_note.md`](q_mu_scoping_audit_note.md) |
| Keldysh | Keldysh RO tracking is excluded/deferred per governance. No live SHA recorded here |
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

## 6. Fact / Inference / Proposal

**Fact.** At HEAD `f0b20af728c8d18894d575b4110944c8388c1fe8` with parent `b714f34cc382c675c0df047fcfb29a44dc34a809`, `simulator/src/core/ComplexPolylogarithm.cpp` and the three named tests are identical to the working tree. `U` is computed as `N * h` at `simulator/src/core/ComplexPolylogarithm.cpp` line 126. Restoration is lines 146–148. The fine call at lines 188–189 holds `U` fixed. The gate is still lines 193–196: fail if `|fine − coarse| > 1e-6 * (1 + |fine|)`. Line 197 returns the fine sum. Already-measured sample 7 default `|eval − Li_hp|` is `1.899699e-07` and `|fine−coarse|` is `1.290033e-07`. Already-measured sample 7 residual at `U=20`, `h=0.025` is `2.838986e-08`. Already-measured sample 7 joint residuals at `U=20` are `7.149676e-09` at policy `h=0.0125` and `1.839726e-09` at policy `h=0.00625`. Already-measured sample 1 default residual is `3.508549e-09` with `|fine−coarse|=4.866371e-08`. Already-measured sample 1 residual at `U=20`, `h=0.025` is `1.067712e-08`. Already-measured `U=6.4`, `N=512` sample 7 residual is `1.297754e-04`, and that pair still passed the gate. Every measured matrix pair passed the gate. This documentation commit did not rerun the quadrature or the out-of-repository harness. The named tests `PolyLogPrecisionTest`, `CliDispersionPolyLogContract`, and `CliGammaSweepContract` were not run. The ladder-log hash matches the lock. Dual-Res was not re-checked. Keldysh RO tracking is excluded/deferred per governance. This note does not lift HOLD, does not set `T_min`, and does not authorize FP256. FP256 stays NO-GO. Q-μ stays HOLD.

**Inference.** Halving `h` without scaling `N` shrinks `U` because `U=N*h`, and the `h` versus `h/2` gate does not catch that truncation. Returning the fine value on sample 1 reports a cancellation-masked residual `3.508549e-09` while `|fine−coarse|` remains `4.866371e-08`. Sample 7 at the default pair is co-limited by the omitted tail and the HEAD mesh floor `1.290033e-07`. After `U=20`, both samples are mesh-dominated at the measured policy `h` values, and that HEAD floor no longer governs those pairs. Holding `U=12.8` and refining `h` leaves sample 7 tail-dominated near `1.49e-07`. These readings are algorithm observations only. None of them is a `T_min`, a HOLD lift, or an FP256 authorization. No patch comes from this audit.

**Proposal.** Keep Q-μ on HOLD, `allow_promote=0`, Option C flag only, Q2/Q4/Option B non-adopted, and the ion `fd_only` draft non-adopted. Keep FP256 NO-GO. Do not patch `simulator/src/core/ComplexPolylogarithm.hpp` or `simulator/src/core/ComplexPolylogarithm.cpp` from this note. Do not treat a lone `h` halving as a refinement. Do not treat the default sample-1 residual `3.508549e-09` as a cancellation-free floor. Do not treat HEAD floor `1.290033e-07` as governing joint `(U, h)` pairs or sample 1. If a later directive authorizes a joint `(U, h)` order, that order would need both levers on sample 7 and sample 1, a remeasure of `|fine−coarse|` after any `U` or `h` change, and the three named regression tests in §4.4, still without editing those tests from this review. Do not push this branch from this note.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not edit prior notes, `simulator/src/**`, or `simulator/tests/**`.
- Does not rerun the quadrature, the out-of-repository harness, CTest, or the 9-sample test.
- Does not authorize FP256 or an algorithm patch.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
