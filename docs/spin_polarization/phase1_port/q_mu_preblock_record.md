# Phase 1 port — `ω≈μ` pre-block record (Q-μ1–Q-μ7)

**Status:** Engineering record of the measured Q-μ1–Q-μ7 pre-block and the M2 `fp_slope_128_256` audit. Not a PHYSICS / SC promotion.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`kk_precision_ladder.md`](kk_precision_ladder.md) · [`governance_lock.md`](governance_lock.md) · [`roadmap.md`](roadmap.md)  
**Branch:** `feat/lindhard-phase1-port`  
**HEAD at measurement:** `17196c4b136d58a747b2fd289498750f96e3eef3`  
**Anchor:** `ddcc132c37b9970d01c8409964bb3873f8cb06cd`  
**Authored:** 2026-12-21

---

## 0. Scope of this record

This file records the low-T `ω≈μ` pre-block on the M2 ladder. It measures the 80 / 40 / 20 / 10 / 4 / 1 / 0 K rows for `electron_majority`, `electron_minority`, and `ion_fe` (`M_Fe/m_e = 55.845 × 1836.15267343 = 102539.94604769835 ≈ 1.0254e5`).

`MOSAIQ_LINDHARD_BUILD_PHASE1` remains **OFF** by default. `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. Production `ion_mass_ratio` remains `1836.15267343`. The public bridge `simulator/include/mosaiq_lindhard/` and the `evaluate_lindhard` signature are unchanged.

This record does **not** rewrite historical M2 commit `17196c4b136d58a747b2fd289498750f96e3eef3`. It does not plant an ion `t0_delta` tolerance. It does not declare a full low-T ladder physics pass.

Fact and Inference are kept apart. A measured boundary is a Fact. A conversion that is not itself a measured absolute window is an Inference.

---

## 1. Seeds used by the measurement

Hodge bcc Fe `r_s = 2.1169` is a density seed only. `k_{Fσ} = (6π² n_σ)^{1/3}`. Electrons use `E_F = ½ k_F²`. Ions use `E_F = k_F² / (2 M_Fe)`. `k_B = 3.1668114×10^{-6}` Ha/K.

| Quantity | ζ = 0.05 Fact | ζ = 0 Fact |
|----------|---------------|------------|
| `n` | `2.5165778046094395e-02` | same density seed |
| `k_F↑` | `9.2145377525080951e-01` | `9.0658901822358784e-01` |
| `k_F↓` | `8.9122013361220331e-01` | `9.0658901822358784e-01` |
| `k_F,ion` | `1.1422305876634251e+00` | from total `n` |
| `E_F↑ = μ↑` | `4.2453852996198471e-01` Ha | `4.1095182398180446e-01` Ha |
| `E_F↓ = μ↓` | `3.9713666327787678e-01` Ha | `4.1095182398180446e-01` Ha |
| `E_F,i = μ_i` | `6.3618656225303282e-06` Ha | same ion scale |

At `ζ=0` the majority and minority Fermi surfaces coincide. At `ζ=0.05` they split.

---

## 2. Measured Q-μ1–Q-μ7 table

Default ladder sample: `q̄ = 0.50`, `ω̄ = 0.30`, `γ = 1`. Counted edge probe: `q̄ = ω̄ = 1`.

| ID | Question | Measured rule | Fact | Inference |
|----|----------|---------------|------|-----------|
| **Q-μ1** | Absolute Hartree or reduced `ω̄≈γ` | Per-species reduced window. Absolute `ω = ω̄ E_{F,species}` and `μ = γ E_{F,species}` are logged beside the reduced predicate | Reduced default distances are identical on all three species: `ξ₊=0.55`, `ξ₋=0.05`, `|ξ₊²−γ|=0.6975`, `|ξ₋²−γ|=0.9975`, min `0.6975`, `blocked=0`. Absolute default `ω`: majority `1.2736155898859541e-01`, minority `1.1914099898336303e-01`, ion `1.9085596867590986e-06` Ha. Absolute `|μ−ω|`: majority `2.9717697097338930e-01`, minority `2.7799566429451372e-01`, ion `4.4533059357712297e-06` Ha | One absolute Hartree window cannot cover electron and ion rows. The reduced predicate is the shared test; the absolute axis is species-local |
| **Q-μ2** | Half-width `δ_μ` | `δ_μ = 0.05` on `|ξ_±² − γ|` in reduced coordinates. Independent of `T` | At `q̄=0.50` the first blocked interval is `ω̄ ∈ [0.7246794344808963, 0.7746950765959599]` from `ξ₊² ∈ [0.95, 1.05]`. The second interval is `ω̄ ∈ [1.2246794344808962, 1.2746950765959600]` from `ξ₋`. Edge `q̄=ω̄=1` has min `0` and is blocked. The same predicate holds at every ladder `T` | `δ_μ=0.05` is not a multiple of `k_B T` and not an absolute `E_F` width. At 80 K, `0.05/τ↑ = 83.8`; at 1 K, `6703`. Ion `τ` at `T≥1` K is larger than `0.05`. Naive `0.05 E_F` widths (`2.1227e-2`, `1.9857e-2`, `3.1809e-7` Ha) are conversions, not a measured absolute window |
| **Q-μ3** | `q_floor` versus `ω≈μ` as `q→0` | Reject `q=0` first. Then apply `δ_μ` on the surviving `q` | Stage 0 card: a value computed at `q=0` is not card state. Stage 0 `q→0` sample `q̄=1e-4`, `ω̄=0`: min `0.9999999975`, unblocked. Export floor `1e-8 max(k_F↑,k_F↓) = 9.2145377525080952e-09`: min `1.0`, unblocked. Mesh `default_q_min=0.1`, `ω̄=0.30`: min `1.1025`, unblocked. Default `q̄=0.50` sits above both floors. The ladder throws on `q̄=0` | `q_floor` and `δ_μ` do not collide on the measured default, mesh, Stage 0, or export samples. `q=0` remains forbidden as a ladder state |
| **Q-μ4** | Majority / minority windows | Two absolute windows when `μ↑≠μ↓`. One window when `ζ=0` | `ζ=0.05`: `μ↑ ≠ μ↓` as in §1. `ζ=0`: `μ↑ = μ↓ = 4.1095182398180446e-01` Ha. Reduced `γ=1` is used for each species | Polarization splits the absolute electron windows. The reduced test stays the same because each species is reduced by its own `E_F` |
| **Q-μ5** | Ion `μ_i` and electron `μ_e` overlap | Keep per-species windows. Log the overlap only | Mapping the majority absolute default `ω` onto the ion reduced axis gives `ω̄_i = 2.0019529890343620e+04`, min `|ξ²−γ| = 4.0077156632791644e+08`, `blocked=0`. Log field `q_mu_overlap_logged=0` | The same absolute electron `ω≈μ_e` lands far from the ion reduced window. Overlap is a log field, not a merged window |
| **Q-μ6** | Evaluation point or KK-sum nodes | Evaluation-point pre-block only | `q_mu_eval_preblock=1`, `q_mu_kk_node_preblock=0`. KK nodes `kh` are not removed from the sinc / CPV sum | Integration-node exclusion remains a separate decision. This record does not open it |
| **Q-μ7** | Same window at `T=0` `pole_only` | Yes. Same `δ_μ=0.05` predicate | At `T=0` every species is `τ=0` `pole_only`. Default sample remains unblocked. Edge probe remains blocked. `q_mu_t0_same_window=1` | The edge is sharpest at `τ=0`. The window is not relaxed on the `pole_only` row |

Blocked points are counted with `omega_near_mu_blocked=1`. They are not discarded. The default sweep stamps `omega_near_mu_blocked=0` on the default sample and increments `omega_near_mu_blocked_count` to `1` from the counted edge probe.

---

## 3. Ladder `τ` and path tags

The Q-μ predicate itself does not depend on `T`. The ladder still records species `τ` and `path_tag` at each temperature. `k_B = 3.1668114×10^{-6}` Ha/K.

| `T` (K) | `τ↑` | `τ↓` | `τ_ion` | electron tags | ion tag |
|---------|------|------|---------|---------------|---------|
| 80 | `5.9675363746768942e-04` | `6.3792879234303890e-04` | `3.9822424274852288e+01` | `mixed` / `mixed` | `fd_only` |
| 40 | `2.9837681873384471e-04` | `3.1896439617151945e-04` | `1.9911212137426144e+01` | `mixed` / `mixed` | `fd_only` |
| 20 | `1.4918840936692235e-04` | `1.5948219808575972e-04` | `9.9556060687130721e+00` | `mixed` / `mixed` | `fd_only` |
| 10 | `7.4594204683461177e-05` | `7.9741099042879862e-05` | `4.9778030343565360e+00` | `mixed` / `mixed` | `fd_only` |
| 4 | `2.9837681873384470e-05` | `3.1896439617151948e-05` | `1.9911212137426144e+00` | `mixed` / `mixed` | `fd_only` |
| 1 | `7.4594204683461174e-06` | `7.9741099042879869e-06` | `4.9778030343565360e-01` | `mixed` / `mixed` | `fd_only` |
| 0 | `0` | `0` | `0` | `pole_only` | `pole_only` |

Default-sample `blocked` is `0` on every row of this table. Edge-probe `blocked` is `1` on every row.

---

## 4. `fp_slope_128_256` audit

Schema sources:

- [`grok_port_report.md`](grok_port_report.md) §3.3.2 writes `slope = log(t0_delta_256 / t0_delta_128)`.
- [`kk_precision_ladder.md`](kk_precision_ladder.md) §6 names `fp_slope_128_256` as the “convergence slope” and does not repeat the formula.
- Historical M2 commit `17196c4` implements `fp_slope_128_256 = t0_delta_256 / t0_delta_128` when `t0_delta_128 > 0`, else `0`.

**Finding (Fact).** The logged M2 key is the **ratio/delta**, not the grok log-of-ratio. The two numbers are distinct on every measured Fp64 line. This working-tree audit keeps `fp_slope_128_256` on the historical M2 ratio and records the grok log-of-ratio in `fp_slope_log_ratio`. Historical commit `17196c4` is not rewritten.

| Species | `T` | `t0_delta_128` | `t0_delta_256` | logged ratio | grok `log(ratio)` |
|---------|-----|----------------|----------------|--------------|-------------------|
| electron majority / minority | all ladder `T` | `3.1851294222001170e-17` | `5.9664999599959291e-38` | `1.8732362705295002e-21` | `-4.7726619391864411e+01` |
| `ion_fe` | 80 | `2.9431743563297087e-14` | `9.5423446147398933e-36` | `3.2421948071876017e-22` | `-4.9480621535777303e+01` |
| `ion_fe` | 40 | `3.6316534820445254e-15` | `2.9692115566188252e-36` | `8.1759219906279088e-22` | `-4.8555678553716888e+01` |
| `ion_fe` | 20 | `2.1459310928782627e-15` | `1.5662933683811320e-36` | `7.2988987091860310e-22` | `-4.8669148570850780e+01` |
| `ion_fe` | 10 | `1.2239327925190063e-15` | `7.9840390411041273e-37` | `6.5232658932783227e-22` | `-4.8781496891463867e+01` |
| `ion_fe` | 4 | `1.0668539364041949e-15` | `9.2283315639320199e-37` | `8.6500421932508253e-22` | `-4.8499307847104646e+01` |
| `ion_fe` | 1 | `1.9381857247230080e-16` | `6.2336244356943973e-37` | `3.2162162563576118e-21` | `-4.7186081359926717e+01` |
| `ion_fe` | 0 | same as electron `pole_only` | same | `1.8732362705295002e-21` | `-4.7726619391864411e+01` |

These first-run deltas are measured baselines. No ion tolerance is planted from the electron `T0LimitTest`.

---

## 5. Audit-only flags

| Field | Observed | Meaning |
|-------|----------|---------|
| `omega_near_mu_preblock_memo` | `1` on every ladder line | Memo only. Does not raise a rung |
| `allow_promote` | `0` | Auto-promote remains forbidden |
| Fp64 `ulp_downcast` / `overflow` / `underflow` / `fallback_flag` | `0` on the default sample | Quiet production-rung downcast |
| Fp128 / Fp256 `ulp_downcast` | `1` on the inspected high-rung lines | Inexact downcast. `allow_promote` stays `0` |
| `overflow` / `underflow` / `fallback_flag` | `0` on the inspected ladder lines | Hazardous downcast, if present, remains `audit_only` and is not fed into `G` |
| `physics_sc_claimed` | `0` | Label firewall held |
| `lindhard_jellium_dual_used` | `0` | Dual-Res unused |

`omega_near_mu_preblock_memo` and the downcast flags stay `audit_only`. They do not authorize production promotion.

---

## 6. CTest and locks

Observed on 2026-12-21 after the Q-μ assertions were added.

| Configuration | Count | Result |
|---------------|-------|--------|
| `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` | 25 | **25/25 passed** |
| `MOSAIQ_LINDHARD_BUILD_PHASE1=ON` | 30 | **30/30 passed**, including `Phase1KkPrecisionLadder` |

ON logs emit `physics_sc_claimed=0`. `lindhard_jellium_dual_used=0`.

| Guard | Observation |
|-------|-------------|
| Branch / HEAD | `feat/lindhard-phase1-port` @ `17196c4b136d58a747b2fd289498750f96e3eef3` |
| Keldysh dirty porcelain | **47**. Read-only. Local `origin/main` `ba90e76d2c3f5735cab541086a2921644c13361f`. Checkpoint remains `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime | `0o444`, `2026-11-18 23:03:58 KST` |
| Excluded from staging | `cspell.json`, `scripts/__pycache__/`, `simulator/output/` |
| Commit / push | None. Review of the measured numbers is still required |

