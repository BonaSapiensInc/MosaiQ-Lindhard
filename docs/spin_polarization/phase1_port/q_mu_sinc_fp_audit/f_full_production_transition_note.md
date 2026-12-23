# F-full production transition

**Status:** `Q_MU_F_FULL_PRODUCTION_TRANSITION_NOTE`. Production `Re χ` at `τ>0` now uses the edge-resolving rule F-full. `Im χ`, the `τ=0` value, and all public signatures are unchanged. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`quadrature_prototype_comparison_note.md`](quadrature_prototype_comparison_note.md) · [`legacy_audit_grid_freeze_note.md`](legacy_audit_grid_freeze_note.md) · [`production_quadrature_review_criteria_note.md`](production_quadrature_review_criteria_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `9f287764ac8071056af13ce8730491527d476e27`

---

## 1. Ruling

On 2026-12-23 the user adopted the **narrow reading** of Stage 0 card §1 and approved this transition.

- The card binds the named constant `default_kk_sinc_nodes = 128`. The constant keeps its value.
- Production `Re χ` at `τ>0` may use another quadrature.
- The card's text, sign, normalization, and `τ=0` value stay as they are. The card was not edited.

This settles the `PENDING_USER_RULING` item in the criteria note. That note is left as written.

---

## 2. What changed

| Item | Before | Now |
|------|--------|-----|
| `Re χ`, `τ>=0.02` | `N=128` sinc sum | F-full |
| `Re χ`, `0<τ<0.02` | Closed step term plus `N=128` residual sum, `40τ` cut | F-full |
| `Re χ`, `τ=0` | Closed form | Same bits |
| `Im χ` | Closed form | Same bits |
| `default_kk_sinc_nodes`, `sinc_strip_factor`, `singularity_excision_tau_threshold` | 128, 7.0, 0.02 | Same values. Production `Re χ` no longer reads them |
| Plasmon root finder | Could stall next to a root | Minimum step corrected (§3) |

**Differences from the prototype.** None changes a tested sample, where production and prototype agree exactly.

- For `ξ²>4γ` the step term uses a series. The closed form loses digits there, with errors up to 0.5 at `q̄=1e-4`, `ω̄=1e5`. The old code had the same loss below `τ=0.02`.
- The smallest panel next to a Fermi edge has a lower bound of `1e-9` relative to the range.
- A node that lands exactly on `ξ` is skipped.

In a wide scan after the series was added, the relative error against Fp128 is at most `1.9e-9` for `q̄>=0.01` and `ω̄<=1e3`. The largest absolute error is `4.3e-8`, at `τ=1e4`.

---

## 3. Root finder defect

`PlasmonPoleExtractor` stopped finding the two-component root at `r_s=2`, 10000 K, `q̄=0.5`. **The kernel was not at fault.** `Re ε` agrees with the independent reference there and crosses zero at `ω̄=0.884400784324513`.

- `brent_root` took its smallest step away from the far end of the bracket. The bracket then never closed, and the search ended about `1e-12` from the root.
- The same failure occurs for `20·atan(9(1−x))` on `[0.8, 1.5]`, which involves no Lindhard code. The old kernel happened to avoid it.
- The step now goes into the bracket. The tolerance and iteration limit are unchanged.

This edit is outside the quadrature itself. It is included because the transition would otherwise break plasmon extraction.

---

## 4. Changed test expectations

**No tolerance was widened.** Each old failure was compared with an independent value first.

| Test | Old expectation | Why it failed | New expectation |
|------|-----------------|---------------|-----------------|
| `LindhardTest` | Equals the legacy loop within `1e-6` | The legacy loop is wrong by `0.0279` | Equals the thermal average of the `τ=0` form within `1e-8`. Observed `3.2e-15` |
| `T0LimitTest` | `Re χ` at `τ=1e-4` and `1e-2` agree within `1e-4` | The true shift reaches `9.3e-4`. The legacy grid gave about 0 because no node fell in the thermal layer | `τ=1e-4` agrees with `τ=0` within the same `1e-4`. Both `τ` values match the thermal average within `1e-8`. Observed `1.8e-14`. The shift must exceed `5e-4` |
| `Stage0CardTest` | Production is `-0.978325` at `τ=0.05`, `q̄=0.02` | That is the `N=128` value. The independent integral gives `-0.998927` | `-0.978325` stays as a recorded `N=128` value. Production equals the independent integral within `1e-8` and `H[Im χ]/4` within `1e-10`. Observed `1.8e-13` and `3.7e-15`. Every `τ=0` check is unchanged |
| `SumRulesTest` | f-sum within 12% of a fixed right-hand side | Observed 16.8%. The two sides use different normalizations: without coupling the same integral is `8.29`, against `1.10` | The electron f-sum is the same with and without Coulomb coupling, within `1e-9`. The old comparison is printed, not asserted. The other rules and limits are unchanged |
| `ZetaRPADielectricTest` | Zeta and RPA roots differ by more than `1e-4`, **or** the RPA search fails | The true distance is `7.2e-5`. The legacy grid gave `1.21e-4` | Both roots must exist, and their distance must match `−ε/ε′` within 1%. It must also exceed `1e-6`, the limit the first case in this file already uses |
| `PlasmonPoleExtractorTest` | Unchanged | Root finder (§3) | Unchanged, plus the `atan` case |

- **The thermal average** is `∫ Re χ₀(μ) sech²((μ−γ)/2τ)/(4τ) dμ`, with `Re χ₀` the locked `τ=0` form. It shares no quadrature with production.
- **The f-sum check uses `Im χ/4`.** Production `Im χ` is four times the causal partner of `Re χ`, as `Stage0CardTest` already records. With that factor the legacy kernel misses the check by `7.3e-3` at `q̄=2`.
- The perfect-screening error is 18.2% against its unchanged 20% limit, so that margin is thin.

---

## 5. Drift guards

Both guards did their job: they failed once production left the legacy grid.

| Guard | Disposition |
|-------|-------------|
| Frozen audit constants and grid | Kept |
| `Im χ` everywhere and `Re χ` at `τ=0`, bitwise against production | Kept |
| `Re χ` at `τ>0`, bitwise against production | **Retired.** Production no longer uses that grid |
| Frozen rung against the separately coded audit sums | Added. Observed `1.0e-14`, limit `1e-13` |
| Production `Re χ` against the reference, 336 points less `τ=0` | Added. Observed `2.1e-14`, limit `1e-10`. The legacy error at the same points reaches `5.8e-2` |
| Jump at `τ=0.02`, off-ladder ion error, overstated electron shift | Kept as records of the legacy rung. Matching production checks show each error is gone |

**The ladder log is unchanged**, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. It describes the legacy grid, not current production.

---

## 6. Baseline hashes

sha256 of standard output, or of the named file. Old is the baseline HEAD, new is this change. Same machine, Release build, `BUILD_PHASE1=ON`, two identical runs each. Edited tests also print different text.

| Output | Test edited | Old | New |
|--------|-------------|-----|-----|
| `LindhardTest` | Yes | `83d5f2662256a3c4c1af4e87b07c33c59e1a4624c6dad9f2a450a08e3f69577d` | `cbfdb7d6f1d285349addd2c76ce9250a16f221b08c9355afd9f3a3d4ec171ded` |
| `RPATest` | No | `15e17eb74c2a91b276984a40f0eb847308bfae7ee0fabc8b68b6ca54dea5a499` | `3487d25491a768a242cc26ea30684634ad80e6cce17de6732eb6f1a21ff98707` |
| `zeta_rpa_strong_coupling_sweep.dat` | No | `9345860491f44d9d9f33a025742f2de4c650bdcf4bf0f67b473fc3379093967f` | `0f54963e2cdce4ac8e868f0e108b1339b6212ca44794f13acda83b8d24f3e39b` |
| `zeta_rpa_strong_coupling_rescue.dat` | No | `cf0123c266905976ce4456df51999f942c332127ca5bfe7eab442f427c4f5b83` | `3363ddabe6d4044881f928e19b5301723ecbc4ec27dd680d6acb8ed4c6eb5412` |
| `PlasmonPoleExtractorTest` | Yes | `edc902bc01f15a060ca7c8eb953f5e0f781fd61861de4b4c1d9d31db1dc7cb86` | `72dfe4784782cdf72b728403ba3e5bab4980f2965d409799e8155d76bdc9e4ff` |
| `ZetaRPADielectricTest` | Yes | `8f0bfd2fe70a3b621fe522e98c833518d9ce49de212e1e321961d2cec9d55c11` | `4741d7ac719492184cbc47e6500c3de3e5d88a8b0077ab260bb74b631dc21bc1` |
| `SumRulesTest` | Yes | `e602bd3429e2bfa65641b117610fd76b64af6e3381f9a53600b84b63286d6115` | `f9ce025a6f73371ffebb84a1e41462ba3fe2924f874ef6674bfb4fe680674672` |
| `T0LimitTest` | Yes | `c012161b8097a6f306bf7fb0420433170421215738945f30677c21dfd21ca9c0` | `cbf3b131902350b88bafd98c8eaee1453604b5f51639a63e642c8b01cb087fa4` |
| `output_t0_limit.dat` | Yes | `1e99058cfaba41559131e363fcf89afcbfc3cc64e53271a8b82f7f4d4ecfa0af` | `d0676db96515e8ac40614e3ff41025fd5c2b2db12e54edaa952dc637752221dc` |
| `Stage0CardTest` | Yes | `1bdb916d9c3c32eaf2893ef129bc7024caf62891fe7b26c486bc297e9d3bf326` | `dcfb8191f493a778ea58014b8e343295bb4225e63d4f32114cdc04bbc84589d7` |
| `Stage5ScrTest` | No | `1b742d1d586f84e34b225793e307dab8b3aac2c6bf4e535cea68a17b71b4b3de` | `63f8b35ff76f8f7d49f7994c3c6389f4e2872d671f6c458ad4e8530586c4d7b4` |
| `OmegaCutTest` | No | `1d0246dc953a747a51c22f6924d62c5a9eb7b6cfcefaf8652f1b32ad7077398b` | `c1549b8c741e1abe45821692fc67c8c158fdbf59dd3f844506acf8b395b7d754` |
| `output_lindhard_rs_t_sweep.dat` | No | `ddc37deec6b9610c1af9f24339842850112936b11765255d5eb2aed08aa4f48a` | `6c2901f2992a35a20398fe4556f29509820562e465b99e8007c3a82becedf114` |
| `Phase1KkQuadratureSensitivity` | Yes | `dcad81e5662d8fa13184b367adc56efa7021c6dba6e94670e8c6909676cc033b` | `734836124a4e8f986717c3327b0d0778fd0ed28a55307699db48ee3ebd8736ae` |
| `Phase1KkShiftGammaAudit` | Yes | `5493d7352259f8d73f5a101e0c7cb05b4d5b7f890d64ac84b25a65faa58521cd` | `efe62d8a4675e8320d1a453e0b8a310b64d56aae2522ad5fe97d82717ffd7e73` |

The other 25 tests in the `ON` suite give the same output as before.

**Values that moved in unedited tests:**

| Quantity | Old | New |
|----------|-----|-----|
| `Stage5ScrTest` `lambda` | 1.651299 | 1.675019 |
| `OmegaCutTest` `S_ee`, cut 30 | 0.298296 | 0.299717 |
| `RPATest` `ε` | `1.17051 + 3.75909i` | `1.2334 + 3.80274i` |

---

## 7. Guards

| Item | Value |
|------|-------|
| `ctest`, `BUILD_PHASE1=OFF` / `ON` | 25/25, exit `0` / 38/38, exit `0`. Built outside the repository |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Tolerance draft v6 | Unchanged |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 8. Fact / Inference / Proposal

**Fact.** Production `Re χ` at `τ>0` uses F-full. It agrees with three independent checks: the reference integral, the thermal average of the `τ=0` form, and `H[Im χ]/4`. The jump at `τ=0.02` is gone from production. Both test suites pass, and the ladder log is byte-identical.

**Inference.** Results that used the old `Re χ` at `τ>0` carry its grid error. At `r_s=2`, 10000 K, `q̄=0.4` the old kernel gave 24 zeros of `Re ε` between `ω̄=0.02` and 30, where the new one has two. Plasmon and structure-factor results are the most exposed.

**Proposal.** Each needs its own directive:

- Regenerate the tracked figures. They were made with the old kernel and were not touched here.
- Update general documents that call the sinc sum the only production pathway, such as `docs/simulator_architecture.md`.
- Review the factor of four between `Im χ` and `Re χ` wherever both enter one `ε`. It is locked, and it was not changed.

---

## 9. Non-claims

- Does not lift Q-μ HOLD, set `T_min`, or resolve the `mono_hold=0` exception. The ion reversal at fixed `γ=1` is still present.
- Does not re-score any earlier run. Those runs describe the legacy grid.
- Does not show that production is exact. The checks show agreement at the tested points.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md`, `governance_lock.md`, or the Stage 0 card. Does not push this branch.
