# Compressibility constraints on small-`q̄` `W_ab(q)`, and rescue metrics

**Status:** `Q_MU_ZETA_COMPRESSIBILITY_RESCUE_METRIC`. **Documentation only. No code, test, data, or figure changed, and no `W_ab(q)` form is adopted.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`zeta_c_flag_and_polylog_quarantine_note.md`](zeta_c_flag_and_polylog_quarantine_note.md) · [`zeta_q_dependent_weight_prototype_note.md`](zeta_q_dependent_weight_prototype_note.md) · [`zeta_rpa_small_q_and_polylog_criteria_note.md`](zeta_rpa_small_q_and_polylog_criteria_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-24<br>
**Baseline HEAD (parent / pre-commit):** `943f1cd0a17056016b74aef41ac7186c4acdb805`

---

## 1. Result

- **Compressibility and charge neutrality together require `W_ab(q) → 1` as `q → 0`, and require `W_ab − 1` to fall faster than `q̄²`.** A quadratic dressing leaves a `1/q²` leftover of the same order as the StandardRPA screening terms and shifts the coefficient that the compressibility sum rule fixes. A quartic dressing leaves a finite leftover and returns that coefficient to StandardRPA.
- **The crossover scale `κ` is not fixed by the sum rules.** The sum rules fix the small-`q̄` power. Candidate scales are the Fermi wavevector of a degenerate species and the Debye wavevector of a classical species. The prototype choice `κ = k_F` (`κ̄ = 1`) is the Fermi candidate. It is not derived from a measured compressibility here, and it is not adopted.
- **The raw `1e6` rescue count is `v`-position dependent.** Scalar ZetaRPA at interaction `v` is StandardRPA at `W v`. A sweep that parks `v` on the StandardRPA pole therefore counts a moved pole as a rescue. Three replacement checks are defined below: pole-shift invariance, a residual norm, and a damping-bounded finite response.
- **No weight is changed.** Locked ZetaRPA weights, `evaluate_lindhard`, and option C (flag only) stay as they are. Q2, Q4, and `W_ei = √(W_ee W_ii)` are compared or named only. None is adopted.

---

## 2. Constraints as `q → 0`

Two-component static `S(q)` is constrained by three sum-rule limits. They are independent of any Zeta weight.

| Limit | Statement | Role |
|-------|-----------|------|
| Charge neutrality / perfect screening | `S_zz(q) = S_ee + S_ii − 2 S_ei → 0` as `q → 0`, with `S_zz ~ q² / k_s²` | Forbids a leftover `1/q⁴` term in `ε` |
| Compressibility | `lim_{q→0} S_nn(q) = n k_B T κ_T`, with `S_nn = S_ee + S_ii + 2 S_ei` | Fixes the finite total-density response, and, with neutrality, the `q²` coefficient of the charged response |
| f-sum | First frequency moment of `S(q, ω)` equals the kinetic weight of `q` | Constrains the spectral weight. It does not by itself fix `W_ab(q → 0)` |

StandardRPA with equal Coulomb channels satisfies the first two at the RPA compressibility: `ε(q, 0) ∼ k_s² / q²`, so every `S_ab` tends to the same `O(q²)` value. Step 3 recorded that match at `q̄ = 0.02`. Locked ZetaRPA does not: at `r_s = 2` and 1e4 K it gave `S_ee`, `S_ii`, `S_ei` = 0.00034, 0.00013, 0.00009 against StandardRPA 0.0935, 0.0932, 0.0932.

The leftover identity is the one already recorded in Step 4. Bare Coulomb has `v_ee v_ii = v_ei²`. After the weights, the product `W_ee W_ii − W_ei²` is not zero, `ε` grows as `1/q⁴`, and every `S_ab` falls as `q²` toward 0. That `q²` fall is the opposite of the compressibility limit: the total-density structure factor is driven to 0 instead of to `n k_B T κ_T`.

A local-field correction that is allowed by the same limits has `G(q) → 0`, or at most `G(q) ∼ γ q̄²`, as `q → 0`. A constant `W_ab ≠ 1` is a finite `G(0)`. It is not a valid small-`q̄` local field.

---

## 3. Candidate small-`q̄` form, not adopted

Write a candidate dressing that keeps the locked large-`q̄` weights as the `q̄ → ∞` asymptote:

`W_ab(q̄) = 1 + (W_ab^lock − 1) g(q̄)`

with one `g` for all three channels, `g(0) = 0`, and `g(∞) = 1`. The locked weights `W_ab^lock` are unchanged.

As `q → 0`, `v ∼ 1/q²` and each Lindhard `χ_a(q, 0)` tends to a finite density of states. The leftover contribution to `ε` is then of order

`(W_ee W_ii − W_ei²) / q⁴`.

If `W_ab − 1 ∼ g(q̄)`, this leftover is of order `g(q̄) / q⁴`.

| Power of `g` as `q̄ → 0` | Leftover in `ε` | Neutrality as `q → 0` | Compressibility coefficient of `S_zz ∼ q²` |
|--------------------------|-----------------|------------------------|-----------------------------------------------|
| `g ∼ q̄²` (quadratic class, Q2) | `∼ 1/q²` | Can hold as a limit, at a shifted value | Shifted. Same order as the StandardRPA `1/q²` terms |
| `g ∼ q̄⁴` (quartic class, Q4) | finite | Holds, and `S` returns to StandardRPA | Unchanged from StandardRPA |
| `g ≡ 1` (locked weights) | `∼ 1/q⁴` | Fails | Undefined: `S_nn → 0` |

The prototype note already recorded the same order counting from neutrality alone, with `κ = 1` fixed in advance and not derived. Compressibility adds the second column: even when a quadratic form restores a small spread among the three `S_ab`, it changes the `q²` slope that the compressibility sum rule identifies with screening. The earlier prototype measured that shift: at 1e4 K, Q2 `S_ee` at `q̄ = 0.02` sat 19% to 33% below StandardRPA, while Q4 sat within 0.02%.

**This note does not adopt Q2 or Q4.** Those names label asymptotic classes that were already prototyped. A later form could use a different `g` with the same small-`q̄` power.

### Q2 against Q4, from the recorded prototype

Limits and numbers below are those of [`zeta_q_dependent_weight_prototype_note.md`](zeta_q_dependent_weight_prototype_note.md). They are not re-run here.

| Check | Q2, `κ̄ = 1` | Q4, `κ̄ = 1` |
|-------|-------------|-------------|
| Neutrality spread at `q̄ = 0.02` | Misses at `r_s = 1` (0.0264 against 0.025) | Passes at all five recorded states |
| `S_ee` against StandardRPA at `q̄ = 0.02`, 1e4 K | 19% to 33% low | Within 0.02% |
| Large `q̄` against locked weights | Passes | Passes |
| Rescue count 76/76 and 400/400 | Passes | Passes |
| Largest rescued `\|χ_ee\|` | 6.9 | 167 |
| Plasmon as `q → 0` | Shifted relative to StandardRPA | Matches StandardRPA |

The rescue-count row does not separate the forms, for the reason in §5. The compressibility row does: only a dressing with `W − 1 = o(q̄²)` returns the StandardRPA small-`q̄` slope.

---

## 4. Crossover scale `κ`

The sum rules constrain the limit `q → 0`. They do not pick a unique `κ`. A candidate `κ` is the scale at which the compressibility expansion itself changes character.

| Candidate | Definition | Arithmetic on recorded constants, `q̄` units |
|-----------|------------|-----------------------------------------------|
| Fermi | `κ = k_F`, so `κ̄ = 1` | Independent of state. This is the prototype choice |
| Thomas–Fermi | `κ = k_TF = (4 k_F / π)^{1/2}` | `k_TF / k_F` = 0.81, 1.15, 1.82 at `r_s` = 1, 2, 5 |
| Debye, two-component | `κ = k_D`, classical `k_D² = 8 π n / T` | At `r_s = 2`: `k_D / k_F` = 5.07 at 1e4 K, 1.60 at 1e5 K, 0.51 at 1e6 K |

`k_F a_0 = (9π/4)^{1/3} / r_s`. Temperatures use 1 Ha = 315775 K. These ratios are arithmetic, not a new run.

The working 1% leftover range of locked ZetaRPA, recorded in the criteria note, is `q̄` = 2.90, 2.75, 2.53 at `r_s` = 1, 2, 5 and 1e4 K, then 1.03 and 0.079 at `r_s = 2` and 1e5 K and 1e6 K. That range is a flag threshold on locked weights. It is not a compressibility `κ`. At 1e4 K it sits at a few `k_F`, above `k_TF` and below `k_D`. At 1e6 K it sits well below every candidate above.

**Proposal for a later prototype, not a ruling:** treat `κ` as state-dependent, with the electron Fermi or Thomas–Fermi scale when `τ ≪ 1` and the Debye scale when both species are classical. Do not adopt `κ̄ = 1` on the strength of this note.

---

## 5. Where RPA and Zeta assumptions break down

| Assumption | Where it holds | Where it breaks |
|------------|----------------|-----------------|
| StandardRPA screening, `W = 1` | Weak coupling, and as `q → 0` if neutrality is required | Large `r_s` and low `T`: RPA already misses the interacting compressibility. Step 2 removed the old compressibility check for that reason, and did not replace it with a Zeta target |
| Constant Zeta weights | Large `q̄`, where local fields of either species can differ | Small `q̄`: a finite `W_ab − 1` is a finite `G(0)`, which the sum rules forbid |
| Neutrality from `W_ee W_ii = W_ei²` alone | Removes the `1/q⁴` term | Still not sufficient: `S_ee / S_ii` then tends to `W_ii / W_ee`. The criteria note recorded that for option B |
| Scalar ZetaRPA as a plasmon rescue | One species, one weight, `ε = 1 − W v χ` | The two-component small-`q̄` problem is the leftover product, which the scalar path never sees |
| Zeros of `Re ε` as plasmons | Weak damping, after the Step 4 branch rule | Strong damping: the zero and the complex pole separate. The last points before the branch ends are approximate |
| Debye–Hückel at high `T` | Weights tend to 1, and the two paths meet | Does not constrain `W_ab(q)` at 1e4 K, where the neutrality gap is largest |
| Matching StandardRPA at `q̄ = 0.02` | A necessary small-`q̄` check | Does not validate `S(q)` between `q̄` = 0.1 and 2, where a `q`-dependent dressing would differ most |

RPA remains the small-`q̄` reference for neutrality and for the RPA compressibility. It is not claimed here to be the interacting compressibility.

---

## 6. Rescue and stability metrics, independent of the parked `v`

### Why the `1e6` count is not a stability test

`verify_zeta_rpa_scalar` and `ZetaRPADielectricTest` mark a point extreme when StandardRPA has `|χ| > 1e6` or `|ε| < 1e-12`, and rescued when ZetaRPA stays finite there. Scalar ZetaRPA is `χ = χ^L / (1 − W v χ^L)`. Parking `v` near `1 / Re χ^L` puts StandardRPA on its pole and puts ZetaRPA at interaction `W v`, which is a different point. Any `W` different enough from 1 then produces a finite `|χ|`. The prototype note recorded that Q4 kept 76 of 76 two-component rescues while the largest rescued `|χ_ee|` rose from 0.29 to 167, all still below `1e6`.

A count at one parked `v` therefore cannot say whether a pole was removed, only whether it was moved off that parking point.

### Replacement metrics

Each metric is evaluated on a `q̄` and `ω̄` sample, or on a dielectric function of `ω`, and not by placing `v` on a predetermined pole.

| Metric | Definition | What it replaces |
|--------|------------|------------------|
| Pole-shift invariance | Locate zeros of `Re ε` for StandardRPA and for ZetaRPA on the same `(q̄, ω̄)` grid, with the Step 4 upward-zero rule. Report the Zeta displacement `Δω̄` and `Δq̄` of each plasmon branch point, and whether a StandardRPA pole remains a pole of the dressed response. Do not park `v` | The binary rescue at `v ≈ 1 / Re χ^L` |
| Residual norm | At each sample, report the Dyson residual `‖ε χ − χ^L‖` (scalar) or the matrix residual of the two-component inversion, together with `|Re ε|` at any extracted root. A finite `|χ|` with a residual above a stated limit is not a stable response | `|χ| < 1e6` as a stand-in for a solved linear system |
| Damping-bounded finite response | Require `|χ|` finite **and** a damping ratio `|Im ε| / \|ω̄ ∂Re ε / ∂ω̄\|` at most a stated bound, for example the PolyLog working bound 0.1, at the Zeta root. Record `\|χ\|`, `\|Im ε\|`, and the ratio. A large `|χ|` next to a moved, weakly shifted pole fails this check even when it is below `1e6` | Treating every finite Zeta value as a rescue |

Working limits for a later scored run are not set here. The 0.1 damping ratio is the bound already written for PolyLog row checks. It is named only as a candidate, not as a new production gate.

A later directive that scores these metrics should fix the sample, the residual limit, and the damping bound before the first run.

---

## 7. Pre-regeneration readiness gate for Stage 2

Stage 2 of this handoff is figure regeneration under the current production baseline. It may start only when every row below holds. This note itself regenerates nothing.

| Gate | Required state |
|------|----------------|
| HEAD | Stage 1 commit present. Parent `943f1cd0a17056016b74aef41ac7186c4acdb805` |
| Weights and signatures | Locked ZetaRPA weights unchanged. `evaluate_lindhard` signature unchanged. `CausalPrimitives.hpp` unchanged |
| Options | Q2, Q4, and `W_ei = √(W_ee W_ii)` not adopted. Interim rule remains option C, flag only |
| Suites | Out-of-repo `ctest`: `BUILD_PHASE1=OFF` exit 0 and 25/25; `BUILD_PHASE1=ON` exit 0 and 38/38 |
| Ladder log | sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`, byte-identical |
| Static `S(q)` figures | `non_neutral` markers visible on ZetaRPA rows. Small-`q̄` ZetaRPA `S(q)` paired with StandardRPA |
| Plasmon figures | PolyLog zeros absent as a branch, rule P7. Dispersion uses the Step 4 weakly damped extractor |
| Physics constants | Unchanged. No `0.700554` and no `7/40` |
| Scope of Stage 2 | Tracked traces and figures under the current baseline. No adoption of a candidate `W_ab(q)` from this note |
| Guards | `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` by default. Q-μ `HOLD`. `T_min` `"not_established"` for all three species. `allow_promote=0`. `physics_sc_claimed=false`. `dualres_reads=0`. `lindhard_jellium_dual_used=0`. Keldysh read-only. Dual-Res hash/stat only |

Regenerated figures remain `claim: plausibility_only`. They do not lift HOLD, set `T_min`, or adopt a compressibility-based weight.

---

## 8. Guards

| Item | Value |
|------|-------|
| Repository `simulator/src` and `simulator/tests` | Unchanged |
| Locked ZetaRPA weights, `evaluate_lindhard` signature, `CausalPrimitives.hpp` | Unchanged |
| Q2, Q4, `W_ei = √(W_ee W_ii)` | Not adopted |
| Tracked figures | Not regenerated |
| `0.700554` or `7/40` | Not used |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Last Project observation HEAD `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` and dirty **46**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 9. Fact / Inference / Proposal

**Fact.** Locked constant weights break neutrality and drive `S_nn` toward 0 at small `q̄`. The recorded Q2 prototype shifts `S_ee` at `q̄ = 0.02`; the recorded Q4 prototype does not. The `1e6` rescue count is evaluated at a parked `v`. No production value was changed in this note.

**Inference.** Compressibility and neutrality select a small-`q̄` class in which `W_ab → 1` faster than `q̄²`. They do not select `κ`, and they do not select a unique `g`. A finite rescue count at a parked `v` is compatible with a large, damping-bounded response after the pole has moved.

**Proposal.** Each needs its own directive or ruling:

- Keep option C, flag, as the interim production rule.
- If a `W_ab(q)` form is prototyped later, score the quartic-class small-`q̄` power, a state-dependent `κ`, and the three metrics of §6, outside production.
- Do not adopt Q2, Q4, or option B on the strength of this note.
- Stage 2 may regenerate tracked figures under the current baseline only after the §7 gate holds.

---

## 10. Non-claims

- A candidate small-`q̄` power is not a production weight.
- Agreement with StandardRPA at small `q̄` is not the interacting compressibility.
- The Fermi, Thomas–Fermi, and Debye scales are candidates for `κ`, not a measured crossover.
- The damping bound 0.1 is a named candidate, not a new test limit.
- Does not change any locked weight, lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