---

## 7. Code and test lock

`Phase1KkPrecisionLadder` checks the measured rules:

- `δ_μ = 0.05`, default min distance `0.6975`, edge probe blocked
- `q=0` rejected before the reduced window
- per-species `μ` / `E_F` / absolute `ω`
- `ζ=0` majority/minority coincidence
- overlap log `0` on the default electron-to-ion map
- evaluation-point pre-block, KK nodes retained, `T=0` same window
- `fp_slope_128_256` equals the M2 ratio and differs from the grok log-of-ratio
- memo present, `allow_promote=0`, `physics_sc_claimed=0`

---

## 8. What this record does not do

- Rewrite historical M2 commit `17196c4b136d58a747b2fd289498750f96e3eef3`
- Change `fp_slope_128_256` silently from ratio to log-of-ratio
- Plant an unmeasured ion `t0` or pre-block tolerance
- Repair the Stage 0 card edge NaN
- Lift the pre-block in order to declare the ladder passed
- Open AUTH-K1–AUTH-K12, or treat `lindhard_jellium_dual_used=1` as an AUTH ticket
- Claim PHYSICS PASS / SC / Dual-Res usage
- Merge into `main` or push

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`.
- `physics_sc_claimed=false`.
- Q-μ closure is an engineering pre-block record. It is not Stage 0–5 completion or Keldysh AUTH.
