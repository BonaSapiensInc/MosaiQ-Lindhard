# Tracked trace and figure regeneration after Step 4

**Status:** `Q_MU_FIGURE_REGENERATION`. **Figure and trace regeneration under the current production baseline.** Locked ZetaRPA weights are unchanged. Option C, flag only, remains the interim small-`q̄` rule. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`zeta_compressibility_and_rescue_metric_note.md`](zeta_compressibility_and_rescue_metric_note.md) · [`zeta_c_flag_and_polylog_quarantine_note.md`](zeta_c_flag_and_polylog_quarantine_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-25<br>
**Baseline HEAD (parent / pre-commit):** `12e1358d4b1f36e7e32b7a81d1dc64a25e1de06a`

---

## 1. Result

- **Tracked figures now match the current baseline:** corrected `k_F`, two-sided static `S(q)`, Step 4 plasmon extractor, ZetaRPA `non_neutral` flag, and PolyLog rule P7.
- Both suites passed before regeneration: `OFF` 25 of 25 and `ON` 38 of 38, both exit `0`. Builds were outside the repository.
- The legacy ladder log is byte-identical, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`.
- Static `S(q)` figures mark `non_neutral` rows and overlay StandardRPA for `q̄ ≤ 4`.
- Tracked plasmon figures contain no PolyLog branch. The scalar dispersion table has 6 columns.

---

## 2. Gate before regeneration

The gate in [`zeta_compressibility_and_rescue_metric_note.md`](zeta_compressibility_and_rescue_metric_note.md) §7 held:

| Gate | Observed |
|------|----------|
| HEAD / parent | `12e1358d4b1f36e7e32b7a81d1dc64a25e1de06a` / `943f1cd0a17056016b74aef41ac7186c4acdb805` |
| Locked weights, `evaluate_lindhard`, `CausalPrimitives.hpp` | Unchanged. Header sha256 `cff6ae5010ca746cf8a13790bd739350ad65367326d3755a542dcc37d8ec5f3f` |
| Q2, Q4, `W_ei = √(W_ee W_ii)` | Not adopted |
| `ctest` `OFF` / `ON` | exit `0`, 25/25 / exit `0`, 38/38 |
| Ladder log | `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

Builds were Release, outside the repository, with `BUILD_PHASE1` `OFF` and `ON`. The in-repository `simulator/build` binary from 2026-12-21 was not used for the committed figures. A stale in-repository `sweep_lindhard_rs_t` binary was invoked once by the plot script and then replaced by the out-of-repository sweep before the committed figure was drawn.

---

## 3. What was regenerated

| Trace | State | Notes |
|-------|-------|-------|
| Bare Lindhard, `r_s=1`, 1e4 K | `output_lindhard_base_T10000.dat` | `k_F = 1.919158292678 a_0^{-1}` |
| Structure factor, `r_s=1` and `r_s=2`, 1e4 K | `output_structure_factor_rs1.dat`, `_rs2.dat` | ZetaRPA; `non_neutral` column present |
| Plasmon dispersion, `r_s=2`, 1e4 K | `output_plasmon_dispersion_rs2.dat` | 14 finite roots |
| Scalar dispersion, `Γ=100`, `r_s=2`, 1e4 K | `output_zeta_rpa_dispersion.dat` | 6 columns; no PolyLog |
| Static `S(q)` Γ sweep, `r_s=1` | `output_Sq_gamma.dat` and `_zeta.dat` | Two-sided integral, step 0.002, `non_neutral` |
| StandardRPA companion sweep | `output_Sq_gamma_standard.dat` | Same Γ list; no flag column |
| Thermal anatomy Lindhard, `r_s=1` | `T=1000` K and `T=0.01` K | Used by panels a–c |
| `T=0` limit | `output_t0_limit.dat` | Written by `T0LimitTest`; sha256 matches Step 1 |
| `(r_s, T)` sweep | `output_lindhard_rs_t_sweep.dat` | Out-of-repository `sweep_lindhard_rs_t` |

`output/*.dat` files stay untracked, as `.gitignore` requires. Their hashes are the local regeneration fingerprints.

### Trace sha256

| File | sha256 |
|------|--------|
| `output/output_lindhard_base_T10000.dat` | `d78d2f8307505b3de81b3ad1a40f9b43ce568e9b6b6fe529b0bde4fd48e7ddb8` |
| `output/output_structure_factor_rs1.dat` | `a6ce7fa89b6b0c4377d76fa71cf028c45afd0d14f3953dd6fbc42e6176d72b58` |
| `output/output_structure_factor_rs2.dat` | `558f5e2a3025f49c9b6fde1efda60ed7af9e192db5d323f6751ce442d9e35d50` |
| `output/output_plasmon_dispersion_rs2.dat` | `a7eafdd85de52a08360b5bee6f3c43026aa677dcff7a6493dfb86fba4175bd81` |
| `output/output_zeta_rpa_dispersion.dat` | `efbb595c167336cd8f1539454b46899400faead3d09934dd4557a5cf9204fa62` |
| `output/output_Sq_gamma.dat` | `7fe4ea194073ec3c6d3aeb438301b9333dccc743bcd5575012fd0dc30504e081` |
| `output/output_Sq_gamma_zeta.dat` | `7fe4ea194073ec3c6d3aeb438301b9333dccc743bcd5575012fd0dc30504e081` |
| `output/output_Sq_gamma_standard.dat` | `7057441fffc9892de996130df7646b6c63e20260c4f9286541084d999960d067` |
| `output/output_t0_limit.dat` | `9692d9bd9e5d3ddaf9d595f78236c711ecb7446c44718f86d755695fc2ea13a6` |
| `output/output_lindhard_rs_t_sweep.dat` | `8096fa823dd66e4a106c48c30e980a859d052efba413d14ed4d739ae4762815a` |
| `output/output_lindhard_base_T1000.dat` | `89a6c3937d1acdc7b9fac73f6acceb3caa9be624d7f16a04b8e0263fbc3398a2` |
| `output/output_lindhard_base_T0.01.dat` | `97aa24bb22dac76a35bebbdd9a63e485f10de588f7b99ac740a03aec3f414555` |

At `r_s=1`, `Γ=10`, `q̄=0.1`: ZetaRPA `S_ee`, `S_ii`, `S_ei` = 0.01250, 0.00536, 0.00413 with `non_neutral=1`. StandardRPA gives 0.08358, 0.07527, 0.07414. The pairing overlay exists because those values still differ.

Flagged ZetaRPA rows: 270 of 3996. At `Γ=10` the last flagged `q̄` is 2.10. The `r_s=1`, 1e4 K contour run flagged 56 of 999 `q̄` values, last at 2.85.

---

## 4. Non-neutrality and PolyLog

- **Option C, flag only.** Locked weights are unchanged. Static `S(q)` figures draw open markers on `non_neutral=1` rows. `S(q, ω)` contours draw a dashed line at the last flagged `q̄`.
- **StandardRPA pair.** `scripts/plot_Sq_gamma.py` requires `output_Sq_gamma_standard.dat` when the primary file is ZetaRPA, and overlays StandardRPA for `q̄ ≤ 4`.
- **P7.** `scripts/plot_plasmon_dispersion.py` draws the Step 4 two-component branch. `scripts/plot_zeta_rpa_dispersion.py` draws StandardRPA and ZetaRPA only. PolyLog zeros were not requested and do not appear.
- Scalar dispersion header is now `scalar plasmon comparison (StandardRPA / Zeta-RPA)`.

Plot and export scripts changed only where the regenerated files required it: neutrality markers, the StandardRPA companion, and an optional `MOSAIQ_SIMULATOR` path so regeneration need not use `simulator/build`.

---

## 5. New figure sha256

Tracked copies under `output/` and `manuscript/figures/` match.

| Figure | sha256 |
|--------|--------|
| `chi_e_re.pdf` | `a6f713b701f86bbbed648bc8afb1d4c8df3531335b752ba940cf343cd075fe0d` |
| `chi_e_im.pdf` | `51a33ed751dab4a2de5f69519c4191123711298c0b34ba87a7c3c217d450ccba` |
| `chi_i_re.pdf` | `343d6cecf55e58ec9567181859fd1e3de862a4ad8991b030cc42b6b0501fd00e` |
| `chi_i_im.pdf` | `76a83fe18c8b5f069ddc6b98fec26ea3c1da05b9ea1b457b0f56b5c1d437a89f` |
| `chi_ei_re.pdf` | `378cb376d56670b4f1715463259184c3b621f5529f3b1d7fb9114b7b5fb69a73` |
| `chi_ei_im.pdf` | `9e6d3de31963700a82da719839208eb5bbdafc457e67590e65ad64c131130e25` |
| `S_ee_contour.pdf` | `d88741126911ae281e4fdbb27094acd3b0f4abdef5ba269078d94bb88a0b82aa` |
| `S_ii_contour.pdf` | `ab4ec70033b8e21ebd19158c1cc6798e42f9ef8aae73eb25ccf3743c4b73496f` |
| `S_ei_contour.pdf` | `90f9d2cc35eb9aa8b8f3360b6a5cc75f5715e290118c1b1cda4feb50fcd77b8f` |
| `Sq_gamma_ee.pdf` | `d724d9e3cd0200560ae171b54e9c706d1f572ff137c638167a80b00e3729f82a` |
| `Sq_gamma_ii.pdf` | `d8ae02c978640113a2e132037cd7e4f4b76f7683d01a201b0ca29777b8e98652` |
| `Sq_gamma_ei.pdf` | `90f7221c5a5f5c1e3c69ef69d0596ac06876e4b4305db8478879e040377d5a25` |
| `plasmon_dispersion.pdf` | `61a055d711f1d4a9c1dae5345cdf745dec1b605815d07ede353df6453de09d02` |
| `zeta_rpa_dispersion.pdf` | `6425176399be89e67569fa0186d8db658ef6d6710c751a2705bc23f9ceb40034` |
| `thermal_anatomy_a.pdf` | `24b31d9948ced2b6cf9448274ec9cda2c4d0751674c41df61e82b5caaf98ea27` |
| `thermal_anatomy_b.pdf` | `1ad95578d50c45993afcdf069909225f58fbd1677397a9ceccd1a016dd7785c6` |
| `thermal_anatomy_c.pdf` | `adc47de9b844ea50f8b44cc1a70d909de3d83ea3cd209e5bee32fce7c5e6a370` |
| `thermal_anatomy_d.pdf` | `d91685b3bdc927f55da5ffd0c07c0858804dd4cfa675a0e5f4003c511511ae31` |
| `t0_analytic_re_contour.pdf` | `1a4005eec9b2069018bd3ccd6933a7c710e895d47bc83ef91dfcbe3c898988bb` |
| `t0_analytic_im_contour.pdf` | `41b4d437734c7865ad71a9626c830cb6edb6568d64916cd49b4d484d2bfbcbf1` |
| `t0_limit_validation.pdf` | `5a77786c87cade03ea3382ddb424e384a4c104bd11fbb0abccaafc92a6443541` |
| `lindhard_rs_t_excision.pdf` | `d713548a862a67515c972771c38479acaf2ec44d513c4f7eb0ec9e9b3894ffd5` |

`lindhard_rs_t_excision.pdf` is tracked under `manuscript/figures/` and also written under `output/`. `zeta_rpa_dispersion.pdf` is tracked under `manuscript/figures/`.

---

## 6. Superseded-figure ledger

Hashes below are the Stage 1 HEAD copies, before this regeneration.

| Figure | Old sha256 |
|--------|------------|
| `chi_e_re.pdf` | `ed3eb0ad4472bff129fb5bd966023f5680ca6f497d27e393f2a484cc709d235e` |
| `chi_e_im.pdf` | `bc5e2ade2e45b3da835bf40e8e5a3b61542a500e84b825615516982ed1ce4ea3` |
| `chi_i_re.pdf` | `c6e87be24434abb7dd430dd5c29f44f6ed88ac6dc98c800e5ad47e05aad64eb7` |
| `chi_i_im.pdf` | `b33c6693b536377b12b8f2877364e73d7d22e07c224dc4cb302ac9b3dd047347` |
| `chi_ei_re.pdf` | `2dba1d2fa35efc7111279857de717780d5e02d41d7219d6ee268a652b64d60ba` |
| `chi_ei_im.pdf` | `b852afafc5a763d31b5627b5a29a2809a9d3d70849e0cde06c88af9c2938d623` |
| `S_ee_contour.pdf` | `04417b1a0b12a87af0f9080303128249167a8ca66949037de466cbf7df905faf` |
| `S_ii_contour.pdf` | `ed244399c7575e676ca55734fb5872238d300cfe94481c59c0ceefcb02334690` |
| `S_ei_contour.pdf` | `3bda4c851dbdf5ca3e5d2946d871b5dd399f4e0b7cfd5a43fe621218e52df9fd` |
| `Sq_gamma_ee.pdf` | `979f507111af1393e922416e8cb6680eb2fae235641dccbf1950c8fa3795b121` |
| `Sq_gamma_ii.pdf` | `7159ae8390efe2050d3bfd65f86c46bb4f4b04c5fe4fb473f180d359525bc3b4` |
| `Sq_gamma_ei.pdf` | `df0d0c4d008553320a053f5b987dd8695de4f5ee99a5211601a84a57188ee1b6` |
| `plasmon_dispersion.pdf` | `4ec4f6ba404bc2c98b25c8b94e318a978871374342e65adf308faa67558228b3` |
| `zeta_rpa_dispersion.pdf` | `03a8cd75d4fc85114ebacd77d237188ef9bb3ca039514f955a8acc3048d7e25c` |
| `thermal_anatomy_a.pdf` | `03e10c173cce64195730d8060ab3553ae66f163b4a1d71d47d47a4ae01c6d74f` |
| `thermal_anatomy_b.pdf` | `1f529dc37754c3c94192f825d1e21ca07579fd52b339acaaf53cea727785e7e1` |
| `thermal_anatomy_c.pdf` | `2c8b3b332254a04baf1098e3a42d338f03d7419d29e3fe6117899070c92989ea` |
| `thermal_anatomy_d.pdf` | `c70584c1b40cb353edffc2050426bf220028f70c36ad7c0f96ea197f6ffe469b` |
| `t0_analytic_re_contour.pdf` | `331391b2d7cbf55ee231d2b34a703b0ed952237893da7196beb3922ff004d8e2` |
| `t0_analytic_im_contour.pdf` | `c677cb94013602b7daa7a19bafbf4eb9b488e93bc8d4e41ab22a725c0bb79e8b` |
| `t0_limit_validation.pdf` | `7b03719a9ddabfe80f5471f4bb7eaa5f4db6dfe102f0c2ba819fd4350d674c6c` |
| `lindhard_rs_t_excision.pdf` | `9f35b4bd2dd1a871d14afafe24fc22911e025d0162a65d262b93840aa17ecb2f` |

The superseded static `S(q)` sweep used a coarse mesh `om_step=0.02` and stored `k_F` from the old prefactor 1.70448. Those traces are gone from the working tree.

---

## 7. Guards

| Item | Value |
|------|-------|
| Locked ZetaRPA weights, `evaluate_lindhard` signature, `CausalPrimitives.hpp` | Unchanged |
| Q2, Q4, `W_ei = √(W_ee W_ii)` | Not adopted |
| Core physics constants | Unchanged |
| `0.700554` or `7/40` | Not used |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Keldysh HEAD / dirty porcelain, re-observed | `ae76ae9f68b67395bb119114dbdaee5df46448cd` / **46**. Start-of-handoff observation `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Last Project observation the same start HEAD and dirty **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only; this regeneration did not write to Keldysh |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 8. Fact / Inference / Proposal

**Fact.** Every tracked manuscript figure in this set was regenerated. Static ZetaRPA `S(q)` at small `q̄` remains below the StandardRPA pair, and those rows are marked. Plasmon figures show no PolyLog branch.

**Inference.** The figures now display the known neutrality gap instead of hiding it. They do not close that gap.

**Proposal.** Keep option C, flag, until a later directive scores a compressibility-based `W_ab(q)` with the metrics in the compressibility note. Do not treat these figures as a weight adoption.

---

## 9. Non-claims

- Regenerated figures are not a PHYSICS PASS and do not lift Q-μ HOLD.
- Agreement of a figure with the current baseline does not validate ZetaRPA at small `q̄`.
- Does not change any locked weight, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
