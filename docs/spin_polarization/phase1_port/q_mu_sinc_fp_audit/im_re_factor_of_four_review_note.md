# Factor of four between `Im χ` and `Re χ`: review

**Status:** `Q_MU_IM_RE_FACTOR_OF_FOUR_REVIEW_NOTE`. Review only. **No code is changed, no convention is chosen, and no figure regeneration is approved.** The ruling on production `Im χ` is `PENDING_USER_RULING`. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`f_full_production_transition_note.md`](f_full_production_transition_note.md) · [`../../02_stage0_spec_card.md`](../../02_stage0_spec_card.md) · [`../../00_design_plan.md`](../../00_design_plan.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `53e928bd3cfe3d4bcfcb345785ba508d8b6aa2f4`

---

## 1. Result

- **Production `Im χ` is four times the partner of production `Re χ`.** `Re χ = H[Im χ]/4` holds to `3.7e-15` at `q̄=1`, `ω̄=0`, `τ=0.05`.
- **The Stage 0 card already names the partner: production `Im χ` divided by four.** Production was never changed to match. The card locks the convention; it does not endorse the production value.
- **Plasmon roots mostly do not move.** Where `ε` is linear in `χ`, only the damping changes, by exactly four.
- **RPA spectra and `S(q)` do change,** and not by a constant factor.
- **The static `S(q)` constant `7/40` appears to absorb the factor of four** (§5). Changing `Im χ` alone would therefore break the `S(q→∞)=1` normalization.

---

## 2. What is on record

| Source | `Im χ` prefactor | Status |
|--------|------------------|--------|
| Stage 0 card §1 | `−(πτ)/(4q̄)` | The card's partner of `Re χ` |
| `imaginary_lindhard` | `−(πτ)/q̄` | Production. Present since commit `344cf15` |
| Stage 0 card §2.2 | | Treating the production value as the Hilbert partner is listed as a check that must fail |
| `T0LimitTest` | `−π/q̄` at `τ=0` | Tests production against its own prefactor. The comparison with `π/(4q̄)` has tolerance 4 |
| `SumRulesTest`, f-sum | Production divided by four | Uses the card's partner |

The factor is in `Im χ`, not `Re χ`. The card's static value `Re χ → −1` holds in production.

---

## 3. How it was checked

A copy of the source outside the repository was changed in one place: `evaluate_lindhard` returned `Im χ/4`. The same driver was then linked to both builds. State: `r_s=2`, 10000 K. Repository code was not touched.

- "Production" below is the current code. "Quarter" is the copy.
- Two paths build `ε`. The plasmon extractor uses the reduced `χ`. The structure-factor path first multiplies it by the density of states, `D=0.1233` here. Their roots therefore differ. That is a separate convention question.

---

## 4. Effect on `ε`, plasmon roots, and RPA

### 4.1 Which roots move

With `v_ee·v_ii = v_ei²`, as for the Coulomb potentials here, the product term cancels:

`ε = 1 − v_ee χ_e − v_ii χ_i`

So `Re ε` depends only on `Re χ`, and `Im ε` scales with `Im χ`.

| Path | Root of `Re ε=0` | Damping `Im ε` |
|------|------------------|----------------|
| Two-component RPA | Unchanged | Four times smaller |
| Scalar RPA and scalar Zeta. Zeta weight is real | Unchanged | Four times smaller |
| Two-component Zeta. Channel weights differ, so the product term stays | Small shifts, up to `6.7e-4` in `ω̄` | About four times smaller |
| PolyLog. Nonlinear in `χ` | **Can appear or vanish** | Changes |

| Example | Production | Quarter |
|---------|------------|---------|
| Extractor root, `q̄=0.5` | 0.884400784 | 0.884400784 |
| `Im ε` at that root | 256.07 | 64.02 |
| PolyLog root, `q̄=0.35`, `Γ=100` | None found | 0.77387 |

**A root of `Re ε` is not always a plasmon.** At the root above `Im ε` is large with either factor, so the response there is strongly damped.

### 4.2 RPA response

`Im χ/ε` mixes both parts of `χ`, so the factor does not cancel or scale out. At `q̄=1` in the structure-factor path, the highest peak of `−Im(1/ε)` for `0.01<ω̄<8` is at `ω̄=3.20` in production and at `ω̄=0.031` in the quarter copy.

**The f-sum separates the two.** With a causal pair, Coulomb coupling does not change the electron f-sum. In the test's units at `q̄=2`:

| | Without coupling | With coupling |
|---|---|---|
| Production | 8.295 | 0.920 |
| Quarter | 2.0736 | 2.0735 |

---

## 5. Static `S(q)` and the constant `7/40`

`StructureFactor.cpp` multiplies the frequency integral by `3/(2π)` and by `7/40`.

- Its comment says `3/(2π)` maps an ideal integral of `2π/3` to 1. **The quarter value gives that integral:** 2.094395 at `τ=0`, `q̄=4` and 10. Production gives 8.377580, four times more.
- `7/40` is described only as a calibration. It is numerically close to a product of two known offsets:

| Factor | Value |
|--------|-------|
| Factor of four in `Im χ` | `1/4` |
| Locked `k_F` prefactor 1.70448 against `(9π/4)^{1/3}=1.91916`, cubed | 0.70055 |
| Product | **0.17514** |
| `7/40` | **0.175** |

Static `S_ee`, standard RPA, with `7/40` unchanged:

| `q̄` | Production | Quarter | Quarter × 4 |
|-----|------------|---------|-------------|
| 1 | 0.0620 | 0.1188 | 0.475 |
| 2 | 0.670 | 0.224 | 0.896 |
| 4 | 0.988 | 0.248 | 0.993 |
| 8 | 0.999 | 0.250 | 0.999 |

- **The constant hides the factor at large `q̄` only.** There the response is nearly free, so four times too much `Im χ` is a pure scale.
- At small `q̄` the results differ even after rescaling, because the factor also enters the screening.
- For `q̄<=1` the quarter numbers may be low. A weakly damped plasmon peak can be narrower than the frequency grid.

---

## 6. What else would be affected

| Item | Effect of using the quarter value |
|------|-----------------------------------|
| `Re χ`, static response, Stoner condition | None |
| SCR `⟨m²⟩` | Exactly four times smaller: `2.334e-5` to `5.834e-6`. `lambda` stays at 1.675019 because the test's target scales with it |
| Frozen ladder log | None. It uses its own frozen `Im χ` |
| Test suite, `BUILD_PHASE1=ON` | 34 of 38 pass. `LindhardTest`, `SumRulesTest`, `T0LimitTest`, and `Phase1KkShiftGammaAudit` fail |
| `SumRulesTest` | Its f-sum check fails only because it applies the `1/4` itself. Perfect screening (error 66%) and compressibility (76%) also miss their limits |
| Figures | Those showing `Im χ`, damping, or `S`. A figure showing only RPA roots keeps its curve |

The perfect-screening and compressibility checks now pass with the factor of four present. Their right-hand sides would need review, not wider limits.

---

## 7. Options for a ruling

| Option | Meaning | Main cost |
|--------|---------|-----------|
| 1. Keep | Production stays as it is. Documents state that `ε` mixes an unmatched pair | Damping, loss spectra, and `S(q)` below large `q̄` stay inconsistent with the f-sum |
| 2. Correct at the source | `imaginary_lindhard` returns the card's value | `7/40`, two sum-rule checks, SCR values, and the `Im χ` drift guard need their own decisions |
| 3. Correct at assembly | `evaluate_lindhard` keeps its value, and `ε` and RPA code divide by four | Two conventions live side by side, with a risk of applying the factor twice |

**Whichever is chosen, `7/40` has to be decided at the same time.** Under option 2 or 3, removing only the factor of four would make it `7/10`.

---

## 8. Guards

| Item | Value |
|------|-------|
| Code, tests, CMake | Unchanged by this note |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 9. Fact / Inference / Proposal

**Fact.** Production `Im χ` is four times the partner named in the Stage 0 card, and `ε` uses it as is. In the linear RPA paths, roots of `Re ε` do not depend on it and damping scales with it. The coupled f-sum matches the uncoupled one with the quarter value and not with the production value.

**Inference.** `7/40` most likely combines the factor of four with the locked `k_F` prefactor. The match is within 0.1%, but no record states how the constant was derived. Production `S(q)` is therefore normalized at large `q̄` and distorted by screening at smaller `q̄`.

**Proposal.** Option 2 fits the card and the f-sum best. It should be ruled on together with `7/40`, and prototyped outside production before any edit. Figures should wait for that ruling, since regenerating them now could mean doing it twice.

---

## 10. Non-claims

- Does not change `Im χ`, `ε`, `7/40`, the `k_F` prefactor, or any test.
- Does not approve an option or a figure regeneration.
- Covers one thermodynamic state. Other states were not checked.
- Does not lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit the Stage 0 card, `open_questions.md`, or `governance_lock.md`. Does not push this branch.
