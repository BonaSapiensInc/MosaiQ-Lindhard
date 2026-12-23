# `k_F` lock consistency audit

**Status:** `Q_MU_KF_LOCK_CONSISTENCY_AUDIT_NOTE`. Reading and arithmetic only. **No code is changed, no build or sweep was run, and no calibration constant is approved.** The rulings on the `k_F` prefactor, on production `Im χ`, and on `7/40` are all `PENDING_USER_RULING`. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`im_re_factor_of_four_prototype_note.md`](im_re_factor_of_four_prototype_note.md) · [`im_re_factor_of_four_review_note.md`](im_re_factor_of_four_review_note.md) · [`../../00_design_plan.md`](../../00_design_plan.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `a03080436b59f1ba047719d8bc2a905823d09922`

---

## 1. Result

- **The stored prefactor does not equal its own definition.** `nine_pi_over_four_cbrt` is `1.70448`, but `(9π/4)^{1/3}` is `1.91916`. It is 11.2% low.
- **The legacy source does not support it.** The archived legacy code computes `pow(9.0 * pi / 4.0, 1.0 / 3.0)`, which gives 1.91916. The wrong number entered with the port.
- **The "lock" is a statement not to retune, not a ruling that the value is right.** Neither `governance_lock.md` nor `open_questions.md` mentions it.
- **The solved chemical potential hides the error in part.** It restores the correct Fermi surface, but the density of states stays wrong, so the response entering `ε` is 1.427 times too large.
- **`0.700554` is therefore rejected as a calibration constant.** It rescales `S(q)` after the fact and cannot undo the excess screening inside `ε`.

---

## 2. Provenance

| Source | What it says | Value |
|--------|--------------|-------|
| `docs/legacy_extraction/FermionComponent.cpp`, lines 25–26 | `pow(9.0 * pi / 4.0, 1.0 / 3.0)` | 1.91916 |
| `simulator/src/physics/Constants.hpp`, line 56 | Comment: "(9 pi / 4)^(1/3) — legacy FermionComponent" | **1.7044777697860926** |
| `docs/spin_polarization/00_design_plan.md` §§1, 2.4 | `k_F = (9π/4)^{1/3}/r_s` | 1.91916 implied |
| `docs/spin_polarization/01_wigner_boundary.md` | Same formula | 1.91916 implied |
| `00_design_plan.md`, Stage 2 identity | "its locked `nine_pi_over_four_cbrt` is not retuned here" and need not match | Difference noticed, not resolved |
| `test_stage2_longitudinal.cpp` | "locked legacy", and requires the two to differ | Difference asserted |

- The literal and the archived legacy code were both added in commit `0d908f1` (2026-06-20). The value has not changed since.
- The words "locked legacy" first appear with commit `7fdb5c7` (2026-12-14).
- `7/40` came later than the literal, in commit `24e9fac` (2026-06-25).
- No simple closed form was found for 1.70448, so how it was produced is unknown.

---

## 3. What the error does

`r = 1.70448/1.91916 = 0.888138`. Its powers are `r² = 0.788789` and `r³ = 0.700554`. The density `n = 3/(4πr_s³)` is correct everywhere.

### 3.1 Quantities on the charge path

| Quantity | Code / correct | Note |
|----------|----------------|------|
| `k_F` | 0.888 | |
| `E_F` | 0.789 | |
| `τ = k_B T/E_F` | 1.268 | Same temperature reads as hotter |
| `γ` at `τ→0`, solved from `n` | 1.268, not 1 | Grows to hold the density |
| Actual Fermi surface, `k_F √γ` | **1** | The error cancels |
| `D = 3n/(2E_F)` | 1.268 | No cancellation |
| Static `D·χ̃` at `q→0`, `τ=0` | **1.427**, which is `1/r³` | Enters `ε` |
| Absolute `q` for a given `q̄` | 0.888 | Every `q̄` axis is shifted |

**Why the last two do not cancel.** `D = 3n/(2E_F)` equals `m k_F/π²` only when `n = k_F³/(3π²)`. That relation is broken here. The factor is the same for every `r_s`.

### 3.2 Paths that fix `γ=1`

`γ` cannot compensate there, so the Fermi surface itself is 11.2% too small. This applies to `verify_zeta_rpa_scalar.cpp` and `sweep_lindhard_rs_t.cpp`, both through `τ`.

### 3.3 Check against recorded numbers

| Recorded value | Predicted from `r` |
|----------------|--------------------|
| `SumRulesTest` f-sum moment, magnitude 11.95851 | `(8π/3)/r³ = 11.95851` |
| Prototype f-sum in `S` units, 0.999209 | With `Im χ/4` and `7/10`: `0.7/r³ = 0.999209` |
| Solved `γ` at `r_s=1`, 10000 K, 1.26746 | 1.26777 at `τ=0`, slightly lower at finite `τ` |

---

## 4. Call-site inventory

### 4.1 Uses of the stored prefactor

| Site | Use | Affected |
|------|-----|----------|
| `Constants.hpp:56, 61` | Definition and `fermi_wavevector_from_rs` | Source |
| `StructureFactor.cpp:128` | `k_F`, `E_F`, `τ`, `γ`, `D` for electrons and ions. Feeds `ε`, RPA, two-component Zeta, `S(q,ω)`, `S(q)`, and the CLI | **Yes, main path** |
| `PlasmonPoleExtractor.cpp:25` | `E_F` in the Bohm–Gross estimate, which centers the root search | Yes, search start and exported estimate |
| `main.cpp:157, 204` | Prints `k_F`, and uses an electron/ion ratio | Printed value only. The ratio is 1 |
| `test_sum_rules.cpp:104` | Own plasma state, `D`, and right-hand sides | Yes |
| `test_plasmon_pole_extractor.cpp:59` | Own plasma state | Yes |
| `verify_zeta_rpa_scalar.cpp:78`, `sweep_lindhard_rs_t.cpp:37` | `τ` at `γ=1` | Yes |
| `test_t0_limit.cpp:150` | Temperature label in an output header | Label only |
| `test_fermi_dirac.cpp:45` | `γ` at `τ=1e-4` | Yes. Requires `1 < γ < 1.5` |
| `test_fermi_dirac.cpp:66, 85` | Round trips with a density built from the same `k_F` | No |
| `test_stage2_longitudinal.cpp:56`, `test_phase1_channel_isolation.cpp:74` | Compared with the spin value, required to differ | Assertion only |

### 4.2 Files that do not use it

| Site | What it does |
|------|--------------|
| `Lindhard.cpp` / `.hpp` | Reduced units only. No `k_F` and no density |
| `RPA.hpp:88` | `D = 3n/(2E_F)`. Correct only if the caller's `n` and `E_F` agree |
| `ChemicalPotential.hpp` | Takes `k_F` as input. This is where `γ` compensates |
| `ScrLambda.hpp` | No `k_F` prefactor. Keeps a copy of `(3/(2π))·(7/40)` for a mismatch check |
| `LongitudinalSpin.hpp:50`, `TransverseSpin.hpp:43` | `(6π²n_σ)^{1/3}` from the density. Consistent |
| `FeJelliumState.hpp:90` | Same spin formula. Consistent |
| Phase 1 ion block: `KkLadderAudit.cpp:525, 613`, `HedinLoop.cpp:100`, `ParquetContinuum.cpp:96` | Puts the **total** density into the spin formula, so ion `k_F` is `2^{1/3}` times the unpolarized value |

So three conventions coexist at the same density:

| Convention | `k_F r_s` |
|------------|-----------|
| Charge path, stored literal | 1.70448 |
| Correct unpolarized, and spin path at `n/2` | 1.91916 |
| Phase 1 ion, total density in one spin | 2.41799 |

The third may be intended, as a fully polarized ion. No record found here says so. It is listed, not judged.

**The frozen ladder log, `T_min` audits, and Phase 1 runs do not use the stored literal.** A ruling on it would not affect them.

---

## 5. Which checks depend on `k_F`, and which on `Im χ`

| Check | `k_F` prefactor | Factor of four in `Im χ` |
|-------|-----------------|--------------------------|
| Coupled / uncoupled f-sum | No. Holds for any `γ` and `D` | **Yes** |
| Static KK, `∫ −Im χ/ω̄` against `Re χ` | No | **Yes** |
| f-sum moment, same for all `q̄` | No. Only its value moves, by `1/r³` | No. Only its value moves, by 4 |
| Conductivity checks (67c) | No. Both are identities | No |
| Absolute f-sum (67a), printed only | Yes, both sides | Yes |
| Perfect screening (67b) | **Yes**. Left side through `D`, `γ`, `τ`; right side through `k_F²` | **Yes** |
| Compressibility (67d) | **Yes**, left side only. The right side is `q̄²/2 = 3.25125` | **Yes** |
| `S(q→∞) = 1` | **Yes**, `1/r³` | **Yes**, 4 |
| Screening in `ε`, and roots of `Re ε` on the density-of-states path | **Yes**, 1.427 at small `q̄` | No for RPA roots, yes for damping |
| Scalar extractor roots | Yes, through `τ`, `γ`, and search start. It does not use `D` | Damping only |
| SCR `⟨m²⟩`, Stoner | No. Spin path | Yes for longitudinal `⟨m²⟩` |

**The two problems are independent.** The f-sum and KK results of the [prototype note](im_re_factor_of_four_prototype_note.md) stand whatever is decided about `k_F`. Its `S(q)` values at small and middle `q̄` do not: they include the excess screening.

---

## 6. Why `0.700554` is rejected

1. **It is `r³`, a measure of an error.** Storing it as a constant would fix the error in place.
2. **It repairs only the outer scale.** `S(q)` would reach 1 at large `q̄`, while `ε` would still use a response 1.427 times too large. The result would look correct where screening does not matter and be wrong where it does.
3. **It leaves `k_F`, `E_F`, `τ`, and every `q̄` and `ω̄` axis unchanged.**
4. **It would have to be removed later.** With a correct `k_F`, the constant is 1 if `Im χ` is divided by four, and 1/4 if not.

The same applies to `7/10` and to `7/40`, which are rounded versions of the same product. **The proposal in the prototype note to adopt 0.700554 is withdrawn here.** That note is not edited, and its measurements stand.

---

## 7. Governance scope

| Question | Finding |
|----------|---------|
| Is the value in `governance_lock.md` or `open_questions.md`? | No |
| Does the Stage 0 card fix it? | No. It only forbids treating the spin identity as recovery of the card |
| Where is it called locked? | One sentence in the design plan and one comment in the Stage 2 test |
| Is the correct value recorded? | Yes, as a formula in the design plan and in the Wigner boundary note |

A change needs the user's ruling, because both places say not to retune it and it changes production output.

**If the literal were corrected**, two tests are expected to fail because they encode the error:

| Test | Assertion |
|------|-----------|
| `Stage2LongitudinalTest` | Requires the two `k_F` values to differ by more than `1e-3` |
| `FermiDiracTest` | Requires `γ > 1` at `τ=1e-4`. The correct value is just below 1 |

`SumRulesTest` may also change. This was not run.

---

## 8. A related point, not resolved here

On the density-of-states path, `D` is in atomic units, while `v = 4π/(q̄² + 0.01²)` uses `q` in units of `k_F`. In atomic units it would be `4π/(k_F² q̄²)`. The factor `k_F²` is absent from the code. It depends on `r_s`, so no constant can absorb it. With the correct `k_F` it is 3.68 at `r_s=1`, 0.92 at `r_s=2`, and 0.15 at `r_s=5`.

This needs its own review before any `S(q)` calibration, because it also sets the screening.

---

## 9. Guards

| Item | Value |
|------|-------|
| Code, tests, CMake | Unchanged. Nothing was built |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold=0` / `mono_exception_open` | Untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 10. Fact / Inference / Proposal

**Fact.** The stored literal is 11.2% below the formula in its own comment and below what the archived legacy code computes. On the charge path the solved `γ` restores the Fermi surface, but `D` does not follow. The spin and Phase 1 paths do not use the literal.

**Inference.** The literal is most likely a transcription or evaluation error made during the port, and `7/40` was later fitted on top of it and the factor of four. No record states either.

**Proposal.** Settle the inputs before any calibration, in this order:

1. Rule on the `k_F` literal.
2. Review the `k_F²` factor in `v` (§8).
3. Rule on `Im χ`.
4. Then derive the `S(q)` normalization. With 1 and 3 corrected it should be `3/(2π)` alone, with no fitted factor.

Steps 1 and 3 can be tried together outside the repository first. That needs its own directive.

---

## 11. Non-claims

- Does not change the `k_F` literal, `Im χ`, `7/40`, `v`, or any test.
- Does not approve `0.700554`, `7/10`, or any other calibration constant.
- Expected test failures and corrected `S(q)` behavior are predictions, not measurements.
- Does not judge the Phase 1 ion convention or change any ladder record.
- Does not lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
