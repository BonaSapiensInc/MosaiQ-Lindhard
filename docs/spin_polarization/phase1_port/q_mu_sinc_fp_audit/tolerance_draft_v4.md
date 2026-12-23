# Q-μ sinc / FP audit — tolerance draft v4

**Status:** `Q_MU_SINC_FP_TOLERANCE_DRAFT_V4`. Current pre-run gating values. **No sweep was executed.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Supersedes:** [`tolerance_draft_v3.md`](tolerance_draft_v3.md). v3, [`tolerance_draft_v2.md`](tolerance_draft_v2.md), and [`tolerance_draft_v1.md`](tolerance_draft_v1.md) are kept unedited as historical records.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`fixed_density_gamma_note.md`](fixed_density_gamma_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `7dedc04793986ace3900968e46667994fbeb2317`

---

## 1. What v4 changes

| Item | v3 | v4 |
|------|----|----|
| `tol_n` on electron rows | `<= 1e-6` only | `<= 1e-6` **and** the `γ=1` baseline comparison in §3 |
| Everything else | | Unchanged |

The reason is recorded in [`fixed_density_gamma_note.md`](fixed_density_gamma_note.md) §3. On the electron ladder, `γ=1` already has a density residual of at most `3.35e-07`. A `fixed_density` row that wrongly kept `γ=1` would pass `tol_n`.

---

## 2. Limits in force

| Name | Quantity | Limit |
|------|----------|-------|
| `tol_rung` | `\|Fp128 − Fp64\|` on one grid | `<= 1e-12` |
| `tol_rung` | `\|Fp256 − Fp128\|` on one grid | `<= 1e-30` |
| `tol_rung` trend | Change between successive grids, on each rung | Must decrease, subject to the v3 §3 rounding-floor rule |
| `tol_abs` | `E_abs`, production against reference | `<= 1e-6` |
| `tol_th` | Thermal-shift error against the reference shift | `<= 0.1` relative **and** `<= 1e-5` absolute |
| `tol_ref` | Self-convergence of the independent reference | `<= 1e-6` |
| `tol_n` | Absolute residual of the fixed-density equation for `γ(T)` | `<= 1e-6`. Electron rows must also pass §3 |
| `ε_trunc` | Finite extent and cut only | Fp64 `<= 1e-4` (diagnostic ceiling), Fp128 `<= 1e-6`, Fp256 `<= 1e-8`. Hold if it exceeds the reference `T=0` shift |
| `ε_thermal` | Thermal survival | `t0_delta > 0` and the cutoff has not removed every node. Node survival is `"n/a"` on `fd_only` rows |
| `ε_mono` | Monotonicity | `mono_hold=1`. `mono_hold=0` blocks floor promotion |
| Fallback | Every rung | `fallback_flag=0` and no `PRECISION_HOLD`. `ulp_downcast` is recorded only |

Every row must hold. These parts of earlier drafts stay in force without change:

- v2 §2 explanations and v2 §3 definitions.
- v3 §3, the whole rounding-floor rule: the floor constant, the status table, and the conditions for a floor pass. `trend_floor_reached=1` alone is not a pass.
- v3 §4, the floor rules for `T_min`. A species without a qualifying temperature is `"not_established"`, never `0`.

The `τ=0.02` jump stays on `HOLD` until a separate directive.

---

## 3. `γ=1` baseline comparison

### 3.1 Scope

The rule applies to `electron_majority` and `electron_minority` rows with `gamma_rule=fixed_density`, each judged separately. It does not apply to `ion_fe`, where `tol_n` already rejects `γ=1` at every nonzero ladder temperature.

### 3.2 Quantities

At the row's own `τ`, using the same density quadrature for both:

| Field | Definition |
|-------|------------|
| `R` | `\|density_residual(γ, τ)\|` plus its quadrature error |
| `density_residual_unity` (`R₁`) | `\|density_residual(1, τ)\|` minus its quadrature error |
| `density_floor` | `64·2^-52 ≈ 1.4e-14` for binary64 |

The quadrature error is the change when every panel is halved. Adding it to `R` and subtracting it from `R₁` makes the test stricter.

### 3.3 Status

Apply the first matching row and log it as `gamma_unity_status`:

| Status | Condition | Passes |
|--------|-----------|--------|
| `n/a` | Ion row, or `gamma_rule` is not `fixed_density` | The rule does not apply |
| `exact_zero_t` | `τ=0` and `γ=1` exactly | Yes |
| `unresolved` | `0.01·R₁` is below `density_floor` | No |
| `distinct` | `R <= 0.01·R₁` | Yes |
| `not_distinct` | Any other case | No |

- An electron `fixed_density` row passes the density gate only if `tol_n` holds **and** the status is `distinct` or `exact_zero_t`.
- A missing status, a non-finite value, or a row without `density_residual_unity` fails.
- A failed row is kept in the log and excluded from every decision. Stage 3 cannot conclude from it.
- Passing changes nothing about promotion. `allow_promote=0` in every case.

### 3.4 Why `0.01`

At low `τ` the residual is nearly linear in `γ`, with slope close to 1. `R/R₁` is then the error in the solved shift `γ−1` as a fraction of that shift. A limit of `0.01` keeps this error ten times below the `0.1` relative limit of `tol_th`.

The value is chosen before any sweep and is not fitted to `Re χ` output. The solver's recorded electron residuals are below `1e-16`, and the smallest nonzero-temperature baseline is `4.6e-11` at 1 K, so the ratio there is about `1e-6` or less. The rule becomes `unresolved` below `τ≈1.3e-06`, about 0.18 K for the majority and 0.16 K for the minority.

---

## 4. Implementation state

The rule is **not coded yet**. Diagnostic rows log `density_residual` and `within_tol_n`, but not `species`, `density_residual_unity`, or `gamma_unity_status`. Until they do, no electron `fixed_density` row passes v4.

On existing recorded rows, all three species remain `"not_established"`.

---

## 5. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain | `3a81a913586009afe04276df4ea035ec97e53f46` / **46**. Earlier observed HEAD `29ee06b9defe08456171278702f29fb95522159e`. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 6. Fact / Inference / Proposal

**Fact.** v4 keeps every v3 limit and adds one electron gate. The directive asked for a residual "materially smaller" than the `γ=1` baseline without giving a number. The factor `0.01`, the floor, and the status names are the choices made here. No sweep was run.

**Inference.** The gate rejects an electron row that kept `γ=1`, because its ratio is 1. The recorded solver residuals should pass it at every nonzero ladder temperature.

**Proposal.** Add the three missing fields to the diagnostic row as audit-only code before any Stage 3 run.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not execute a sweep or establish any `T_min`.
- A `distinct` status is a density check. It says nothing about the accuracy of `Re χ`.
- Does not lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change the production kernel or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
