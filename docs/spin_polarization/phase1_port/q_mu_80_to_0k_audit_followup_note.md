# Phase 1 port — Q-μ `80→0 K` audit follow-up note

**Status:** `Q_MU_80_TO_0K_AUDIT_FOLLOWUP_NOTE`. Records the runner hardening and diagnostics that follow the audit run report. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`q_mu_80_to_0k_audit_run_report.md`](q_mu_80_to_0k_audit_run_report.md) · [`q_mu_80_to_0k_audit_contract_spec.md`](q_mu_80_to_0k_audit_contract_spec.md) · [`kk_precision_ladder.md`](kk_precision_ladder.md) · [`open_questions.md`](open_questions.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `302b24b6483309a04a52d2bb392213513d14a972`. Runs used that tree plus the source changes recorded with this note.

---

## 0. Outcome

| Question | Answer |
|----------|--------|
| Is the ion 1 K → 0 K reversal a grid or cutoff artifact? | No. A grid-independent reference shows the same reversal. Grid error is `5.8e-5` on a step of `8.3e-2` |
| Is the `fd_only` → excised path switch smooth? | No. At `τ=0.02` production `Re χ` jumps by `8.5e-3`. This is discretization error, near 0.04 K for `ion_fe`, between ladder rows |
| Can electron thermal terms survive the `40τ` cut? | Yes, but only away from `γ=1`. No `(q̄, ω̄)` choice does it |
| Are the surviving electron terms accurate? | **No.** On node-aligned rows the production shift is about 720 to 62,000 times the reference |
| Does any of this lift Q-μ HOLD? | No |

---

## 1. Runner changes

All changes are in Phase 1 code that builds only with `MOSAIQ_LINDHARD_BUILD_PHASE1=ON`. Production `evaluate_lindhard`, its grid, and its cut are unchanged.

| Item | Behavior now |
|------|--------------|
| `rung_request` | Logged per row beside the executed `rung`. Tests require them to match. A request with `allow_promote=true` throws |
| `PRECISION_HOLD`, `precision_hold_reason` | Logged per row from the `Re` and `Im` downcast audits. Previously only `Re` was audited |
| `freq_window_tag` | `electron_migdal` on electron rows, `ion_phonon_dual_omega` on `ion_fe` rows. Label only: no Migdal or dual-ω kernel is evaluated, and `K_ep=0` |
| `residual_cut_hits` | Real count of `Re` and `Im` terms cut at `\|x\|>40τ`. The Fp64 value repeats the production predicate on the same grid, because production exposes no counter |
| `residual_nodes_total`, `residual_nodes_survived` | `Re` residual nodes visited and kept |
| Input gate | `q=0` reject → `q_floor=1.0e-4` → `omega_near_mu_delta=0.05`, all before the first kernel call. A kernel-call counter confirms zero calls for rejected and blocked samples |
| `q` below the floor | Rejected, not clamped. A clamp would silently change the sample |
| Blocked sample | Rows are kept and counted with `kernel_evaluated=0`. Kernel fields log the string `"n/a"` |
| `row_disposition` | `audit_only`, `mono_exception_open`, `precision_hold`, or `omega_near_mu_blocked` |

### 1.1 `mono_hold=0` policy

A row with `mono_hold=0` is recorded as `mono_exception_open`. It stays in the log, is counted, makes the ladder not clean, and causes `forbid_unresolved_ladder_promotion` to throw. The test requires exactly the three `ion_fe` 0 K rows to be open, so a new exception or a vanished one fails the test. The runner's closing line is now `RUNNER_OK ladder_clean=0 mono_exception_open=3 q_mu_full_ladder=HOLD` instead of `PASS`. Exit `0` means the recorded state was reproduced, not that the exception was resolved.

---

## 2. Runs

`<build>` directories and the full-suite source copy were outside the repository.

| Command | Exit | Result |
|---------|------|--------|
| `cmake -S simulator -B <build> -DMOSAIQ_LINDHARD_BUILD_PHASE1=ON -DCMAKE_BUILD_TYPE=Release` | `0` | |
| `cmake --build <build> -j 8` | `0` | No warnings under `-Werror` |
| `test_phase1_kk_precision_ladder` | `0` | 63 rows |
| `test_phase1_kk_quadrature_sensitivity` | `0` | 84 electron rows plus diagnostics |
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 32/32, including the new `Phase1KkQuadratureSensitivity` |

The 63 default rows match the earlier audit log on every earlier field at its printed precision, except `residual_cut_hits`. That field changed from `0` to `516` on the 36 finite-temperature electron rows: 514 `Re` nodes and 2 `Im` terms, all cut. `PRECISION_HOLD=0` and `fallback_flag=0` on all 147 evaluated rows.

---

## 3. Ion 1 K → 0 K

Sample: `q̄=0.50`, `ω̄=0.30`, `γ=1`. The reference is a principal-value integral by composite Gauss–Legendre quadrature, with no sinc grid and no `40τ` cut. It is self-converged below `1e-13` and matches the analytic `T=0` value.

| Quantity | Production | Reference |
|----------|------------|-----------|
| `Re χ(0 K) − Re χ(1 K)` | `-8.2933943586e-02` | `-8.2991646982e-02` |

| Possible cause | Test | Result |
|----------------|------|--------|
| Grid step | Error at 1 K for step `h`, `h/2`, `h/4`, `h/8` | `-5.8e-05`, `1.2e-06`, `7.9e-11`, below `1e-13` |
| Grid extent | Half and double extent | Change below `1e-14` |
| `40τ` cut | Not used by the production `fd_only` `Re` path. Varied from `20τ` to `10⁶τ` on the excised path | Largest change `3.1e-11` |
| Precision | `Δ128` at 1 K, from the ladder | `1.9e-16` |

The reference also rises from 4 K to 1 K before falling, so the reversal belongs to the continuum function at fixed `γ`. The test logs `classification=continuum_fixed_gamma`.

### 3.1 Path switch at `τ=0.02`

| Path at `τ=0.02` | Error against reference | Error at `h/32` |
|------------------|-------------------------|-----------------|
| `fd_only` | `-8.8e-03` | `-2.1e-08` |
| Excised | `-2.4e-04` | `3.3e-06` |

The reference is continuous here, and refining the step removes the jump. The jump is therefore discretization error, mostly from `fd_only`. Between 1 K and 0 K the production error peaks in the scan at `1.1e-02` near 0.2 K. The seven ladder temperatures do not sample this region.

---

## 4. Electron samples with surviving thermal terms

The kept nodes depend on `γ` and the grid, not on `q̄` or `ω̄`. At `γ=1` the nearest node is `0.313` from the Fermi edge, while the largest electron `40τ` is `0.0255`. Two off-reference values of `γ` were therefore added, each for both electron species on all three rungs. They are diagnostic samples, not a physical electron state at the ladder density.

| `γ` | Purpose | Kept nodes (both branches) |
|-----|---------|----------------------------|
| `(2h)² = 0.687223…` | A node lies on the Fermi edge | 4 at every `T > 0` |
| `0.69` | Slightly off the node, so the cut is crossed as `T` falls | 4 from 80 K to 10 K, 0 at 4 K and 1 K |

Majority thermal shift `Re χ(T) − Re χ(0)`, Fp64:

| `γ` | `T` (K) | Production | Reference | Ratio |
|-----|---------|------------|-----------|-------|
| `(2h)²` | 80 | `3.7102e-04` | `4.7930e-07` | `7.7e+02` |
| `(2h)²` | 10 | `4.6378e-05` | `7.4890e-09` | `6.2e+03` |
| `(2h)²` | 1 | `4.6378e-06` | `7.4890e-11` | `6.2e+04` |
| `0.69` | 80 | `5.0793e-06` | `4.7483e-07` | `1.1e+01` |
| `0.69` | 40 | `2.4328e-08` | `1.1871e-07` | `2.0e-01` |
| `0.69` | 10 | `0` | `7.4191e-09` | `0` |

The aligned rows are no longer equivalent to `T=0`, as required, but their thermal shift is a grid artifact. It scales as `τ`, while the reference scales as `τ²`. The 1 K reference shift is near the binary64 rounding floor and is indicative only.

**Refined reading of the run report.** The report attributed the zero electron response at `γ=1` to the cut. The cut does remove every term, but turning it off gives an identical value. The underlying cause is that the grid step is far wider than the thermal layer. At 80 K the reference shift is `2.16e-07`. Production gives `0`, `h/256` gives `7.0e-08`, and `h/4096` gives `2.20e-07`.

No allowed electron sample can show a thermal term in `Im χ` either. Survival needs `|γ−ξ²| ≤ 40τ ≤ 0.0255`, which lies inside the `0.05` pre-block window.

---

## 5. Contract gaps from the run report

| Gap | State |
|-----|-------|
| `rung_request`, `PRECISION_HOLD` not logged | Closed in the runner |
| `freq_window_tag` not logged | Label logged. The windows themselves are still not exercised |
| `q_floor` and pre-block not acting before evaluation | Closed in the runner |
| `residual_cut_hits` always `0` | Closed in the runner |
| `mono_hold=0` unasserted | Policy enforced. The exception itself stays open |
| Electron thermal response unresolved | **Open.** The production grid cannot resolve it |
| Path-switch jump at `τ=0.02` | **Open.** New finding |
| Coverage beyond one `(q̄, ω̄)` | **Open** |
| `git_lindhard` stamp is a fixed default SHA, not the run HEAD | **Open.** Unchanged |

---

## 6. Anchors and guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint / prior lock observation | `b6a6be91da0430a487e3dbe306dab7888469d7fe` / `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Keldysh HEAD / dirty porcelain, re-observed | `5861f7e713d7f07bd645f721f92862c835d413e7` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal, re-checked | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Production `ion_mass_ratio` | `1836.15267343` |
| Public bridge / `evaluate_lindhard` | Unchanged |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 7. Fact / Inference / Proposal

**Fact.** The runner logs the missing metadata and real cut counts, and gates its input before evaluation. The three `ion_fe` 0 K rows remain `mono_exception_open`. The reference reproduces the ion 1 K → 0 K step within 0.1 percent. Production `Re χ` jumps by `8.5e-3` at `τ=0.02`, and grid refinement removes the jump. At `γ=1` no electron residual node survives. At the node-aligned `γ`, nodes survive and the production shift exceeds the reference by a factor of about 720 or more.

**Inference.** The ion reversal is a property of the fixed-`γ` function, not of precision, grid, or cut. It is not shown to be physical: `γ` is held at `1` while the ion `τ` runs from `0` to about `40`, so the density is not fixed. Electron rows on this grid do not support any low-T thermal conclusion, whether or not nodes survive.

**Proposal.** Keep Q-μ on HOLD. Under separate directives: repeat the ion step with `γ(τ)` solved at fixed density; choose a low-`τ` quadrature that resolves the thermal layer, first as an audit path; and decide whether the `τ=0.02` switch should move or `fd_only` should be refined near it. The last two would affect production values and need their own review.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not lift Q-μ HOLD or resolve the `mono_hold=0` exception.
- Surviving electron nodes are not evidence of a correct thermal response.
- The reference covers `Re χ` at the listed samples only.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- `freq_window_tag` is a label. It is not a Migdal or dual-ω evaluation.
- Does not promote binary128 / binary256 or change production defaults.
- Does not merge residuals or treat `"n/a"` as numeric `0`.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
