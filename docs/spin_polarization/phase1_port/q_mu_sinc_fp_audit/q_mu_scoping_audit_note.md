# Q-μ scoping audit

**Status:** `Q_MU_SCOPING_AUDIT_NOTE`. **Documentation only.** Records the already-completed read-only Q-μ scoping findings. No code, test, data, figure, quadrature, or tolerance draft is changed. Prior notes stay unedited. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`. This note does **not** lift HOLD and does **not** set `T_min`. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`gamma_sweep_polylog_line_audit_note.md`](gamma_sweep_polylog_line_audit_note.md) · [`internal_123_audit_and_20_gates_note.md`](internal_123_audit_and_20_gates_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-26<br>
**Baseline HEAD (parent / pre-commit):** `3742476e3969b23bafc92529054609c6f66519c6`

---

## 1. Result

- **Every cited line was re-read at this HEAD and matches the file.** No observed line differed from the scoping inventory.
- **Option C is a diagnostic `non_neutral` flag.** Locked ZetaRPA weights and response values are unchanged by that flag.
- **`initialize_species` still calls unpolarized `find_chemical_potential` with no local `τ>0` guard.** Direct `τ<=0` unpolarized `find_chemical_potential` return remains unmeasured.
- **This note does not lift HOLD, does not set `T_min`, does not set `allow_promote=1`, and does not start a HOLD review.**

---

## 2. Small-q̄ charge neutrality and screening inventory

The identifier `Option C` does not appear in `simulator/src/` or `simulator/include/`. The production behavior named Option C in the audit notes is the `non_neutral` flag. The flag does not change response values. `simulator/include/` has no Option C, `non_neutral`, or `zeta_neutrality_*` symbol.

### 2.1 Option C flag (diagnostic `non_neutral`)

| Path | Symbol | Lines | Content verified |
|------|--------|------:|------------------|
| `simulator/src/engine/StructureFactor.hpp` | `zeta_neutrality_share_max` | 132–133 | `inline constexpr double zeta_neutrality_share_max = 0.01;` |
| `simulator/src/engine/StructureFactor.hpp` | `zeta_neutrality_share` | 135–140 | leftover `W_ee W_ii − W_ei²`; “Diagnostic only: no response uses it.” |
| `simulator/src/engine/StructureFactor.hpp` | `zeta_breaks_neutrality` | 142–145 | True when the share exceeds `zeta_neutrality_share_max` or is not finite. |
| `simulator/src/engine/StructureFactor.cpp` | `zeta_neutrality_share` | 220–246 | StandardRPA / PolyLogRPA return `0.0` at 224–225. Leftover at 240–242. Neutral denominator at 243–244. Return `|leftover / neutral|` at 245. |
| `simulator/src/engine/StructureFactor.cpp` | `zeta_breaks_neutrality` | 248–253 | `return !(zeta_neutrality_share(q, plasma, pathway) <= zeta_neutrality_share_max);` |
| `simulator/src/main.cpp` | `has_neutrality_flag` | 139–143 | true for `ZetaRPA` and `ZetaRPA_Experimental` |
| `simulator/src/main.cpp` | `write_neutrality_header` | 160–166 | “Values are not changed.” Threshold is `zeta_neutrality_share_max`. |
| `simulator/src/main.cpp` | dynamic `S(q,ω)` flag | 370–375, 416–418, 443–445, 456–458 | writes `non_neutral`; warning if any `q` flagged. Enclosing span 370–596. |
| `simulator/src/main.cpp` | gamma-sweep static `S(q)` flag | 523–526, 541–542, 574–578, 593–596 | same flag on static rows. Enclosing span 370–596. |

### 2.2 Locked weights and softening

Locked weights stay in force. The flag does not change them.

| Path | Symbol | Lines | Content verified |
|------|--------|------:|------------------|
| `simulator/src/physics/Constants.hpp` | `zeta_weight_alpha` / `beta` / `gamma` / `delta` | 88–91 | `0.05`, `1.0`, `1.0`, `1.0` |
| `simulator/src/engine/StructureFactor.hpp` | `coulomb_softening` | 47 | `0.01`; Coulomb `q̄² + s²` softening, not a Thomas–Fermi kernel |

### 2.3 `evaluate_rpa_response` fallback

`evaluate_rpa_response` (`simulator/src/engine/StructureFactor.cpp` 255–354) falls back to StandardRPA weights `1.0` if `evaluate_zeta_rpa_matrix` fails (340–353). That fallback is not Option C.

### 2.4 Thomas–Fermi kernel

No `Thomas`, `thomas_fermi`, `k_TF`, or charge-neutrality Thomas–Fermi kernel exists in `simulator/src/` or `simulator/include/`. `coulomb_softening=0.01` is not a neutrality restore.

This documentation note did not evaluate a new small-q̄ flag table.

---

## 3. StructureFactor local `τ>0` boundary

### 3.1 Unpolarized production path (missing local `τ>0` guard)

| Path | Symbol | Lines | Finding |
|------|--------|------:|---------|
| `simulator/src/engine/StructureFactor.cpp` | `initialize_species` | 133–156 | sets `out.tau` at 143; calls `find_chemical_potential` at 145–149; returns false only if `!gamma`. No `out.tau.raw() > 0` test. |
| `simulator/src/physics/ChemicalPotential.hpp` | `density_prefactor` | 42 | `std::pow(tau.raw(), T{1.5}) * k_cube / (2 π²)` |
| `simulator/src/physics/ChemicalPotential.hpp` | `density_prefactor_spin` | 51 | same `τ^{3/2}` scaling, `/ (4 π²)` |
| `simulator/src/physics/ChemicalPotential.hpp` | `find_chemical_potential_with_prefactor` | 67 | seed `eta_seed = T{1} / tau`. No `τ>0` check, no `τ` clamp, no `τ` fallback. |

`initialize_species` has no clamp of `τ` and no `τ=0` closed-form `γ=1` branch. Direct `τ<=0` unpolarized `find_chemical_potential` return remains unmeasured.

### 3.2 Guards that already refuse `τ<=0` or `T<=0`

| Path | Symbol | Lines | Content verified |
|------|--------|------:|------------------|
| `simulator/src/main.cpp` | standard CLI `T_kelvin` | 1064 | `if (end == t_token.c_str() \|\| !std::isfinite(T_kelvin) \|\| T_kelvin <= 0.0)` rejects |
| `simulator/src/engine/LongitudinalSpin.hpp` | `resolve_gamma_spin` | 172 | `if (!(species.tau > 0.0) \|\| !(species.n > 0.0) \|\| !(species.k_F > 0.0)) return std::nullopt;` |
| `simulator/src/engine/LongitudinalSpin.hpp` | `make_polarized_longitudinal_pair_path_b_from_zeta` | 211 | `if (!(kT_hartree > 0.0) \|\| ... ) return std::nullopt;` |

Path B does not call unpolarized `find_chemical_potential`. Path B’s existing `τ_σ>0` / `kT>0` refusals do not close the unpolarized gap.

---

## 4. Prioritized Q-μ HOLD-review prerequisites

These are falsifiable checks that would have to exist **before** anyone proposed a Q-μ HOLD review. This note does not propose that review, does not edit locks or tolerance drafts, and does not lift HOLD. Completing this scoping note is not a HOLD review.

1. **Named F-full low-T `Re χ` accuracy review.** Current production `Re χ` at `τ>0` is F-full. Recorded interval-`h` failures do not automatically transfer and do not automatically clear. A HOLD review would need a directed measurement of current-production `E_abs` / `E_th` on a named `(species, T, q̄, ω̄)` grid under unedited v6 limits. A 474-row snapshot or a suite pass is not that review.

2. **Per-species contiguous floor evidence.** `T_min` stays `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe` until each species has contiguous passing rows under the rule then in force. A colder passing point below a failed warmer point is not `T_min`. `"not_established"` is never recorded as `0`. Electron temperatures below 80 K stay `not_run` until a named ladder directive says otherwise.

3. **Ion floor rule remains unadopted.** Frozen-grid nonzero ion rows used for a floor reading are `fd_only`. v6 does not accept `fd_only` as a `T_min` basis. The ion `fd_only` draft stays non-adopted. A HOLD review cannot treat frozen `fd_only` rows as `ion_fe` floor evidence without a separate ruling.

4. **Unpolarized `τ<=0` chemical-potential branch.** Before any low-T HOLD review that uses `build_plasma_context` at or through `τ→0`, the exact return of unpolarized `find_chemical_potential` at `τ=0` and `τ<0` must be measured, or the production path must be shown to refuse those inputs. This note does not start that call and does not edit the solver. Path B’s existing `τ_σ>0` / `kT>0` refusals do not close the unpolarized gap.

5. **Option C remains flag-only on a named small-q̄ table.** Locked weights stay `α=0.05`, `β=γ=δ=1.0`. A HOLD review that cites charge neutrality must show leftover share, `non_neutral` bits, and that `S_ab` / `ε` values are unchanged by the flag. Q2, Q4, Option B, experimental `κ`, and q-dependent weight prototypes stay unadopted. `coulomb_softening=0.01` is not a neutrality restore.

6. **Derived plasma grid, if claimed.** No named `(r_s, T, q, ω)` `ε` / RPA / `S(q)` / plasmon grid is in force for the Q-μ low-T χ sweep. A HOLD review that uses those observables needs that named grid first. Chi-only snapshots do not fill it.

7. **Drift and lock holds.** `allow_promote=0`; `physics_sc_claimed=false`; `evaluate_lindhard` four-argument; locked ZetaRPA weights unchanged; frozen interval-`h` guards unchanged; Dual-Res hash/stat only; `dualres_reads=0`; `lindhard_jellium_dual_used=0`. This note did not re-run suites, re-hash Dual-Res, or re-hash the ladder log.

8. **Neighboring gates stay closed.** Spin-RG / CS-RG remains NO-GO. OPEN Q-N1 / Q-WT1 / Q-EP1 and AUTH-K4 / AUTH-K5 / AUTH-K7 are not closed by a Q-μ audit. Completing this scoping note is not a HOLD review.

9. **Explicit later declaration.** Q-μ HOLD lifts only by its own later declaration. This note is not that declaration.

**This note does not lift HOLD and does not set `T_min`.** `T_min` stays `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`.

---

## 5. Governance

| Item | Value |
|------|-------|
| Prior notes | Unedited |
| Keldysh | Read-only tracking excluded / deferred. MosaiQ-Keldysh was not opened. No live SHA recorded here |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Spin-RG integration | NO-GO |
| Ion `fd_only` draft | Not adopted |
| Q2, Q4, Option B | Not adopted |
| Option C | Flag only |
| Locked ZetaRPA weights | `α=0.05`, `β=γ=δ=1.0`. Unchanged |
| `evaluate_lindhard` | Four-argument. Unchanged |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Ladder log | Locked sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. Path not recorded in this checkout, so not re-hashed. Not rewritten |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Not re-checked. Contents not read |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |

---

## 6. Fact / Inference / Proposal

**Fact.** At HEAD `3742476e3969b23bafc92529054609c6f66519c6`, every cited line in §§2–3 matches the file. Option C is implemented as a diagnostic `non_neutral` flag with threshold `0.01`; locked ZetaRPA weights `α=0.05`, `β=γ=δ=1.0` and response values are not changed by that flag. `coulomb_softening=0.01`. `evaluate_rpa_response` falls back to StandardRPA weights `1.0` at `simulator/src/engine/StructureFactor.cpp` 340–353. No Thomas–Fermi screening kernel is present in `simulator/src/` or `simulator/include/`. `initialize_species` still calls unpolarized `find_chemical_potential` at lines 145–149 with no local `τ>0` guard. `ChemicalPotential.hpp` still uses `τ^{3/2}` at lines 42 and 51 and seeds `1/τ` at line 67 with no `τ>0` check. CLI still rejects `T_kelvin<=0` at `main.cpp` 1064. Path B `resolve_gamma_spin` still returns empty unless `τ_σ>0` at line 172. Path B still refuses `kT<=0` at line 211. Direct `τ<=0` unpolarized `find_chemical_potential` return remains unmeasured. Dual-Res was not re-checked. The ladder log was not re-hashed. Keldysh was not opened. This note does not lift HOLD and does not set `T_min`.

**Inference.** Production CLI refusal of `T_kelvin<=0` keeps ordinary standard-mode runs away from exact `τ=0`, but it is not a local StructureFactor or ChemicalPotential guard. Path B is separately fenced. The unpolarized `τ<=0` return remains unmeasured. Small positive low-T `τ` is a different question from the missing `τ<=0` guard. Option C flags non-neutral ZetaRPA rows and does not restore small-q̄ neutrality. None of these source facts is a `T_min` or a HOLD lift.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`. Keep `allow_promote=0`, Option C flag only, locked ZetaRPA weights, and the ion `fd_only` draft non-adopted. Do not edit `find_chemical_potential`, tolerance drafts, or spin-RG kernels from this note. Do not start a HOLD review from this note. Any later HOLD-review proposal needs the falsifiable checks in §4 and its own directive.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not edit prior notes, `simulator/src/**`, or `simulator/tests/**`.
- Does not run CTest or any binary that writes repository output.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
