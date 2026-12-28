# StandardRPA baseline re-fixing

**Status:** `STANDARD_RPA_BASELINE_REFIX_PROCEDURE`. Procedure, record format, and the recorded run at `f4df9fa`. `R0` remains `HOLD`, and the baseline is not declared fixed until the user confirms it separately. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`.<br>
**Channel:** Oculus.<br>
**Code baseline:** `f4df9fab32601369b39d7e4d55091b8543a93c9d` (`feat/num-r0-xi-diff-001-impl`, NUM-R0-XI-DIFF-001-IMPL)<br>
**Baseline record sha256:** `11369ccf80efb5f75e6067aab4d1be62b0e7913f50119008fa0bbb39d64005f3`<br>
**Parents:** [`../phase1_port/kim_moriya_intersection_control_grid_convention.md`](../phase1_port/kim_moriya_intersection_control_grid_convention.md) · [`../phase1_port/q_mu_sinc_fp_audit/zeta_compressibility_and_rescue_metric_note.md`](../phase1_port/q_mu_sinc_fp_audit/zeta_compressibility_and_rescue_metric_note.md)<br>
**Authored:** 2026-12-28

---

## 1. Specification

| Item | Rule |
|------|------|
| Pathway | `ResponsePathway::StandardRPA`, passed explicitly. The default of `evaluate_rpa_response` and `integrate_static_structure_factor` is `ZetaRPA` |
| Control | `ζ = 0` |
| Coordinates | One absolute `(q, ω)` in atomic units for every species |
| Spin species | `n_σ = n(1±ζ)/2`, `k_Fσ = (6π²n_σ)^{1/3}`, `E_Fσ = k_Fσ²/2` |
| `D_σ` | `3n_σ/(2E_Fσ)`, applied once per spin through `density_of_states_spin` |
| `γ_σ` | `make_polarized_longitudinal_pair_path_b_from_zeta` (`g_s = 1`, requires `T > 0`) |
| Electron response | `χ_e = D_↑ χ̃_↑ + D_↓ χ̃_↓` from `natural_longitudinal_charge_sum` |
| Ion response | `χ_i = D_i χ̃_i(q/k_Fi, ω/E_Fi)` with `D_i = 3n/(2E_Fi)` and `ion_mass_ratio = 1836.15267343` |
| Coulomb | `coulomb_potentials_rational(q/k_F, k_F)` with the unpolarized `k_F` |
| Assembly | `evaluate_rpa_susceptibility(χ_e, χ_i, v)` and `evaluate_dielectric(χ_e, χ_i, v)` on natural-unit responses |
| Spin window | `0 < q̄_σ ≤ 0.25` and `0 ≤ ω̄_σ ≤ 0.15` for both species, `|ζ| ≤ 0.2` |
| `q` handling | Reject `q = 0` first, then `q_floor = 1e-4` on `q̄_σ` |

The Phase 1 smokes use one reduced coordinate for all species and no `D_σ`. They are not inputs to this baseline.

---

## 2. Two grids

| Grid | Points | Purpose |
|------|--------|---------|
| Charge grid | `q̄ = 2` for `f`-sum, conductivity, static KK; `q̄ = 0.1` for the plasma frequency; `q̄ = 0.02` for `S_zz` | Reproduces `SumRulesTest` |
| Spin grid | Absolute `(q, ω)` inside the spin window for both species | `ζ = 0` control and `ζ ≠ 0` comparison |

States: `r_s = 1, 2, 5` at `10^4` K. Polarizations: `ζ = 0, 0.05, 0.1, 0.2`.

Inside the spin window the plasmon is undamped, so a frequency grid misses its weight. Frequency moments on the spin grid therefore add the undamped pole by its residue, or are recorded as `"n/a"` with the reason `undamped_pole`.

---

## 3. Procedure

1. Build outside the repository from the baseline commit with Apple clang 21.0.0, `-O3`, x86_64. Run `SumRulesTest` and compare its stdout sha256 with `b47a98b8770a85a845b79fb8cb3f62f270a0ac9a250c4e145ea855c9a638bad5`. Run `LindhardXiDiffRegressionTest` (§9).
2. Build each `PlasmaContext` and the spin pair. Check `n_↑ + n_↓ = n`.
3. `ζ = 0` control: compare `χ_ee`, `χ_ii`, `χ_ei` from the spin-resolved assembly with `evaluate_rpa_response(..., StandardRPA)`.
4. Run the sum rules of §4 at `ζ = 0` on the charge grid.
5. Run the same rules on the spin grid for each `ζ`.
6. Record every residual in the format of §5. Compare the sha256 of the whole record with `11369ccf80efb5f75e6067aab4d1be62b0e7913f50119008fa0bbb39d64005f3`.
7. Fix the baseline only after all `ζ = 0` rows pass and the user confirms the release of the `R0` `HOLD`. `diagnostic` rows carry no limit and do not block this step. `ζ ≠ 0` rows are recorded as comparisons.

The `commit` field of each row names the commit that introduced the evaluator. A descendant whose evaluator is unchanged writes `f4df9fab32601369b39d7e4d55091b8543a93c9d` there, so the record hash stays comparable.

---

## 4. Checks

| ID | Check | Target | Limit |
|----|-------|--------|-------|
| `R0` | `ζ = 0` recovery of `χ_ab` | Unpolarized StandardRPA | `1e-11` for `q̄ ≥ 1e-3`; `1e-8` at `q_floor` |
| `F1` | `f`-sum, coupled against uncoupled | Equal moments | `1e-9` |
| `F2` | Absolute `f`-sum `−∫_0^∞ ω Im χ_e dω` | `π n q²/2` | `1e-8` (proposed) |
| `C1` | Conductivity, noninteracting | Equal to the `f`-sum moment | `1e-10` |
| `C2` | Conductivity factorization | `⟨|ε|²⟩_{ωS}` | `1e-10` |
| `K1` | Static KK `−(2/π)∫_0^∞ Im χ/ω dω` | `−Re χ(0)` | `1e-6` |
| `Z1` | `S_zz = S_ee + S_ii − 2S_ei` at `q̄ = 0.02` | Plasmon weight `q²(1+m_e/m_i)/(2ω_p) coth(ω_p/2T)` | `1e-2` |
| `Z2` | Spread of `S_ee`, `S_ii`, `S_ei` over `S_ee` | 0 | `2.5e-2` |
| `P1` | Plasma frequency at `q̄ = 0.1` | `ω² = 4πn(1+m_e/m_i)q²/(q²+s²) + ⟨k²⟩q²` | `1e-3` |
| `M1` | Bare compressibility `−χ_a(q_floor, 0)` | `∂n_a/∂μ_a` from the Fermi occupations | `1e-7` (proposed) |
| `M2` | `−(χ_ee + χ_ii + 2χ_ei)(q_floor, 0)` | `(a+b+4vab)/(1+v(a+b))` with `a = ∂n_e/∂μ_e`, `b = ∂n_i/∂μ_i` | `1e-7` (proposed) |
| `M3` | `S_nn = S_ee + S_ii + 2S_ei` at `q_floor` | `−(k_BT/n)(χ_ee + χ_ii + 2χ_ei)(q_floor, 0)` | `1e-4` (proposed) |
| `V1` | Driver-side two-sided `S_ee`, `S_ii`, `S_ei` at `ζ = 0` | `integrate_static_structure_factor` | `1e-6` absolute |

- `M1`–`M3` test the RPA compressibility. They do not claim the interacting compressibility.
- `C1` and `C2` check the wiring of the conductivity integral. An absolute conductivity target is not defined here.
- `integrate_static_structure_factor` accepts only the unpolarized `PlasmaContext`. For `ζ ≠ 0`, `Z1`, `Z2`, and `M3` need a driver-side two-sided integral. That driver must first reproduce the production integrator at `ζ = 0`. Until then these rows are `"n/a"`.
- The dynamic export `evaluate_dynamic_sample` lacks the `m_i/m_e` and `√(m_i/m_e)` factors on `S_ii` and `S_ei`. Baseline integrals use `evaluate_rpa_response` directly.

### Recorded run at `f4df9fa`

Apple clang 21.0.0, libc++ 210106, `-O3`, x86_64. 1014 rows: 753 `pass`, 234 `diagnostic`, 27 `not_measured`, 0 `fail`. Of the 600 rows at `ζ = 0`, 528 are `pass` and 72 are `diagnostic`. The `not_measured` rows are `Z1`, `Z2`, and `M3` at `ζ ≠ 0`.

`R0` covers `q̄ = 1e-4, 1e-3, 0.01, 0.02, 0.05, 0.1, 0.2, 0.25` and `ω̄ = 0, 0.01, 0.05, 0.1, 0.15`.

| Largest `R0` | `r_s=1` | `r_s=2` | `r_s=5` |
|--------------|---------|---------|---------|
| `q̄ ≥ 1e-3` (limit `1e-11`) | `4.67e-14` | `1.70e-12` | `1.52e-12` |
| `q_floor` (limit `1e-8`) | `4.32e-15` | `6.32e-16` | `3.16e-12` |

The overall maxima `1.70e-12` and `3.16e-12` occur at `ω̄ = 0`, where the cancellation is inside `ε`.

| Check at `ζ = 0` | Largest residual | Limit | Rows |
|------------------|------------------|-------|------|
| `F1` | `8.58e-13` | `1e-9` | 21 |
| `F2` | `4.17e-15` | `1e-8` | 12 |
| `C1` | `0` | `1e-10` | 12 |
| `C2` | `1.71e-16` | `1e-10` | 12 |
| `K1` | `1.62e-7` | `1e-6` | 24 |
| `P1` | `1.20e-4` | `1e-3` | 6 |
| `Z1` | `6.21e-4` | `1e-2` | 6 |
| `Z2` | `1.78e-2` | `2.5e-2` | 6 |
| `M1` | `1.16e-9` | `1e-7` | 12 |
| `M2` | `1.02e-9` | `1e-7` | 6 |
| `M3` | `9.60e-7` | `1e-4` | 6 |
| `V1` | `1.16e-11` | `1e-6` | 27 |

---

## 5. Residual record format

One JSON object per line.

```json
{"schema":"standard_rpa_baseline_v1","commit":"f4df9fab32601369b39d7e4d55091b8543a93c9d","toolchain":"apple-clang-21.0.0 libc++-210106 -O3 x86_64","pathway":"StandardRPA","grid":"charge","check":"K1","channel":"chi_e","r_s":1,"T_K":10000,"zeta":0,"q_abs":3.8383165853550256,"omega_abs":0,"q_bar_up":1.9999999999999998,"q_bar_dn":1.9999999999999998,"omega_bar_up":0,"omega_bar_dn":0,"D_up":0.097225694905546861,"D_dn":0.097225694905546861,"D_i":357.04243925381883,"window":"outside","lhs":0.097171581077749231,"rhs":0.097171583491195701,"residual":2.4836957305211361e-08,"residual_kind":"relative","limit":9.9999999999999995e-07,"status":"pass","reason":"","non_neutral":0,"ion_I":0,"ion_lambda":0}
```

This line is taken from the recorded run.

| Field | Rule |
|-------|------|
| `grid` | `charge` or `spin` |
| `window` | `inside` only when both species pass the spin window |
| `residual_kind` | `relative` or `absolute` |
| `status` | `pass`, `fail`, `diagnostic`, or `not_measured` |
| `lhs`, `rhs`, `residual` | Number, or the string `"n/a"` when not measured |
| `limit` | Number, or the string `"n/a"` for `diagnostic` rows |
| `reason` | Required when `status` is `not_measured`. `diagnostic` rows use `share_of_total` to split a moment into its continuum and pole parts |
| `ion_I`, `ion_lambda` | Always 0 |

WTI, Hedin mixing, and parquet residuals are not written into this record.

---

## 6. Zeta-RPA and the ion side

**`non_neutral`.** Zeta-RPA rows are flagged when `|v_ee v_ii χ_e χ_i (W_ee W_ii − W_ei²)| / |1 − W_ee v_ee χ_e − W_ii v_ii χ_i| > 0.01` at `ω = 0`. The recorded range at `10^4` K reaches `q̄ = 2.90, 2.75, 2.53` at `r_s = 1, 2, 5`, which covers the whole spin window. Zeta-RPA is excluded from this baseline. `zeta_neutrality_share` is 0 for StandardRPA.

**Ion side.** The Stoner parameter `I` and the SCR parameter `λ` are not applied to the ion response. `χ_i` enters the assembly as the bare DOS-restored Lindhard function. The charge baseline itself also uses `I = 0` and `λ = 0` on the electron side.

---

## 7. Hash transitions

The evaluator change of `f4df9fa` forms the `ξ±` difference of `Re χ` without cancellation. The previous hashes belong to the run at `a6916f8`.

| Artifact | Previous | Current | Class |
|----------|----------|---------|-------|
| `standard_rpa_baseline_v1.jsonl` | `c4b836ce183007e12933d6ef446c2f124ced777f938d9ff13370fc67e88caae4` | `11369ccf80efb5f75e6067aab4d1be62b0e7913f50119008fa0bbb39d64005f3` | Reference |
| `SumRulesTest` stdout | `988b51a97c8947ab5568f91bb814d37e0f280d76cb7fe19c94429bf428dd37ed` | `b47a98b8770a85a845b79fb8cb3f62f270a0ac9a250c4e145ea855c9a638bad5` | Reference |
| `zeta_rpa_strong_coupling_sweep.dat` | `eaa0f929c44c688b2eeddf795cc4d94d155345733a06cd45a2d3aa09dc065ae1` | `5cf124683d5a334ad1840ba26e204129967cc373845cc8c818088503aecd3070` | Observation |
| `zeta_rpa_strong_coupling_rescue.dat` | `3799ffcfedf26f56496a6e1e1c9e45314c55d17481f47f22b4e1182c5b055999` | `554922d6b7f00f7cfd0de659bd81ffa62af93416f2b25817a9b248a6fe500faf` | Observation |
| Ladder log, Apple clang 21.0.0 | `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` | Unchanged | Unchanged |
| Ladder log, GCC 16.2.0 | `bed8df6efa038d884ccee9771ba673812fa1a227aa24a696eaa1ef623fbf74f2` | Unchanged | Unchanged |

- `SumRulesTest`: seven lines change, by at most `2.5e-8`, all inside their limits.
- Sweep (observation): on the 20 rows at `r_s = 1` only `max_abs_chi_rpa` changes, from `2.58e14` to `22.96`. The failure and rescue counts are unchanged.
- Rescue (observation): 80 rows change in the scalar RPA columns only. At four points `|ε|` moves between 0 and one ulp: `(r_s, q, ω) = (1, 0.2, 1.4)` and `(4, 0.2, 1.4)` go to 0, and `(2, 0.2, 1)` and `(4, 0.2, 1)` go to one ulp.
- Both observations come from points that `verify_zeta_rpa_scalar` parks on a pole with `v = 1/Re χ`. There `1 − v Re χ` rounds to 0 or one ulp, and `max_abs_chi_rpa` collects only finite values. The Zeta-RPA columns are unchanged.

---

## 8. Branch boundary jumps

The reformulation applies where both `ξ±` share one regime. Outside that regime the previous formula remains.

| Boundary | Range | Cases | Largest jump | Error outside | Error inside |
|----------|-------|-------|--------------|---------------|--------------|
| Step term | Regression grid | 80 | `1.09e-12` | `1.09e-12` | `6.4e-17` |
| Remainder term | Regression grid | 96 | `1.81e-11` | `1.81e-11` | `1.1e-15` |
| Step term | Spin window, `q̄ ≥ 1e-3` | 48 | `1.44e-12` | `1.44e-12` | `3.5e-16` |
| Remainder term | Spin window, `q̄ ≥ 1e-3` | 33 | `2.64e-13` | `2.63e-13` | `6.8e-16` |
| Step term | Spin window, `q̄ ≥ 1e-4` | 81 | `1.21e-11` | `1.21e-11` | `1.5e-15` |
| Remainder term | Spin window, `q̄ ≥ 1e-4` | 66 | `3.68e-12` | `3.68e-12` | `6.2e-15` |

- The jumps of `1.09e-12` (step term) and `1.81e-11` (remainder term) come from the rounding error of the previous formula outside the boundary. In every case the value outside equals the previous formula bit for bit, and the jump matches its error.
- The largest remainder jump lies at `τ = 100`, `γ = −100`, outside the baseline states.
- These jumps do not block the baseline. Extending the paired remainder beyond its boundary is optional.

---

## 9. Regression test

`LindhardXiDiffRegressionTest` (`simulator/tests/test_xi_diff_regression.cpp`) guards the evaluator change.

| Check | Limit | Observed |
|-------|-------|----------|
| `Re χ` against 15 FP256 reference values | `1e-14` | `4.06e-16` |
| Boundary jump beyond the previous formula's error, step and remainder | `1e-13` | `3.3e-16`, `9.1e-15` |
| Error on the reformulated side of each boundary | `1e-13` | `5.5e-16`, `9.2e-15` |
| Value outside each boundary equals the previous formula | Bitwise | Bitwise |
| `ω̄` sign symmetry of `Re χ` in the reformulated region | `1e-13` | `6.55e-16` |
| `ω̄` sign antisymmetry of `Im χ_L` | `0` | `0` |
| `τ = 0` against the closed form | Bitwise | Bitwise |

- The boundary jumps are measured against the previous formula in `long double`. Where `long double` is no wider than `double`, only the bitwise check outside each boundary runs.
- In builds that fuse multiply-add pairs, such as the default GCC Release build, the `Im χ_L` antisymmetry limit is `1e-14`.
- This test adds one CTest target. The Phase 1 suite has 42 targets, the earlier 41 plus this one.

---

## 10. Lineage

| Stage | Code | Off-repository archive |
|-------|------|------------------------|
| First run, four `R0` exceedances | `a6916f8e3c75b1b325edc5925c67c1b625409f24` | `a6916f8_standard_rpa_baseline_v1/` |
| One-ulp sensitivity diagnosis | `a6916f8` | `a6916f8_standard_rpa_baseline_v1/r0_ulp_diagnostic/` |
| Cancellation ticket NUM-R0-XI-DIFF-001 | `a6916f8` with candidate patches | `a6916f8e_standard_rpa_baseline_v1/r0_cancellation_ticket/` |
| Implementation NUM-R0-XI-DIFF-001-IMPL | `f4df9fab32601369b39d7e4d55091b8543a93c9d` | `num_r0_xi_diff_001_impl/` |
| Approval review | `f4df9fa` | `num_r0_xi_diff_001_impl/approval_review/` |
| Integration of H1–H3 | `feat/num-r0-h1-h3-integration` | `num_r0_h1_h3_integration/` |

- The archive directories sit under one off-repository local archive root.
- `a6916f8e_standard_rpa_baseline_v1` follows the path named in the ticket request and differs from `a6916f8_standard_rpa_baseline_v1` by one letter `e`. Both use the source of `a6916f8`.
- `f4df9fa` branches directly from `main` `257e49ae70ccaf3bd55c34b90d080012770b4b7e` and changes only `simulator/src/engine/Lindhard.cpp`.
- `feat/num-r0-h1-h3-integration` branches from `f4df9fa`. It carries the `MOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF` switch of `a6916f8` unchanged, so GCC 16.2.0 gates build from this branch directly. See the [GCC baseline note](../phase1_port/q_mu_sinc_fp_audit/gcc16_phase1_contract_off_baseline_note.md).

---

## 11. Locks

| Lock | State |
|------|-------|
| `FP256` | `OPT_IN_ALLOWED` |
| `review` | `LIFTED` |
| `allow_promote` | `0` |
| `B_res` | `UNADOPTED` |
| `Q-mu` | `HOLD` |
| `physics_sc_claimed` | `false` |
| `dualres_reads` | `0` |
| MosaiQ-Keldysh | `EXCLUDED` |
| `R0` | `HOLD` until the user confirms its release |
