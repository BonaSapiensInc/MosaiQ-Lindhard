# `k_F`, `Im χ`, and `v`: production transition, Step 1

**Status:** `Q_MU_KF_IM_RE_TRANSITION_STEP_1`. **Production change by user directive.** `SumRulesTest` fails after it, and its replacement is deferred to Step 2. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`kf_im_re_prototype_note.md`](kf_im_re_prototype_note.md) · [`kf_lock_consistency_audit_note.md`](kf_lock_consistency_audit_note.md) · [`im_re_factor_of_four_review_note.md`](im_re_factor_of_four_review_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `2617b0594972f2d7f45916a7db0bc547bb46de5e`

---

## 1. Result

- **All four corrections are in production:** `k_F`, `Im χ`, `v` on both paths, and removal of `7/40`. No fitted constant replaces it.
- **The edited build matches theory** for the plasma frequency at three densities, the Debye–Hückel limit, the f-sum, and static KK.
- **`ctest` does not reach exit `0`.** `OFF` passes 24 of 25 and `ON` 37 of 38, both exit `8`. `SumRulesTest` is the only failure in each. It was not skipped, and its limits were not changed.
- The ladder log is byte-identical.

---

## 2. Production changes

| Item | Before | After |
|------|--------|-------|
| `nine_pi_over_four_cbrt` | `1.7044777697860926` | `1.9191582926775128`, which is `(9π/4)^{1/3}` |
| `Im χ` prefactor | `−π/q̄` | `−π/(4q̄)`, as in Stage 0 card §1 |
| `S(q)` normalization | `(3/(2π))·(7/40)` | `3/(2π)` |
| `v` for `D·χ̃`, in `StructureFactor.cpp` | `4π/(q̄²+s²)` | `4π/[k_F²(q̄²+s²)]` |
| `v` for reduced `χ̃`: extractor, scalar pathways, bare CLI export | `4π/(q̄²+s²)` | `D_e v`, `D_i v`, `−√(D_e D_i) v` |

- `coulomb_potentials_rational` now requires `k_F`, so a caller left on the old form does not compile. `reduced_coulomb_potentials` is new and serves the second path.
- `PlasmonPoleExtractor.cpp` is unchanged. The extractor takes `v` from its caller, so the callers were fixed.
- The signature of `evaluate_lindhard` is unchanged.
- The copy of the charge factor in `ScrLambda.hpp`, used only for a mismatch check, was updated to match.

---

## 3. Checks on the edited build

These use the repository functions for both `v` paths. In the prototype the second path was corrected only in the driver.

**Plasma frequency**, highest zero of `Re ε` in hartree, `q = 0.1 k_F`, 10000 K:

| `r_s` | Theory | Structure-factor path | Extractor `ε` |
|-------|--------|-----------------------|---------------|
| 1 | 1.7474 | 1.7476 | 1.7476 |
| 2 | 0.6137 | 0.6138 | 0.6138 |
| 5 | 0.1548 | 0.1549 | 0.1549 |

**Other checks**, five states, `r_s` from 1 to 5 and `10^4` to `10^7` K:

| Check | Result |
|-------|--------|
| f-sum with / without coupling | Within `2.8e-6` of 1 |
| Static KK, integral / expected | Within `3.8e-7` of 1 |
| Absolute free f-sum / `q²/2` | 1.000000 |
| Two-sided `S_ee`, `r_s=2`, `10^7` K, `q = 0.1 k_F` | 0.6408. Debye–Hückel gives 0.6410 |

---

## 4. Test changes

No limit was widened.

| Test | Change |
|------|--------|
| `Stage0CardTest` | Ratios of 4 become 1. Three limits on `Im`-derived values divided by 4, which keeps their relative strictness |
| `T0LimitTest` | New prefactor. Limit `5e-4` becomes `1.25e-4`. The Appendix D `Im` limit goes from 4.0 to `1.25e-4`, because the two now agree to `5.4e-5` |
| `Phase1KkShiftGammaAudit` | Production `Im χ` must equal a quarter of the frozen rung, bit for bit. Frozen values untouched |
| `FermiDiracTest` | `1 < γ < 1.5` becomes `γ < 1` and within `1e-12` of `1 − π²τ²/12`. The old range held only with the wrong `k_F` |
| `Stage2LongitudinalTest` | The two `k_F` definitions must now agree to `1e-12`. The old check required them to differ |
| `Stage5ScrTest` | Charge factor must equal `3/(2π)`. The old check required it to be below 0.1 |
| `PlasmonPoleExtractorTest`, `ZetaRPADielectricTest`, `verify_zeta_rpa_scalar.cpp` | Use the production `v`. Limits unchanged |
| `SumRulesTest` | Uses the production `v`, and the coupled f-sum uses `Im χ` directly. Limits unchanged. **Fails** |

---

## 5. Deferred: `SumRulesTest`

| Check | Result | Limit |
|-------|--------|-------|
| f-sum with against without coupling | Pass, `4.2e-16` | `1e-9` |
| f-sum moment across `q̄` | Pass, `1.0e-6` | `2e-2` |
| Conductivity, two checks | Pass, 0 | `1e-10` |
| Perfect screening | **Fail**, 6.725 against `5.862e-3` | 20% |
| Compressibility | **Fail**, 0.494 against 3.251 | 6% |

**The perfect-screening target does not describe the integral it is compared with:**

- `q²/(8π)` lacks a factor `1/n`. With it the target is 0.196.
- That is also the form for one component at `T=0`. The two-component static response gives `−χ_ee(0)/(2n) = 1.455` at this `q̄`.
- The test integrates `S_ee/ω` at `T>0`. Almost all of it comes from the ion mode below `ω̄=0.1`: 5.63 of 5.65 on a finer grid. The test's own grid is too coarse for that peak.

**The compressibility target** is `q²/(2v_F²)`, a sound-speed form applied at `q̄=2.55`. The static response gives `−χ_ee(0)/(2n) = 0.388` there, and the frequency integral reproduces it.

Both checks passed before only with the uncorrected constants. The test file carries a note to this effect. The aborted run stops at perfect screening, but both values are printed first.

---

## 6. Baseline hashes

sha256 of standard output, or of the named file. Old is the baseline HEAD. Same machine, Release build, `BUILD_PHASE1=ON`.

| Output | Test edited | Old | New |
|--------|-------------|-----|-----|
| `RPATest` | No | `3487d25491a768a242cc26ea30684634ad80e6cce17de6732eb6f1a21ff98707` | `eadcd02ea74b7a60c5457fa2f87727c47c1ecd374d7afb9361a0020d93dea0f4` |
| `LindhardTest` | No | `cbfdb7d6f1d285349addd2c76ce9250a16f221b08c9355afd9f3a3d4ec171ded` | `a21309f2af5609aeb8dbbcd71f3ab44a264591a710125f0a4d47ca6bd195a5c7` |
| `FermiDiracTest` | Yes | `bfddc8ab5fc662c72655077adcab35a4d7122ebc850a56fd3b7d5f94f7c7c1fa` | `557b5854ffc01e6b77870971be760b6b8cac6e800b60ce42bc0a48d06347f68c` |
| `OmegaCutTest` | No | `c1549b8c741e1abe45821692fc67c8c158fdbf59dd3f844506acf8b395b7d754` | `5c1ff481aba167defad55508cd56c36c519cd5ca080a85b7058138049a15b200` |
| `PlasmonPoleExtractorTest` | Yes | `72dfe4784782cdf72b728403ba3e5bab4980f2965d409799e8155d76bdc9e4ff` | `4bfd9a93bddd9ee2bcb9ffbcc6662d0407d4ff6851db7c8d5f92b3784a359417` |
| `ZetaRPADielectricTest` | Yes | `4741d7ac719492184cbc47e6500c3de3e5d88a8b0077ab260bb74b631dc21bc1` | `474b6b786fc56f932f118c9318ec9c6488b30cef4cb42b6f25fda1fd0aa020cb` |
| `SumRulesTest` | Yes | `f9ce025a6f73371ffebb84a1e41462ba3fe2924f874ef6674bfb4fe680674672` | `6a91a665b32247fc41cf063430ad34b38448a606e80a0987c8465dd5e5399bf1` |
| `T0LimitTest` | Yes | `cbf3b131902350b88bafd98c8eaee1453604b5f51639a63e642c8b01cb087fa4` | `26cfd6246b16b060d957e1f1fe88b56ed142773d0e2bd38b235937a9f726601c` |
| `output_t0_limit.dat` | Yes | `d0676db96515e8ac40614e3ff41025fd5c2b2db12e54edaa952dc637752221dc` | `9692d9bd9e5d3ddaf9d595f78236c711ecb7446c44718f86d755695fc2ea13a6` |
| `Stage0CardTest` | Yes | `dcfb8191f493a778ea58014b8e343295bb4225e63d4f32114cdc04bbc84589d7` | `1080dd602c124695e7b7d4ac5da3d997095c4cd477cc6478874834dbf78de4e3` |
| `Stage2LongitudinalTest` | Yes | `561eaa93b8401734b527c429b1c1af1058bbabba6380dd288c2bf31659c42154` | `62bf94d74ff84a6ced9fb003b535410042d23f282c783b5a81b4e3055521c633` |
| `Stage3TransverseDynamicTest` | Label only | `e7402d920b631c0fc650e596396a1790c19f7cbb7a74e6ab2172173b21306bdf` | `bf9f1285473647a98f093af4c648badc2c2575bdfa257d1bc00e680bbc6adc07` |
| `Stage5ScrTest` | Yes | `63f8b35ff76f8f7d49f7994c3c6389f4e2872d671f6c458ad4e8530586c4d7b4` | `1db04942df64627ccadd29fb2ca60bf395e86eef7550f3efe9b8cba305724724` |
| `output_lindhard_rs_t_sweep.dat` | No | `6c2901f2992a35a20398fe4556f29509820562e465b99e8007c3a82becedf114` | `8096fa823dd66e4a106c48c30e980a859d052efba413d14ed4d739ae4762815a` |
| `zeta_rpa_strong_coupling_sweep.dat` | `v` only | `0f54963e2cdce4ac8e868f0e108b1339b6212ca44794f13acda83b8d24f3e39b` | `eaa0f929c44c688b2eeddf795cc4d94d155345733a06cd45a2d3aa09dc065ae1` |
| `zeta_rpa_strong_coupling_rescue.dat` | `v` only | `3363ddabe6d4044881f928e19b5301723ecbc4ec27dd680d6acb8ed4c6eb5412` | `3799ffcfedf26f56496a6e1e1c9e45314c55d17481f47f22b4e1182c5b055999` |
| `Phase1KkShiftGammaAudit` | Yes | `efe62d8a4675e8320d1a453e0b8a310b64d56aae2522ad5fe97d82717ffd7e73` | `af498ec74c269e1c214df7c94dee5fe53caeb188fe065edea3f2073e3f98f331` |
| `Phase1HedinParquetSmoke` | No | `7ac9b2c9578fa425bed0547d67f91d7f2f46a35ffeeacea204bf8767070be670` | `a55a42dad485668960775859c961757f8e0d3e48709a30e4c15e0587826f7a1b` |
| `Phase1InteractionOnSmoke` | No | `76faefaf224c8f3792159fac767e00998e0fe55ce34ee552354f4a8f645d0ea0` | `52fc2f8dfe382931dfa37a0f0b14032fdf83e550fd77d6681e0bb91c7b62c639` |

`LindhardRsTSweep` and `ZetaRPAScalarStrongCouplingVerify` print absolute paths, so only their data files are listed. `Phase1KkVariableGridRungs` prints run times and otherwise gives the same output. The other 20 tests print the same output as before.

**The ladder log is unchanged**, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`.

**Values that moved:**

| Quantity | Old | New |
|----------|-----|-----|
| `RPATest` coupled `ε` | `1.2334 + 3.80274i` | `2.47672 + 0.950686i` |
| `OmegaCutTest` `S_ee`, cut 30 | 0.299717 | 0.961005 |
| `Stage5ScrTest` `m2_0` | `2.333699e-05` | `5.834247e-06` |
| `Stage5ScrTest` `lambda` | 1.675019 | 1.675019 |
| `Phase1HedinParquetSmoke` `r_mix_G` / `r_mix_D` | 0.154491 / 0.330111 | 0.096725 / 0.217722 |
| `Phase1InteractionOnSmoke` `W_norm`, `λ=1` | 0.703625 | 0.506797 |
| CLI scalar roots at `r_s=2`, 10000 K, `Γ=15.6`, of 998: RPA / PolyLog / Zeta | 37 / 95 / 43 | 14 / 103 / 16 |

---

## 7. Guards

| Item | Value |
|------|-------|
| `ctest`, `BUILD_PHASE1=OFF` / `ON` | 24/25, exit `8` / 37/38, exit `8`. Built outside the repository |
| `0.700554` or `7/10` as a calibration constant | Not used |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| `CausalPrimitives.hpp`, `KkFloorDiagnostic.*`, tolerance drafts, Stage 0 card | Unchanged |
| Comparison driver sha256 | `d0e3ed6ae20cf2b888b20fea83558cb9c32b3719f97cc1d31ea0b13c9843586d`. Not committed |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 8. Fact / Inference / Proposal

**Fact.** Production now uses one consistent set of `k_F`, `Im χ`, `v`, and normalization. The edited build agrees with the independent checks in §3. One test fails, for the two checks in §5.

**Inference.** All tracked figures and tables of `ε`, RPA spectra, dispersion, and `S(q)` predate this change and are out of date. Phase 1 smoke residuals recorded in earlier notes describe the old `Im χ`.

**Proposal.** Each needs its own directive:

- **Step 2:** replace the two failing checks with static KK and the plasma frequency at two or more `r_s`. No other test detects a wrong `v`.
- **Step 3:** two-sided `S(q)`, the missing `√(m_i/m_e)` in `S_ei`, and a grid that resolves narrow peaks.
- **Step 4:** an extractor that selects the weakly damped root.
- Regenerate figures only after these.

---

## 9. Non-claims

- **`S(q)` is not yet correct at small `q̄`.** It still omits negative frequencies, `S_ei` is still 42.85 too small, and the grid is still coarse.
- **The extractor still returns the lowest, strongly damped zero of `Re ε`,** not the plasmon. The plasma frequencies in §3 come from the driver's own search.
- Zeta and PolyLog have no independent theory reference here.
- Does not lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Documents that quote `7/40` or the old `k_F` were not edited.
- Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
