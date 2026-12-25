# Ion `fd_only` low-`T` tolerance draft

**Status:** `Q_MU_ION_FD_ONLY_TOLERANCE_DRAFT_NOTE`. **Documentation only. Non-adopted draft.** Records candidate ion `fd_only` comparison baselines and tolerance definitions across 3 K, 1 K, and 0.5 K. No code, test, data, figure, quadrature, tolerance draft, or spin-polarized RG kernel is changed. `tolerance_draft_v6.md` remains unedited and in force. This note authorizes no new ion run. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`tolerance_draft_v6.md`](tolerance_draft_v6.md) · [`root_cause_and_re_chi_scope_note.md`](root_cause_and_re_chi_scope_note.md) · [`f_full_low_t_snapshot_audit_note.md`](f_full_low_t_snapshot_audit_note.md) · [`stage2_run_note.md`](stage2_run_note.md) · [`stage1_run_note.md`](stage1_run_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-25<br>
**Baseline HEAD (parent / pre-commit):** `5aa54624a024fb9080976c853f451d4e832599e3`

---

## 1. Result

- **This note is a non-adopted documentation draft.** It is not a v7 file. It does not adopt an ion `fd_only` accuracy criterion.
- **FD step-convergence is separate from v6 `T_min` eligibility.** A refined-step recovery is not a floor.
- **The 1 K `γ=1` anchor is recorded:** F-full / independent-reference `Re χ` `-0.79841269428134942`, `ΔRe χ = +0.0830` vs 0 K. That anchor is not an `fd_only` production value and not a `T_min`.
- **This note authorizes no new ion run.** `tolerance_draft_v6.md` stays unedited. Q2, Q4, Option B, and this ion `fd_only` draft stay unadopted. Option C stays flag only. Spin-RG integration remains NO-GO.

---

## 2. Kernel separation

Two ion kernels must not be mixed.

| Kernel | Where it lives now | Low-`T` ion path |
|--------|--------------------|------------------|
| Frozen interval-`h` `fd_only` | Phase 1 audit grid. `N=128`, step `h=sqrt(7π/128)`, no residual cut. `kk_re_fd_only` requires `τ>0` | Every recorded nonzero ion floor row is `fd_only` |
| Current production F-full | `evaluate_lindhard` `Re χ` at `τ>0` | F-full, not `fd_only`. 0 K is the closed form |
| `τ=0` | Closed form / `pole_only` | `fd_only` is refused |

This draft names the frozen interval-`h` `fd_only` path only. Current F-full ion `Re χ` needs a separate draft if a floor is later sought there. The committed F-full 1 K snapshot is an anchor for the independent-reference / F-full value.

v6 remains in force. Current production ion `Re χ` at `τ>0` is F-full, not `fd_only` ([`root_cause_and_re_chi_scope_note.md`](root_cause_and_re_chi_scope_note.md) §3.5).

---

## 3. Baseline and tolerance draft table

Sample for recorded frozen-`h` numbers unless noted: Stage 2 / Stage 1 / Stage 3 sample A, `q̄=0.50`, `ω̄=0.30`, `ζ=0.05`, production step `h`, Fp64, unshifted.

F-full numbers are current-production snapshots on the same sample, tagged `not_established` diagnostic only.

**Anchor.** 1 K, `γ=1`: recorded F-full / independent-reference `Re χ` `-0.79841269428134942`, `ΔRe χ = +0.0830` vs 0 K ([`f_full_low_t_snapshot_audit_note.md`](f_full_low_t_snapshot_audit_note.md)). Frozen-`h` reference at the same point is the Stage 3 printed value `-0.798412694281`.

Unmeasured values stay unmeasured. `τ` at 3 K and 0.5 K is not printed in the notes used here.

### 3.1 Baseline rows

| `T` | `τ` | `γ` rule | Recorded `γ` | Reference comparator | Frozen-`h` production | F-full production | Recorded frozen-`h` `E_abs` | Status of the number |
|-----|-----|----------|--------------|----------------------|------------------------|-------------------|-----------------------------|----------------------|
| 3 K | unmeasured in notes | `γ=1` | 1 | Stage 2 reference `Re χ` `−0.884669` | Stage 2 `fd_only` `Re χ` `−0.884671` | `−0.88466886375298426` | `1.9e-06` | Already recorded. `τ` at 3 K unmeasured |
| 3 K | unmeasured | `fixed_density` | `−1.107` | Stage 2 reference `Re χ` `−0.347854` | Stage 2 `fd_only` `Re χ` `−0.347854` | F-full 3 K `γ(T)` `Re χ` unmeasured in the committed snapshot note | `1.8e-07` | Frozen-`h` already recorded. `γ≤0` |
| 1 K | `4.977803e-01` recorded | `γ=1` | 1 | **Anchor** `−0.79841269428134942` | Stage 3 `−0.798470397677`. Ladder print `−7.984704e-01` | **Anchor** `−0.79841269428134942` | `5.8e-05` | Recorded. Anchor row. `h/8` `E_abs` `1.1e-15` |
| 1 K | same | `fixed_density` | `0.745506` | Stage 3 reference `−0.656810607640` | Stage 3 production `−0.657323602982` | Snapshot `Re χ` `−0.65681060763980126` | `5.1e-04` | Recorded |
| 0.5 K | unmeasured in notes | `γ=1` | 1 | Stage 2 reference `Re χ` `−0.838570` | Stage 2 `fd_only` `Re χ` `−0.843026` | `−0.83857044423452454` | `4.5e-03` | Already recorded. `τ` at 0.5 K unmeasured |
| 0.5 K | unmeasured | `fixed_density` | `0.9432` | Stage 2 reference `Re χ` `−0.802315` | Stage 2 `fd_only` `Re χ` `−0.807632` | F-full 0.5 K `γ(T)` unmeasured | `5.3e-03` | Frozen-`h` already recorded |
| 0 K | `0` recorded | both, `γ(0)=1` | 1 | Stage 3 / F-full `−0.881404341263` / `−0.88140434126289324` | closed form, path `pole_only`, not `fd_only` | same closed form | `0` on sample A | Recorded. Not an `fd_only` row |

v6 ion sample B, recorded ladder only: 1 K `γ=1` production `−0.845057` / reference `−0.845024`, `E_abs` `3.3e-05`; 1 K `γ(T)` production `−0.705296` / reference `−0.704719`, `E_abs` `5.8e-04`. Sample B 3 K and 0.5 K unmeasured.

Stage 5 sample, recorded: 1 K `E_abs` `5.2e-05` / `3.4e-04` (`γ=1` / `γ(T)`). Stage 5 3 K and 0.5 K unmeasured.

### 3.2 Candidate metric, not adopted

Keep every v6 numerical limit unrelaxed. No new looser number.

| Candidate item | Definition | Already recorded outcome on the Stage 2 sample |
|----------------|------------|-----------------------------------------------|
| Reference comparator | Independent reference at the same `(q̄, ω̄, T, γ rule)`. The F-full 1 K `γ=1` anchor is the same reference value | 1 K `γ=1` recorded |
| `E_abs` | `\|Re χ_fd_only(h) − Re χ_ref\|`, limit `<= 1e-6` | 3 K `γ=1` `1.9e-06` fails `tol_abs`. 1 K `γ=1` `5.8e-05` fails. 0.5 K `γ=1` `4.5e-03` fails. 3 K `γ(T)` `1.8e-07` passes `tol_abs` but is `γ≤0`. 1 K and 0.5 K `γ(T)` fail |
| `E_th` | Thermal-shift error vs the reference shift, `<= 0.1` relative **and** `<= 1e-5` absolute | 3 K `γ=1` `E_th` `5.7e-04` recorded as `tol_th` pass. 1 K `γ=1` `7.0e-04` fails. 0.5 K `γ=1` `1.0e-01` fails. 3 K `γ(T)` `3.3e-07` passes. 1 K `γ(T)` `2.3e-03` fails. 0.5 K `γ(T)` `6.7e-02` fails |
| FD step-convergence | Same `fd_only` kernel, fixed extent, steps fixed before output. Compare refined `h/f` to the same reference. Diagnostic of the sinc step only | 1 K recorded: error `5.8e-05` at `h`; falls below `1e-13` by `h/8`; `h/8` `E_abs` `1.1e-15` and `fd_only_shift_stable` ([`stage1_run_note.md`](stage1_run_note.md)). 3 K and 0.5 K refined-step `E_abs` unmeasured in the notes, though Stage 2 planned `f=1,2,4,8` |
| Secondary check | `fd_only_shift_stable` / `fd_only_unresolved` | Stage 2: 3 K `γ=1` `fd_only_unresolved`; 3 K `γ(T)` `fd_only_shift_stable`; 1 K and 0.5 K both rules `fd_only_unresolved`. Diagnostic only |
| v6 `T_min` eligibility | v6 floor rules unchanged. `fd_only` cannot support `T_min` | Not eligible at any of 3 K, 1 K, 0.5 K |

### 3.3 FD step-convergence versus v6 `T_min` eligibility

| Check | What it can show | What it cannot do |
|-------|------------------|-------------------|
| FD step-convergence | Whether the frozen-`h` `fd_only` sum approaches the independent reference as the step is refined | Set `T_min`. Replace `tol_abs` / `tol_th` at production step `h`. Convert `shift_status="n/a"` into `shift_stable`. Authorize a run |
| Production-step accuracy | Whether unshifted `fd_only` at `h` meets unrelaxed v6 `tol_abs` and both parts of `tol_th` | Give `ion_fe` a floor while v5 §5 / v6 keep `fd_only` non-supporting |
| v6 `T_min` eligibility | Would require, even after a later ruling, a qualifying contiguous temperature, `γ>0`, `mono_hold=1`, and every other v6 gate | Be inferred from a refined-step recovery, an F-full snapshot, a v6 label, or `fd_only_shift_stable` |

**Non-eligibility note.** Every nonzero ion row in the recorded floor runs is `fd_only`, so `shift_status="n/a"`. Under v5 §5, kept by v6, those rows cannot support `T_min` even where numerical gates pass. `T_min` stays `"not_established"` for `ion_fe`. Contiguity still applies. `"not_established"` is never recorded as `0`.

Recorded production-step failures already block a numerical floor reading at these temperatures on the frozen kernel:

- Stage 2, `γ=1`: `tol_abs` fails from 3 K down.
- Stage 2, both rules: 1 K and 0.5 K fail `tol_abs` and `tol_th`.
- Stage 1 / Stage 3 / Stage 5 / v6: 1 K fails `tol_abs`.
- `γ=1` keeps `mono_hold=0`.

The 1 K `h/8` value `1.1e-15` is FD step-convergence only. It does not make the production-step 1 K row eligible for `T_min`.

---

## 4. Edge-case exclusions

### 4.1 Fixed-density ion row discrepancies

Recorded, not re-scored:

| Sample | `T` | `γ(T)` | Production vs reference | `E_abs` | Why it is an exclusion from promotion |
|--------|-----|--------|-------------------------|---------|----------------------------------------|
| Stage 2 / A | 3 K | `−1.107` | both `−0.347854` | `1.8e-07` | Numerical gates listed in Stage 2 pass, but the row is `fd_only` and `γ≤0` |
| Stage 2 / A | 1 K | `0.7455` | `−0.657324` vs `−0.656811` | `5.1e-04` | Fails `tol_abs` and `tol_th` |
| Stage 2 / A | 0.5 K | `0.9432` | `−0.807632` vs `−0.802315` | `5.3e-03` | Same, larger discrepancy |
| Stage 3 B | 1 K | `0.745506` | `−0.705295943846` vs `−0.704719489590` | `5.8e-04` | Same class of 1 K fixed-density miss |
| F-full snapshot | 1 K | `0.74550605734698017` | F-full `Re χ` `−0.65681060763980126` | F-full vs frozen-`h` at this `γ(T)` unmeasured as a dedicated `E_abs` in the committed snapshot note | F-full value matches the Stage 3 reference print. It does not repair the frozen-`h` `5.1e-04` gap |

Stage 3 closed the reversal-direction question only. It did not close accuracy. Sample A 1 K `γ=1` gap to 0 K is `8.3e-02`; fixed-density gap is `2.2e-01`. That is not a `T_min`.

### 4.2 `γ <= 0` ladder rejection

- Ladder runner: `γ ≤ 0` is rejected before any kernel call.
- Audit path: `γ ≤ 0` throws unless `gamma_nonpositive_audit` is set, and the flag is refused when `γ > 0`.
- Solver: a `γ ≤ 0` root throws unless `allow_gamma_nonpositive_audit` is true.
- Recorded ion `γ(T)` is negative at 3 K (`−1.107`) and from 80 K to 4 K. Those rows carry `gamma_nonpositive_audit=1` and `allow_promote=0`. None feeds production `G`.
- Passing `tol_abs` on a `γ≤0` row is not a floor.

### 4.3 `StructureFactor.cpp` and the `τ=0` `find_chemical_potential` branch gap

Recorded from source, with no new evaluation:

- Audit `fd_only` refuses `τ=0`. Ladder 0 K is `pole_only`.
- Audit fixed-density solver accepts `τ=0` and keeps default `γ=1`.
- Path B `resolve_gamma_spin` requires `τ_σ > 0`. The Path B test rejects `kT=0`.
- Unpolarized `find_chemical_potential` has no `τ=0` branch. It seeds `η = 1/τ` and divides by a prefactor proportional to `τ^{3/2}`.
- `simulator/src/engine/StructureFactor.cpp` `initialize_species` calls that unpolarized solver with no local `τ>0` guard.
- The Phase 1 fixed-density test calls `find_chemical_potential` only when `τ>0`.
- The Fermi–Dirac zero-temperature limit is tested at `τ=1e-4`, not at `τ=0`.

The outcome of calling unpolarized `find_chemical_potential` at exact `τ=0` is unmeasured. This note does not start that call and does not alter `find_chemical_potential`.

### 4.4 `τ=0.02` jump `HOLD`

The `τ=0.02` jump stays on `HOLD`. Stage 4 classified the frozen-kernel jump as `discretization`. Production F-full has no jump at `τ=0.02`. Neither result lifts the HOLD. This draft does not accept the jump.

---

## 5. Pre-run gates

All must hold. This note supplies none of the rulings. **This draft authorizes no new ion run.** `tolerance_draft_v6.md` remains unedited.

1. A named user directive authorizes a new ion run and names the kernel: frozen interval-`h` `fd_only`, or a separate F-full draft. One directive must not cover both a kernel edit and a new `fd_only` rule.
2. The ion `fd_only` draft remains unadopted until that ruling. v6 stays in force. This note is not adoption.
3. Limits stay v6, unrelaxed: `tol_abs <= 1e-6`; `tol_th <= 0.1` relative **and** `<= 1e-5` absolute; `tol_rung` `1e-12` / `1e-30`; `tol_ref <= 1e-6`; `tol_n <= 1e-6`; `ε_trunc` unrelaxed; `fallback_flag=0`; `mono_hold=1` for any floor reading.
4. Sample is a new `(q̄, ω̄)` unused in Stage 2, Stage 5, and the v6 ion run. Input gate first. Blocked rows stay blocked.
5. Temperatures, steps, shifts, rungs, and truncation controls are fixed before any `Re χ`. Include 3 K, 1 K, and 0.5 K only if that directive names them. Do not add temperatures after output.
6. `γ=1` and `fixed_density` `γ(T)` are both named. `γ(0)=1` at the 0 K baseline. Re-run the `ω≈μ` window for each solved `γ`.
7. `γ ≤ 0` rows stay `gamma_nonpositive_audit=1` and non-promoting. Ladder continues to reject `γ ≤ 0`. Five shifts where `γ≤0`; seven otherwise.
8. FD step-convergence is logged separately from production-step `E_abs` / `E_th`. Refined-step recovery is not a `T_min`.
9. `fd_only_shift_stable` remains diagnostic. It is not `shift_stable`. v6 `floor_diagnostic` remains non-promoting. If v6 labels are requested, `2L`, `80τ`, and no-cut controls run at every ion step.
10. Even a fully passing `fd_only` row cannot support `T_min` until a separate user ruling says that `fd_only` may support a floor.
11. Fixed-density production-versus-reference discrepancies at 1 K and 0.5 K stay recorded. Do not widen a tolerance to absorb them.
12. `τ=0` is excluded from `fd_only`. The `τ=0` `find_chemical_potential` branch gap is recorded. Unpolarized `τ=0` inversion is not used as a low-`T` ion baseline until a separate ruling names that branch.
13. `τ=0.02` jump stays on `HOLD`.
14. Build and any later run stay outside the repository. Do not write `output/`, `simulator/output/`, or tracked figures. Do not invoke CTest if it would write those paths.
15. `evaluate_lindhard` stays four-argument. `CausalPrimitives.hpp` stays unchanged. `MOSAIQ_LINDHARD_BUILD_PHASE1` stays `OFF` by default.
16. Keep `physics_sc_claimed=false`, `dualres_reads=0`, `lindhard_jellium_dual_used=0`, `allow_promote=0`. Q-μ stays `HOLD`. `T_min` stays `"not_established"` for all three species.
17. Do not take ion CS-RG input from `fd_only` audit rows. Spin-RG integration stays NO-GO.
18. Dual-Res remains hash / stat only. Keldysh remains read-only.
19. Do not re-score Stage 1, Stage 2, Stage 3, Stage 5, or the v6 ion run.
20. A later adopted draft, if any, is a new file. Do not edit `tolerance_draft_v6.md`.

---

## 6. Guards

| Item | Value |
|------|-------|
| Locked ZetaRPA weights, `evaluate_lindhard` signature, `CausalPrimitives.hpp` | Unchanged. Four-argument signature. `CausalPrimitives.hpp` sha256 `cff6ae5010ca746cf8a13790bd739350ad65367326d3755a542dcc37d8ec5f3f` |
| `find_chemical_potential` | Unchanged |
| Q2, Q4, Option B, ion `fd_only` draft | Not adopted |
| Option C | Flag only |
| `tolerance_draft_v6.md` | Unedited. Still in force |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Ladder log | Last recorded byte-identical, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. Not rerun here |
| Keldysh HEAD / dirty porcelain, re-observed | `647a719b3447cf28080886bd57b0e4f056601a25` / **46**. Parent `e6ac7f384ce72e22c7776715667abb7a2452013e`. Earlier expected observation `e6ac7f384ce72e22c7776715667abb7a2452013e`, parent `47344781cb2c8ea90231818421898e8aa69b6ce6`. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |
| Spin-RG integration | NO-GO |

Keldysh moved again during this documentation commit. The earlier mismatch against `47344781cb2c8ea90231818421898e8aa69b6ce6` remains recorded. The new HEAD is `647a719b3447cf28080886bd57b0e4f056601a25`. Dirty porcelain stays **46**, three below the prior lock count **49**. This note wrote nothing to Keldysh.

---

## 7. Fact / Inference / Proposal

**Fact.** Current production ion `Re χ` at `τ>0` is F-full. Frozen-grid nonzero ion floor rows are `fd_only`. The 1 K `γ=1` anchor `Re χ` `-0.79841269428134942` and `+0.0830` vs 0 K are recorded. Stage 2 records frozen-`h` 3 K / 1 K / 0.5 K `E_abs` and `E_th` for both `γ` rules. Frozen-`h` `tol_abs` fails from 3 K down at `γ=1` on that sample. 1 K and 0.5 K fail under both rules. 3 K `γ(T)` has `γ=−1.107`. 1 K `h/8` `E_abs` `1.1e-15` is recorded. 3 K and 0.5 K refined-step errors are unmeasured in the notes. `γ ≤ 0` is rejected on the ladder. `StructureFactor.cpp` calls `find_chemical_potential` with no local `τ>0` guard. The `τ=0.02` jump stays on `HOLD`. v6 does not accept `fd_only` as a `T_min` basis. This draft is not adopted. Keldysh HEAD is `647a719b3447cf28080886bd57b0e4f056601a25`, parent `e6ac7f384ce72e22c7776715667abb7a2452013e`, dirty porcelain 46 versus lock 49. Dual-Res seal matched.

**Inference.** Recorded F-full low-`T` agreement with the independent reference does not convert frozen-`h` `fd_only` failures into passes, and it does not make `fd_only` eligible for `T_min`. FD step-convergence at 1 K shows the production-step `h` error is a grid-step effect on that sample; it still does not create a floor. The 3 K fixed-density row can pass listed numerical gates and still be excluded by `fd_only` and `γ≤0`. A new ion run without an adopted `fd_only` rule still cannot give `ion_fe` a floor.

**Proposal.** Keep this note as a non-adopted candidate draft only. Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Keep `allow_promote=0` and `physics_sc_claimed=false`. Do not adopt the ion `fd_only` draft. Do not edit `tolerance_draft_v6.md`, quadrature, `evaluate_lindhard`, or `find_chemical_potential`. Do not start an ion run. Any later ion run needs its own directive after the gates in §5. Keep Keldysh read-only. Do not push this branch.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not adopt the ion `fd_only` draft, edit `tolerance_draft_v6.md`, or authorize a new ion run.
- Does not re-score earlier interval-`h` runs.
- Does not invent unmeasured `τ` at 3 K or 0.5 K, unmeasured refined-step errors, or an unmeasured `τ=0` `find_chemical_potential` return value.
- Does not close Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, or AUTH-K7.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md`, `governance_lock.md`, the Stage 0 card, or `KkFloorDiagnostic.*`.
- Does not push this branch.
