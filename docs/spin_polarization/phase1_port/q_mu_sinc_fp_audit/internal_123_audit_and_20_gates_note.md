# Internal 1–2–3 audit and 20-gate mapping

**Status:** `Q_MU_INTERNAL_123_AUDIT_AND_20_GATES_NOTE`. **Documentation only.** Records a read-only contract, low-`T` `Re χ`, and spin-input audit, plus the 20-gate mapping from the non-adopted ion `fd_only` draft. No code, test, data, figure, quadrature, tolerance draft, or spin-polarized RG kernel is changed. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`ion_fd_only_tolerance_draft_note.md`](ion_fd_only_tolerance_draft_note.md) · [`f_full_low_t_snapshot_audit_note.md`](f_full_low_t_snapshot_audit_note.md) · [`root_cause_and_re_chi_scope_note.md`](root_cause_and_re_chi_scope_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-25<br>
**Baseline HEAD (parent / pre-commit):** `b38fc0a856787a508a0c7172bfbd0f0409cb20a0`

---

## 1. Result

- **This note is documentation only.** It authorizes no kernel edit, no ion run, no `T_min`, and no CS-RG integration.
- **The 474-row `(T, q̄, ω̄)` maxima stay unmeasured.** Selected recorded sample rows are not those maxima.
- **The ion `fd_only` draft stays unadopted.** `tolerance_draft_v6.md` stays unedited.
- **Spin-RG integration remains NO-GO.** AUTH-K4, AUTH-K5, and AUTH-K7 stay OPEN.

---

## 2. Section 1 — contract and guard check

### 2.1 Missing local `τ > 0` guard

`simulator/src/engine/StructureFactor.cpp` `initialize_species` calls `find_chemical_potential` after setting `out.tau`. It does not test `out.tau.raw() > 0` before that call. `simulator/src/physics/ChemicalPotential.hpp` `detail::find_chemical_potential_with_prefactor` seeds `η = 1/τ` and divides by `density_prefactor ∝ τ^{3/2}`. Path B `resolve_gamma_spin` in `simulator/src/engine/LongitudinalSpin.hpp` returns empty unless `τ_σ > 0`. Audit `kk_re_fd_only` throws unless `τ > 0`. The exact-`τ=0` return of unpolarized `find_chemical_potential` is unmeasured. This note does not alter `find_chemical_potential`.

### 2.2 Gamma-sweep copy and overwrite

`simulator/src/main.cpp` `run_gamma_sweep_mode` always writes `output_Sq_gamma.dat`, then copies that file to the pathway-specific name from `gamma_sweep_pathway_filename`. `scripts/regenerate_sq_gamma.sh` runs zeta-rpa, then standard-rpa, then copies `output_Sq_gamma_zeta.dat` back onto `output_Sq_gamma.dat`. Tracked `output/output_Sq_gamma.dat` and `output/output_Sq_gamma_zeta.dat` still share sha256 `7fe4ea194073ec3c6d3aeb438301b9333dccc743bcd5575012fd0dc30504e081`. That shared hash is the recorded copy artifact from [`root_cause_and_re_chi_scope_note.md`](root_cause_and_re_chi_scope_note.md) §2.1. No CTest asserts gamma-sweep pathway filenames.

### 2.3 PolyLog scalar isolation

`run_zeta_scalar_mode` writes PolyLog `χ` values to `output_polylog_rpa_scalar.dat` and Zeta `χ` values to `output_zeta_rpa_scalar.dat`. A PolyLog scalar run still rewrites `output_zeta_rpa_dispersion.dat`. Isolation of the `χ` grid is by filename. PolyLog without `--scalar-diagnostic` is refused.

### 2.4 `CliDispersionPolyLogContract` scope and gaps

`simulator/tests/test_cli_dispersion_polylog.cpp`, CTest `CliDispersionPolyLogContract`, runs in a temporary directory. It checks 6-column dispersion, absence of PolyLog files on a Zeta scalar run, 9-column PolyLog roots and 11-column PolyLog scalar on a PolyLog run, and that the Zeta scalar file size is unchanged. Gaps: isolation is checked by file size, not byte identity; the test does not cover `--gamma-sweep` or the regenerate-script restore copy. This note did not run the test.

---

## 3. Section 2 — low-`T` `Re χ` and ion boundary

Committed snapshot: [`f_full_low_t_snapshot_audit_note.md`](f_full_low_t_snapshot_audit_note.md). 474 finite rows. `τ>0` worst `|Re χ_F-full − Re χ_ref|` `2.087e-14`. `τ>0` worst `|Re χ_F-full − Re χ_legacy h|` `5.786e-2`. The 474-row maxima by `T`, `q̄`, and `ω̄` were not recorded and stay **unmeasured**.

Selected Stage 2 majority `|F-full−legacy h|` rows already in the snapshot note: 2450 K `2.033e-04`, 90 K `2.737e-07`, 80 K `2.163e-07`, 1 K `3.379e-11`, 0 K `0`. Those rows are not a 474-row `T`-axis maximum.

Ion issues, tolerances unchanged:

| Issue | Status |
|-------|--------|
| `γ <= 0` | `simulator/src/lindhard/phase1/KkLadderAudit.cpp` `RejectedGammaNonPositive` rejects `γ ≤ 0` before any kernel call |
| `τ = 0.02` | Jump stays on `HOLD`. Production F-full having no jump does not lift it |
| Ion `fd_only` draft | [`ion_fd_only_tolerance_draft_note.md`](ion_fd_only_tolerance_draft_note.md) remains non-adopted. Frozen-grid nonzero ion floor rows remain `fd_only` and cannot support `T_min` |

---

## 4. Section 3 — spin-polarized input contract

| Surface | Non-assembly of Zeta `W_ab` | Spin-channel note |
|---------|-----------------------------|-------------------|
| `Phase1HedinParquetSmoke` | Scalar DX=C `W` from `P_majority` and `smoke_charge_coupling`. No `W_ee` / `W_ei` / `W_ii` | `P_majority`, `P_minority`, `P_ion` computed; `γ=1`; default `T=0` |
| `Phase1InteractionOnSmoke` | `W_norm = \|W_charge\| + \|W_spin\|`. No Zeta channel weights | `zeta=0.05` splits majority/minority `k_F`. One majority Lindhard `P` feeds charge and Stoner spin continuation |
| `simulator/src/engine/TransverseSpin.hpp` | Bare transverse bubble. No Zeta-RPA, Coulomb, or static-S | `k_Fσ` from spin density. `kT=0` is the `T → 0` gate |
| `simulator/src/engine/ScrLambda.hpp` | Does not call Zeta-RPA, Coulomb, or charge static-S `3/(2π)` | Consumes Stage 4 spin-channel response. `λ` default `0` |

AUTH-K4, AUTH-K5, and AUTH-K7 stay OPEN. M3 smokes are not CS-RG integration.

### 4.1 Twenty-gate mapping

Documentation of a gate is not satisfaction. A gate that still needs a user ruling or a run stays blocked.

| # | Gate | Mapping |
|---|------|---------|
| 1 | Named user directive for a new ion run and named kernel | Blocked externally. No such directive |
| 2 | Draft remains unadopted; v6 in force | Satisfied internally as a standing lock. Adoption still needs a later ruling |
| 3 | v6 limits unrelaxed | Satisfied internally. `tolerance_draft_v6.md` untouched |
| 4 | New unused `(q̄, ω̄)`; input gate first | Blocked externally. Needs a run |
| 5 | Temperatures, steps, shifts, rungs, controls fixed before `Re χ` | Blocked externally. Needs a run |
| 6 | Both `γ` rules named; `γ(0)=1`; `ω≈μ` re-check | Blocked externally. Needs a run |
| 7 | `γ ≤ 0` non-promoting; ladder rejects | Satisfied internally. `RejectedGammaNonPositive` |
| 8 | FD step-convergence logged separately from production-step errors | Blocked externally. A run log does not exist |
| 9 | `fd_only_shift_stable` diagnostic; v6 labels non-promoting | Satisfied internally as current v5/v6 rules |
| 10 | Passing `fd_only` cannot support `T_min` without a user ruling | Blocked externally by `T_min` and the missing ruling |
| 11 | Keep 1 K / 0.5 K fixed-density discrepancies; do not widen tolerances | Satisfied internally. Tolerances unedited |
| 12 | `τ=0` excluded from `fd_only`; unpolarized `τ=0` inversion not a baseline | Satisfied internally for `kk_re_fd_only`. Residual: `StructureFactor.cpp` lacks a local `τ>0` guard |
| 13 | `τ=0.02` jump stays on `HOLD` | Satisfied internally. HOLD remains |
| 14 | Build/run outside the repository; no CTest that writes repo output | Satisfied internally for the read-only audit. A future run still needs its own directive |
| 15 | Four-argument `evaluate_lindhard`; `CausalPrimitives.hpp` unchanged; Phase 1 default `OFF` | Satisfied internally |
| 16 | Keep claimed flags 0/false; Q-μ `HOLD`; `T_min="not_established"` | Satisfied internally as current holdings. Blocked externally for any floor or CS-RG use |
| 17 | No ion CS-RG input from `fd_only` rows; spin-RG NO-GO | Blocked externally by Q-μ, `T_min`, OPEN AUTH-K4/K5/K7, OPEN Q-N1/Q-WT1/Q-EP1 |
| 18 | Dual-Res hash/stat only; Keldysh read-only | Satisfied internally for the read-only check |
| 19 | Do not re-score earlier ion runs | Satisfied internally |
| 20 | Later adopted draft is a new file; do not edit v6 | Satisfied internally. v6 unedited |

No gate authorizes a new ion run. Gates 1, 4, 5, 6, 8, 10, and 17 remain blocked for execution or promotion.

---

## 5. Guards

| Item | Value |
|------|-------|
| Locked ZetaRPA weights, `evaluate_lindhard`, `find_chemical_potential`, `CausalPrimitives.hpp` | Unchanged. `CausalPrimitives.hpp` sha256 `cff6ae5010ca746cf8a13790bd739350ad65367326d3755a542dcc37d8ec5f3f` |
| Q2, Q4, Option B, ion `fd_only` draft | Not adopted |
| Option C | Flag only |
| `tolerance_draft_v6.md` | Unedited |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Ladder log | Last recorded byte-identical, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. Log file not present for a fresh hash. Not rerun |
| Keldysh HEAD / dirty porcelain, re-observed | Live `7d38ef2df7427da59ef1ed4f99e0d6d7bd13a2cd` / **46**. Live parent `3eafc4daaf7d16a5f0b9cbc8a02b4b1f59ac9742`. Expected observation `647a719b3447cf28080886bd57b0e4f056601a25`, parent `e6ac7f384ce72e22c7776715667abb7a2452013e`. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |
| Spin-RG integration | NO-GO |

Keldysh moved after the previous documentation commit. The expected SHA `647a719b3447cf28080886bd57b0e4f056601a25` and the live SHA `7d38ef2df7427da59ef1ed4f99e0d6d7bd13a2cd` are both recorded. Dirty porcelain stays **46**. This note wrote nothing to Keldysh.

---

## 6. Fact / Inference / Proposal

**Fact.** `StructureFactor.cpp` `initialize_species` calls `find_chemical_potential` with no local `τ>0` guard. Gamma-sweep still writes the default name and copies to pathway-specific names; tracked Zeta files still share hash `7fe4ea19`. PolyLog `χ` isolation holds; dispersion is rewritten. `CliDispersionPolyLogContract` does not cover gamma-sweep. The 474-row F-full collection matches the reference to `2.087e-14` and differs from frozen `h` by up to `5.786e-2`. Axis maxima stay unmeasured. `RejectedGammaNonPositive` rejects `γ ≤ 0`. The `τ=0.02` jump stays on `HOLD`. The ion `fd_only` draft is not adopted. Hedin and interaction smokes do not assemble Zeta `W_ab`. AUTH-K4 / AUTH-K5 / AUTH-K7 stay OPEN. Live Keldysh HEAD is `7d38ef2df7427da59ef1ed4f99e0d6d7bd13a2cd`, dirty 46 versus lock 49.

**Inference.** The missing `τ>0` guard is a production-path contract gap. Unmeasured axis maxima mean `5.786e-2` cannot be attributed here to one `T`, `q̄`, or `ω̄`. M3 smokes do not open spin-RG.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Do not adopt the ion `fd_only` draft. Do not edit v6, `find_chemical_potential`, or spin-RG kernels. Do not start an ion run. Keep Keldysh read-only. Do not push this branch.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not adopt the ion `fd_only` draft or authorize a new ion run.
- Does not invent unmeasured `(T, q̄, ω̄)` maxima.
- Does not close AUTH-K4, AUTH-K5, or AUTH-K7.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not push this branch.
