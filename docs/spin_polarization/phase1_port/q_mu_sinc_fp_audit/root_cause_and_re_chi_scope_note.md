# Root-cause diagnosis and Re χ review scope

**Status:** `Q_MU_ROOT_CAUSE_RE_CHI_SCOPE`. **Documentation only.** Freezes the five-item root-cause and remediation summary, the pre-edit review scope for production `Re χ`, and the No-Go checklist for spin-polarized CS-RG Hedin–Parquet integration. No code, test, data, figure, quadrature, or spin-polarized RG kernel is changed. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`audit_rebaseline_and_output_hygiene_note.md`](audit_rebaseline_and_output_hygiene_note.md) · [`five_stage_summary_note.md`](five_stage_summary_note.md) · [`f_full_production_transition_note.md`](f_full_production_transition_note.md) · [`../../cs_rg_three_sector_flow_schema.md`](../../cs_rg_three_sector_flow_schema.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-25<br>
**Baseline HEAD (parent / pre-commit):** `b1488439bfceb071396d6d7f6b67644dc8b45c62`

---

## 1. Result

- **The five recorded diagnoses stand as written in the notes already on this HEAD.** None of them is re-scored, and none of them lifts a HOLD or sets `T_min`.
- **Production `Re χ` at `τ>0` is F-full.** Interval `h` is the frozen legacy audit grid. The five-stage `T_min` evidence describes that frozen grid.
- **This note approves no quadrature edit, no ion run, no sub-80 K run, and no CS-RG integration.**
- **Option C stays flag only.** Q2, Q4, and Option B stay unadopted. `evaluate_lindhard` keeps its four-argument signature.

---

## 2. Five-item root-cause and remediation summary

If this summary differs from a linked note, the linked note governs.

### 2.1 Duplicate hash `7fe4ea19`

**Fact.** At the figure regeneration, `output/output_Sq_gamma.dat` and `output/output_Sq_gamma_zeta.dat` shared sha256 `7fe4ea194073ec3c6d3aeb438301b9333dccc743bcd5575012fd0dc30504e081`. `output/output_Sq_gamma_standard.dat` is a different file, sha256 `7057441fffc9892de996130df7646b6c63e20260c4f9286541084d999960d067`. The copy history in `scripts/regenerate_sq_gamma.sh` at `161d0da` wrote one ZetaRPA sweep to the default name, copied it to the ZetaRPA name, overwrote the default with StandardRPA, copied that overwrite to the StandardRPA name, then copied the ZetaRPA bytes back onto the default name. After that restore the default file and the ZetaRPA copy were byte-identical.

**Remediation already recorded.** Gamma-sweep output is now pathway-specific. The CLI still writes the default name. The shared hash was a copy, not two independent sweeps. Details: [`audit_rebaseline_and_output_hygiene_note.md`](audit_rebaseline_and_output_hygiene_note.md) §3 and [`figure_regeneration_note.md`](figure_regeneration_note.md).

### 2.2 ZetaRPA small-`q̄` `1/q^4` neutrality gap and Option C, flag only

**Fact.** Bare Coulomb has `v_ee v_ii = v_ei²`, so the `1/q⁴` terms in `ε` cancel. Locked ZetaRPA weights leave `W_ee W_ii − W_ei²` nonzero, `ε` grows as `1/q⁴`, and every `S_ab` falls as `q²` toward 0. Neutrality as `q → 0` needs all three weights equal. Option B, `W_ei = √(W_ee W_ii)`, removes the `1/q⁴` term and is still not neutral. Compressibility and neutrality together require `W_ab → 1` faster than `q̄²`. Q2 leaves a shifted `q²` coefficient; Q4 returns the StandardRPA slope. `κ` is not fixed by the sum rules.

**Remediation in force.** Option C, flag only. Two-component ZetaRPA rows carry `non_neutral` when the leftover term is more than 1% of static `ε`. Locked weights are unchanged. Q2, Q4, Option B, and the `q`-dependent prototypes are not adopted. The flag does not restore neutrality. Details: [`kf_im_re_transition_step4_note.md`](kf_im_re_transition_step4_note.md) §5, [`zeta_rpa_small_q_and_polylog_criteria_note.md`](zeta_rpa_small_q_and_polylog_criteria_note.md), [`zeta_c_flag_and_polylog_quarantine_note.md`](zeta_c_flag_and_polylog_quarantine_note.md), [`zeta_q_dependent_weight_prototype_note.md`](zeta_q_dependent_weight_prototype_note.md), and [`zeta_compressibility_and_rescue_metric_note.md`](zeta_compressibility_and_rescue_metric_note.md).

### 2.3 PolyLog P1–P7 status and remaining gaps

**Fact.** Rules P1 to P7 stay in force. PolyLog stays refused without `--scalar-diagnostic` and stays out of two-component `S(q)`. Zeros go to `output/output_polylog_rpa_roots.dat`. Dispersion stays at 6 columns. Each zero row carries a status. No row is labelled a plasmon. Tracked plasmon figures omit PolyLog. A PolyLog scalar run now writes `output/output_polylog_rpa_scalar.dat` and does not replace the Zeta `χ` grid.

**Remaining gaps, recorded and not closed here.** The production `Li_s` evaluator was not corrected. In the two recorded states, no PolyLog row passed every check: `r_s=1`, 1e4 K gave 930 `evaluator_unverified` and 69 `strongly_damped`; `r_s=2`, 1e5 K gave 923 and 76. Zeros below `q̄` ≈ 0.5 were recorded as numerical artifacts. `checks_passed` would not make a zero a plasmon. Details: [`zeta_rpa_small_q_and_polylog_criteria_note.md`](zeta_rpa_small_q_and_polylog_criteria_note.md) §5, [`zeta_c_flag_and_polylog_quarantine_note.md`](zeta_c_flag_and_polylog_quarantine_note.md) §3, and [`audit_rebaseline_and_output_hygiene_note.md`](audit_rebaseline_and_output_hygiene_note.md) §4.

### 2.4 Re χ low-`T` `h`-grid versus F-full separation

**Fact.** Current production `Re χ` at `τ>0` is F-full: the Fermi step is closed form and the thermal remainder uses 12-point Gauss–Legendre panels that follow the Fermi edges and `ξ`. `τ=0` is the closed form. The former production sum used interval `h = sqrt(7π/128) ≈ 0.4145` on `N=128` with cut `40τ` and switch `τ=0.02`. Those settings survive only as the frozen audit grid. The recorded five-stage `T_min` evidence, the high-temperature electron probe, and the v6 ion run describe that frozen interval-`h` kernel. Earlier results in this directory describe the former grid. No later five-stage rerun of current production is recorded.

**Remediation already recorded.** F-full was adopted for production `Re χ` at `τ>0`. The jump at `τ=0.02` is gone from production. The ladder log still describes the legacy grid. Q-μ stays on `HOLD`. `T_min` stays `"not_established"` for all three species. Details: [`legacy_audit_grid_freeze_note.md`](legacy_audit_grid_freeze_note.md), [`f_full_production_transition_note.md`](f_full_production_transition_note.md), and [`five_stage_summary_note.md`](five_stage_summary_note.md).

### 2.5 External anchors and `d272b3c` Co-authored-by as non-promoting metadata

**Fact.** Sibling MosaiQ-Keldysh, re-observed read-only at this freeze: HEAD `47344781cb2c8ea90231818421898e8aa69b6ce6`, dirty porcelain **46**, three below the prior lock count **49**. Untracked `artifacts/22_38_d5_live_work/` is present. Dual-Res seal, hash / stat only: sha256 `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, mode `0o444`, mtime `2026-11-18 23:03:58 KST`. `dualres_reads=0`. `lindhard_jellium_dual_used=0`.

Commit `d272b3cfd5f005bf83527e7b9cee48f260c6f518` and later commits on this branch carry one or more `Co-authored-by` trailers from a git hook. Those trailers are metadata only. A trailer is not an approval, a ruling, or a promotion. `allow_promote=0` is unchanged. Details: [`zeta_c_flag_and_polylog_quarantine_note.md`](zeta_c_flag_and_polylog_quarantine_note.md) §5 and [`audit_rebaseline_and_output_hygiene_note.md`](audit_rebaseline_and_output_hygiene_note.md) §5.

---

## 3. Pre-edit Re χ review scope

This section freezes the review that must be read before any quadrature edit. It does not edit quadrature.

### 3.1 What interval `h` names at this HEAD

A pre-edit review of production `Re χ` at interval `h` is a review of the frozen legacy kernel and of its recorded failures. It is not a statement that current production still integrates on that interval. Any later quadrature edit must name which kernel it changes: current F-full, the frozen audit grid, or both.

Limits in force, unchanged v6: `tol_abs` `E_abs <= 1e-6`; `tol_th` `<= 0.1` relative **and** `<= 1e-5` absolute; `t0_delta > 0`; `shift_status` must be able to support a floor. Node survival is not accuracy.

### 3.2 Electron 2450–90 K at interval `h`: `tol_th` and `layer_missed`

Stage 2, sample `q̄=0.50`, `ω̄=0.30`, `ζ=0.05`, judged under v5, production step `h`, Fp64, shift 0 ([`stage2_run_note.md`](stage2_run_note.md)):

| Species | `T` (K) | Kept nodes | `γ=1` `E_abs` | `γ=1` `E_th` | `γ(T)` `E_abs` | `γ(T)` `E_th` |
|---------|---------|------------|---------------|--------------|----------------|---------------|
| majority | 2450 | 4 | `2.03e-04` | 1.000 | `2.03e-04` | 0.566 |
| majority | 1600 | 2 | `8.66e-05` | 1.000 | `8.66e-05` | 0.565 |
| majority | 800 | 0 | `2.16e-05` | 1.000 | `2.16e-05` | 0.565 |
| majority | 300 | 0 | `3.04e-06` | 1.000 | `3.04e-06` | 0.565 |
| majority | 90 | 0 | `2.74e-07` | 1.000 | `2.74e-07` | 0.565 |
| minority | 2450 | 4 | `2.32e-04` | 1.000 | `2.33e-04` | 0.566 |
| minority | 1600 | 2 | `9.90e-05` | 1.000 | `9.90e-05` | 0.565 |
| minority | 800 | 0 | `2.47e-05` | 1.000 | `2.47e-05` | 0.565 |
| minority | 300 | 0 | `3.48e-06` | 1.000 | `3.48e-06` | 0.565 |
| minority | 90 | 0 | `3.13e-07` | 1.000 | `3.13e-07` | 0.565 |

On every electron row at `h`: relative `tol_th` fails, so the AND rule fails; `shift_status` is `layer_missed`; `residual_nodes_near_edge` is 0. Absolute `tol_th` passes at 300 K and 90 K only. `tol_abs` passes at 90 K only, because the whole thermal shift is already below the limit there. At `γ=1`, `t0_delta > 0` passes at 2450 K and 1600 K and fails at 800 K and below. At `γ(T)` it passes everywhere. Refined steps recover the shift; that does not rescue the production step.

The high-temperature probe, sample `q̄=0.60`, `ω̄=0.40`, `γ=1`, temperatures 500, 1000, 1500, 2400 K: `layer_missed` at `h` in every case; `tol_th` fails in every case; `E_th` is 1 to within `5e-6` ([`high_t_electron_probe_note.md`](high_t_electron_probe_note.md)).

Stage 5, new sample `q̄=0.70`, `ω̄=0.25`: both electron species at 2400, 1200, 600, and 80 K fail relative `tol_th` at `h`; `E_th` is about `1.00` at `γ=1` and about `0.54–0.55` at `γ(T)`. Every electron row at the production step is `layer_missed` ([`stage5_run_note.md`](stage5_run_note.md)).

Current F-full production has not been given this same 2450–90 K `tol_th` / `layer_missed` matrix, so those recorded failures do not automatically transfer, and they also do not automatically clear.

### 3.3 Electron 80 K on frozen `h`

Stage 1 at 80 K, same Stage 2 sample: majority `layer_missed` at `h` with reference shift `2.163e-07`; minority `layer_missed` at `h` with reference shift `2.471e-07`. Both become `shift_stable` at `h/4096` ([`stage1_run_note.md`](stage1_run_note.md)). Passing `tol_abs` at 90 K is not a floor.

### 3.4 Sub-80 K `not_run`

Recorded `not_run` electron rows:

| Source | Left out | Reason recorded |
|--------|----------|-----------------|
| Stage 1 | electrons 40, 20, 10, 4, 1 K | run scope; node counts at `h/4096` were arithmetic only |
| Stage 2 | electrons 40 K and below | planned steps do not resolve the thermal layer |
| Stage 2 | electrons above the `τ=0.02` switch, about 2508 K minority and 2681 K majority | switch jump was on `HOLD` for the former kernel |
| v6 ion run | both electron species | v6 adds no electron rule; interval `h` already failed electron `tol_th` |
| Q-μ full `80→0` K ladder | the full ladder | `HOLD`; pre-block, `T=0` numeric run, and S6 CTest are not a full-ladder pass |

Keep every electron temperature below 80 K as `not_run`. Do not mark those rows as failures, and do not mark them as passes. Do not execute the Q-μ `80→0` K ladder from this note. `shift_status` and `layer_missed` belong to the uniform interval-`h` grid. They do not apply as written to F-full panels. Contiguity still applies: a single passing point below a failed warmer point is not `T_min`. `"not_established"` is never recorded as `0`. `not_run` below 80 K blocks any claim that an electron floor exists at or below 80 K.

### 3.5 Non-adopted ion `fd_only` draft

On the frozen interval-`h` grid, every nonzero ion row tested for a floor is `fd_only`. `shift_status` is `"n/a"`. The secondary check (`fd_only_shift_stable` / `fd_only_unresolved`) is diagnostic only and does not support `T_min` (v5 §5, kept by v6). Current production ion `Re χ` at `τ>0` is F-full, not `fd_only`. The frozen-grid tests still require the legacy `τ=0.02` rung to be `fd_only`.

Recorded interval-`h` ion accuracy, unshifted Fp64, examples:

| Run | Sample | Passing numerical rows that still give no floor | Accuracy failures |
|-----|--------|--------------------------------------------------|-------------------|
| Stage 2 | `q̄=0.50`, `ω̄=0.30` | 90, 25, 8 K at `γ=1`; 90, 25, 8, 3 K at `γ(T)` with `γ≤0` | `tol_abs` fails from 3 K down at `γ=1`; 1 K and 0.5 K fail `tol_abs` and `tol_th` under both rules |
| v6 ion | `q̄=0.85`, `ω̄=0.15` | 15 K and 5 K at `γ=1`; 70, 15, 5 K at `γ(T)` with `γ≤0` | 1.5 K and 0.7 K fail `tol_abs` and absolute `tol_th`; 70 K `γ=1` fails `tol_rung` (`3.3e-12` vs `1e-12`) |
| Stage 5 | `q̄=0.70`, `ω̄=0.25` | 80, 20, 5 K: numerical gates may pass, still `fd_only` | 1 K and 0.1 K fail `tol_abs` / `tol_th` |

Without an ion `fd_only` accuracy criterion, `ion_fe` cannot get a floor. That criterion was never drafted in the repository. This note does not add a repository tolerance draft and does not adopt a draft.

The following draft is recorded only as a non-adopted proposal. It is not a v7 file and not authority to run:

| Draft item | Rule |
|------------|------|
| Kernel named | Frozen interval-`h` `fd_only` path only. Current F-full ion `Re χ` is a different kernel and needs a separate draft if a floor is later sought there |
| Limits | All v6 numerical limits, unrelaxed. No new looser number |
| Sample | New `(q̄, ω̄)` unused in Stage 2, Stage 5, and the v6 ion run. Input gate first. Blocked rows stay blocked |
| `γ` rules | `γ=1` and `fixed_density` `γ(T)`. Rows with `γ≤0` stay `gamma_nonpositive_audit=1` and non-promoting |
| Steps / shifts / rungs | Fixed before output. All seven shifts, or five where `γ≤0`. Fp64, Fp128, Fp256 with `allow_promote=0` |
| Truncation | `L/2`, `2L`, `20τ`, `80τ`, no cut at every ion step if v6 labels are requested |
| Secondary check | Still diagnostic. `fd_only_shift_stable` is not `shift_stable` |
| Labels | v6 `floor_diagnostic` remains non-promoting |
| Numerical eligibility, if a later ruling wants one | Unshifted row and every shift meet `tol_abs` and both parts of `tol_th`; `tol_rung`; trend gate; `tol_ref`; `ε_trunc`; `fallback_flag=0`; `mono_hold=1`; `γ>0`. Still not a `T_min` |
| Floor rule | Even a fully passing `fd_only` row cannot support `T_min` until a separate user ruling says that `fd_only` may support a floor |
| Separation | Do not combine this draft with a kernel edit. A rule fitted to new kernel output is invalid |
| Before any new ion run | This draft remains a proposal. v6 stays in force. No run is authorized here |

### 3.6 Required snapshots and drift guards

Required **before** any quadrature code is touched. This freeze does not take those snapshots and does not re-run ctest. The counts below are the CMake inventory at this HEAD plus the last recorded suite at this HEAD.

`simulator/tests/CMakeLists.txt` registers 26 tests when `MOSAIQ_LINDHARD_BUILD_PHASE1` is `OFF` (the default). `simulator/tests/phase1/CMakeLists.txt` adds 13 tests when the option is `ON`, total 39.

Last recorded at this HEAD, out-of-repository Release: `BUILD_PHASE1=OFF` exit `0`, 26/26; `BUILD_PHASE1=ON` exit `0`, 39/39. Legacy ladder log byte-identical, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`.

Current `Phase1KkShiftGammaAudit` / `legacy_grid_freeze()`:

| Guard | Required holding |
|-------|------------------|
| Frozen constants | `kk_legacy_half_nodes == 128`, `kk_legacy_strip_factor == 7.0`, `kk_legacy_cut_multiplier == 40.0`, `kk_path_tau_threshold == 0.02` |
| Frozen grid | `h = sqrt(7π/128)`, 128, cut 40, shift 0 |
| Named production constants | `default_kk_sinc_nodes == 128`, `sinc_strip_factor == 7.0`, `singularity_excision_tau_threshold == 0.02` |
| `Im χ` | production equals one quarter of the frozen rung, bit for bit |
| `Re χ` at `τ=0` | production equals the frozen rung, bit for bit |
| Frozen Fp64 vs audit sums | `worst_frozen < 1e-13` |
| Current production vs reference at `τ>0` | `worst_production < 1e-10` |
| Legacy rung error | `worst_legacy > 1e-2` |
| Compared set | 336 points: four `(q̄, ω̄)` pairs, three `γ` values, `τ` including 0, both sides of 0.02, 0.05, 1.0, and the 1–80 K ladder for all three species |

`Phase1KkQuadratureSensitivity` still records the legacy path-switch jump as `8.0e-3 < jump < 9.0e-3`, requires production to have no jump at `τ=0.02`, and requires production off-ladder ion error `< 1e-12`. `Phase1KkPrecisionLadder` must keep the historical log hash above.

Do not edit frozen values to make a drift guard pass. `KkFloorDiagnostic.*` stays locked unless a matching directive names it. `CausalPrimitives.hpp` stays at sha256 `cff6ae5010ca746cf8a13790bd739350ad65367326d3755a542dcc37d8ec5f3f`. `evaluate_lindhard` stays four-argument.

Two baselines must not be mixed.

**A. Frozen interval-`h` kernel (historical production).** Recorded deltas versus the independent reference, not to be regenerated as current-production values:

| Item | Recorded delta |
|------|----------------|
| Stage 4 production jump at `τ=0.02` | `-8.5e-03`, `-1.0e-02`, and `+3.2e-03` at the three samples. Jump `HOLD` on that kernel |
| Largest recorded production errors at `γ=1` on the former kernel | about `1.1e-02` and `1.2e-02`, near `τ=0.095` |
| Stage 2 electron `E_th` at `h` | `1.000` at `γ=1`; `0.565–0.566` at `γ(T)`, 2450–90 K |

**B. Current F-full production, last recorded at the F-full transition (then later `k_F` / `Im χ` / `v` steps changed more outputs).**

| Item | Recorded holding |
|------|------------------|
| `Re χ` at `τ>0` | F-full. Jump at `τ=0.02` gone from production |
| `Im χ` and `Re χ` at `τ=0` | same bits as before that transition |
| Production vs reference, 336 points less `τ=0` | observed `2.1e-14`, guard limit `1e-10` |
| Wide scan after the series term | relative error vs Fp128 at most `1.9e-9` for `q̄>=0.01` and `ω̄<=1e3`; largest absolute error `4.3e-8` at `τ=1e4` |
| Unedited tests that moved at F-full | `Stage5ScrTest` `lambda` `1.651299` → `1.675019`; `OmegaCutTest` `S_ee` cut 30 `0.298296` → `0.299717`; `RPATest` `ε` `1.17051 + 3.75909i` → `1.2334 + 3.80274i` |

**C. Deltas required before a new quadrature edit, not measured in this freeze.**

Any later quadrature change must, before the edit:

1. Snapshot current production `Re χ`, `Im χ`, and derived `ε` / RPA / `S(q)` / plasmon values on a named grid that includes the 336-point freeze set, the Stage 2 2450–90 K electron rows, 80 K, the sub-80 K ladder temperatures as `not_run` placeholders only, and the recorded ion temperatures.
2. Record sha256 of those snapshots beside the historical hashes, never over them.
3. State the expected sign and size of each moved quantity. Unknown current-production low-`T` `E_abs` / `E_th` stay unknown until a directed pre-edit measurement. This note does not invent those numbers.
4. Keep `evaluate_lindhard` four-argument. Keep `CausalPrimitives.hpp` at the hash above.
5. Expect `τ=0` `Re χ` and all `Im χ` bits to stay put unless a separate ruling changes `Im χ`.

A passing suite is not a `T_min` and not a PHYSICS PASS. Do not widen a tolerance to keep a test green.

---

## 4. No-Go checklist for spin-polarized CS-RG Hedin–Parquet integration

**Present disposition: no-go.** This note does not integrate CS-RG, does not enable CS one-loop, and does not modify spin-polarized RG kernels.

Current holdings that keep the gate closed:

| Holding | State |
|---------|-------|
| CS default | `tree_level_stub`. `β=γ=0`. Integrated `∂_ℓ Γ_ee = 0` |
| `K_ep` | `0`. `Γ_e-ph = g` |
| CS-RG schema | recorded, not executed |
| M3 smokes | `HEDIN_SK_BASELINE` `α=0.35` and `SMOKE_OUTER_PARQUET` `α=1.0` at `T=0`. Labels unmerged. Not Parquet SC |
| AUTH-K5 | OPEN. `spin_polarized{0}` held. KBE `n_spin=1` closed |
| AUTH-K4 / AUTH-K7 | OPEN. Unapproved |
| Q-N1 / Q-WT1 / Q-EP1 | OPEN |
| AUTH-K3 | OPEN. `DEFERRED_OUT_OF_SCOPE` |
| T2 | OPEN. Unapproved |
| T3 | `HELD` / `NON-APPROVED` |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| Cross-feedback | `1_{xfeed,ee} = 1_{xfeed,eph} = 1_{xfeed,phph} = 0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

**Go criteria.** All must be true. One miss is no-go. Each needs a matching explicit user directive. This note supplies none of them.

1. A named directive authorizes spin-polarized CS-RG Hedin–Parquet integration and names the files. Schema equations alone are not that directive.
2. Q-μ `HOLD` is lifted by its own later declaration. Completing audit stages, F-full adoption, or this note does not lift it.
3. `T_min` is no longer `"not_established"` for every species whose finite-`T` `Re χ` would feed the integration, or a separate ruling states that CS-RG may proceed while `T_min` remains unset. No such ruling exists now.
4. Current production `Re χ`, not the frozen interval-`h` grid, has a recorded low-`T` accuracy review covering the temperatures the integrator will use. Interval-`h` electron `tol_th` / `layer_missed` failures remain evidence about the former kernel until that review exists.
5. Sub-80 K rows needed by the integrator are no longer `not_run`, or the directive confines the integrator to `T=0` where M3 smokes already sit.
6. Ion rows used as CS-RG input are not taken from `fd_only` audit rows. If frozen-grid `fd_only` evidence is cited, the §3.5 draft stays unadopted until a ruling accepts an ion `fd_only` floor rule.
7. AUTH-K7 is closed by matching AUTH: no `spin_degeneracy=2` reapplication onto spin blocks; `G_σ` stays per spin; `evaluate_lindhard` stays four-argument.
8. AUTH-K5 is closed by matching AUTH before `spin_polarized=1` or KBE `n_spin=1`. Q-Fe1 `ζ` / `Δ` / occupancy are not those flags.
9. AUTH-K4 is closed by matching AUTH before `chi_spin_retarded` is filled. Jellium SCR / Hedin / Q-Fe1 smoke seeds are not a CS-RG payload.
10. Q-N1 is closed only after continuum Parquet `s/t/u` is settled. Algebraic smoke residuals are not that close.
11. Q-WT1 is closed only by matching close. WT stays diagnostic until then.
12. Q-EP1 is closed only by matching close. Until then `K_ep=0`, and electron Migdal and ion/phonon dual-ω windows stay unmixed.
13. AUTH-K3 remains deferred unless a later AUTH reopens it. No Keldysh ingest.
14. T2 and T3 stay unapproved until matching AUTH. T3 stays `HELD` / `NON-APPROVED`.
15. CS may leave `tree_level_stub` only under that same integration directive. One-loop / flow stays off by default.
16. Electron Migdal `ℓ` / `Λ` and ion/phonon dual-ω `ℓ` / `Λ` stay separate. One cutoff does not cover both.
17. `HEDIN_SK_BASELINE` and `SMOKE_OUTER_PARQUET` stay unmerged. Residuals stay unmerged. `"n/a"` stays a string.
18. `MOSAIQ_LINDHARD_BUILD_PHASE1` stays `OFF` by default. A Phase 1 smoke pass is not CS-RG integration.
19. `physics_sc_claimed` stays `false` and `allow_promote` stays `0` unless a later directive raises them. This note cannot.
20. Dual-Res remains hash / stat only. `dualres_reads=0`. `lindhard_jellium_dual_used=0`. Two-fermion jellium is not Dual-Res.
21. Production mass `1836.15267343` stays separate from Fe mass `55.845 × 1836.15267343`.
22. ZetaRPA stays Option C, flag only. Q2, Q4, and Option B stay unadopted.
23. OFF 26/26 and ON 39/39 still pass, ladder log hash unchanged, frozen-grid guards intact, unless the authorizing directive names the expected test changes.
24. Spin-polarized RG kernels stay unmodified until the authorizing directive names those files. This freeze does not modify them.

**No-go, immediately:** any attempt to treat M3 Hedin / Parquet smokes, CS-RG schema names, F-full prototype agreement, a ctest pass, or this note as CS-RG integration.

---

## 5. Guards

| Item | Value |
|------|-------|
| Locked ZetaRPA weights, `evaluate_lindhard` signature, `CausalPrimitives.hpp` | Unchanged |
| Q2, Q4, Option B | Not adopted |
| Option C | Flag only |
| `0.700554` or `7/40` | Not used |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Last recorded suites at this HEAD | OFF 26/26 and ON 39/39. This freeze did not re-run them |
| Ladder log | Last recorded byte-identical, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. Not rerun here |
| Keldysh HEAD / dirty porcelain, re-observed | `47344781cb2c8ea90231818421898e8aa69b6ce6` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 6. Fact / Inference / Proposal

**Fact.** HEAD at this freeze is `b1488439bfceb071396d6d7f6b67644dc8b45c62` on `feat/lindhard-phase1-port`, parent `161d0da8f530921686e5943cdaf49d0166cfe011`. The shared `7fe4ea19` hash came from copying one ZetaRPA sweep onto two names. Locked ZetaRPA weights still leave a `1/q⁴` neutrality gap; Option C remains flag only. PolyLog P1–P7 are in force; the evaluator was not corrected. Current production `Re χ` at `τ>0` is F-full. Interval `h` is the frozen legacy grid. On that grid, electrons fail `tol_th` and are `layer_missed` from 2450 K through 90 K, and at 80 K. Electrons below 80 K are `not_run`. Ion nonzero floor rows on that grid are `fd_only` and cannot support `T_min` under v6. No ion `fd_only` accuracy draft is in force. Last recorded suites at this HEAD are OFF 26/26 and ON 39/39. Keldysh HEAD is `47344781cb2c8ea90231818421898e8aa69b6ce6` with dirty porcelain 46 versus lock 49. Dual-Res seal matched. `Co-authored-by` on `d272b3c` is metadata only.

**Inference.** The 2450–90 K interval-`h` failures still describe the former production kernel. They do not, by themselves, measure current F-full low-`T` accuracy, and F-full adoption did not set `T_min`. A new ion run without an adopted `fd_only` rule still cannot give `ion_fe` a floor. CS-RG Hedin–Parquet integration remains blocked by Q-μ HOLD, unset `T_min`, OPEN AUTH-K4 / K5 / K7, OPEN Q-N1 / Q-WT1 / Q-EP1, deferred AUTH-K3, and T3 hold.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Do not edit quadrature, spin-polarized RG kernels, or `evaluate_lindhard`. Adopt neither the ion `fd_only` draft nor any CS-RG go. Keep Option C, flag only. Do not adopt Q2, Q4, or Option B. Do not push this branch. Any later kernel edit, ion run, sub-80 K run, or CS-RG integration needs its own directive after the gates in §3 and §4.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not approve a quadrature edit, an ion run, a sub-80 K run, or CS-RG integration.
- Does not re-score earlier runs.
- Does not close Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md`, `governance_lock.md`, or the Stage 0 card.
- Does not push this branch.
