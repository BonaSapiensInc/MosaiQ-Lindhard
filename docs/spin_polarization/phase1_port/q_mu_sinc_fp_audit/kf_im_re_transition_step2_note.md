# `k_F`, `Im χ`, and `v`: production transition, Step 2

**Status:** `Q_MU_KF_IM_RE_TRANSITION_STEP_2`. Test change only. **No production code is changed.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`kf_im_re_transition_note.md`](kf_im_re_transition_note.md) · [`kf_im_re_prototype_note.md`](kf_im_re_prototype_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `18b1a60378dcc8edba5754545d8753ea2863f9fd`

---

## 1. Result

- **Both suites pass again.** `OFF` 25 of 25 and `ON` 38 of 38, both exit `0`.
- `SumRulesTest` no longer checks perfect screening or compressibility. It checks static KK and the plasma frequency at `r_s` = 1, 2, and 5 instead.
- **A wrong `v` now fails the suite.** Three deliberate errors in `v` were built outside the repository. `SumRulesTest` caught each one, and no other test did.

---

## 2. What changed in `SumRulesTest`

| Removed | Limit | Why |
|---------|-------|-----|
| Perfect screening (67b) at `q̄=0.4` | 20% | Target lacks `1/n` and is the one-component `T=0` form. See [Step 1](kf_im_re_transition_note.md) §5 |
| Compressibility (67d) at `q̄=2.55` | 6% | Sound-speed form applied far outside small `q̄` |

| Added, at each `r_s`, 10000 K | Limit |
|-------------------------------|-------|
| Static KK at `q̄=2`: electrons without coupling, and `χ_ee` with electron–ion coupling | `1e-6` |
| Plasma frequency at `q̄=0.1`: structure-factor path, extractor `ε`, and scalar electron `ε` | `1e-3` |

- **The limits were set before the first run and were not changed after it.** Both are tighter than the ones they replace. The other limits in the test are unchanged.
- The plasma target uses only `n`, the masses, the softening, and the Fermi occupation: `ω² = 4πn(1 + m_e/m_i) q²/(q²+s²) + ⟨k²⟩q²`. The scalar path has no ions, so its mass term is dropped.
- The test finds the highest zero of `Re ε` with its own downward scan. `PlasmonPoleExtractor::extract` still returns the lowest, damped zero.
- `k_F²` is 3.7, 0.92, and 0.15 at the three densities, so no single constant can hide a missing `k_F²`.

---

## 3. Measured errors

Relative error at each `r_s`.

| Check | `r_s=1` | `r_s=2` | `r_s=5` | Limit |
|-------|---------|---------|---------|-------|
| Static KK, no coupling | `2.5e-8` | `2.4e-8` | `2.2e-8` | `1e-6` |
| Static KK, `χ_ee` | `1.1e-7` | `1.6e-7` | `1.6e-7` | `1e-6` |
| Plasma frequency, structure-factor path | `1.2e-4` | `4.5e-5` | `2.5e-5` | `1e-3` |
| Plasma frequency, extractor `ε` | `1.2e-4` | `4.5e-5` | `2.5e-5` | `1e-3` |
| Plasma frequency, scalar `ε` | `1.3e-4` | `4.9e-5` | `2.7e-5` | `1e-3` |

---

## 4. Deliberate errors

One error per copy, built outside the repository with `BUILD_PHASE1=OFF`.

| Error put back | Failing tests | First failing check in `SumRulesTest` |
|----------------|---------------|----------------------------------------|
| `v` without `k_F²`, both paths | `SumRulesTest` | Plasma frequency, off by 90% at `r_s=1` |
| `v` without `k_F²`, structure-factor path only | `SumRulesTest` | Same |
| `v` without the density of states, reduced path only | `SumRulesTest` | Plasma frequency of the extractor `ε`, off by 124% |
| `Im χ` four times too large | `SumRulesTest`, `T0LimitTest`, `Stage0CardTest` | Coupled f-sum, an existing check that runs earlier |
| Old `k_F` prefactor | `SumRulesTest`, `FermiDiracTest`, `Stage2LongitudinalTest` | Plasma frequency, off by 19% at `r_s=1` |

**Static KK does not detect a wrong `v`.** It holds for any `v` when the `Im χ` and `Re χ` pair is consistent. The plasma frequency is the check that tests `v`.

---

## 5. Guards

| Item | Value |
|------|-------|
| `ctest`, `BUILD_PHASE1=OFF` / `ON` | 25/25, exit `0` / 38/38, exit `0`. Built outside the repository |
| Ladder log | Unchanged, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |
| `SumRulesTest` standard output sha256 | Old `6a91a665b32247fc41cf063430ad34b38448a606e80a0987c8465dd5e5399bf1`, new `49b3463940fbdd4698373ae44e63b1807bb016348a5bd061240cd096fc04eba9` |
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

## 6. Fact / Inference / Proposal

**Fact.** The two defective checks are gone, their replacements pass at three densities, and each deliberate error fails the suite.

**Inference.** The suite now guards the units of `v` in both helper functions. It does not guard the command-line program: a caller in `main.cpp` that passed the wrong `v` would not be caught.

**Proposal.** Each needs its own directive:

- **Step 3:** two-sided `S(q)`, the missing `√(m_i/m_e)` in `S_ei`, and a grid that resolves narrow peaks. The Debye–Hückel limit can serve as its test.
- **Step 4:** an extractor that selects the weakly damped root. The plasma target here can then test `extract` itself.
- Regenerate figures only after these.

---

## 7. Non-claims

- Passing tests do not mean that `S(q)` or the extracted dispersion is correct. The problems left for Steps 3 and 4 are still present, and no test covers them.
- Zeta and PolyLog are not covered by the new checks.
- Does not lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
