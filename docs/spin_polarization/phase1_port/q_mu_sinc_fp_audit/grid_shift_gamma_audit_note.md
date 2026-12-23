# Grid-shift and `γ ≤ 0` audit controls

**Status:** `Q_MU_SINC_FP_AUDIT_CONTROLS_NOTE`. Records audit-only code for the Stage 1 and Stage 3 prerequisites. **The `T_min` sweeps remain unexecuted.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`tolerance_draft_v3.md`](tolerance_draft_v3.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `7f47f1e68701dec22c4aadb97195397520457763`. Tests used that tree plus the source changes recorded with this note.

---

## 1. Controls added

All code is Phase 1 only and builds with `MOSAIQ_LINDHARD_BUILD_PHASE1=ON`. The production kernel is unchanged.

| Control | Behavior |
|---------|----------|
| `grid_shift` | Moves every sinc node by a fraction of one step, from `-0.5` to `0.5`. Default `0.0`. Values outside the range throw |
| `gamma_nonpositive_audit` | Must be set for `γ ≤ 0`, and is refused for `γ > 0`. Without it, `γ ≤ 0` throws |
| Ladder gate | The ladder runner now rejects `γ ≤ 0` before any kernel call. Previously it accepted such input |
| Diagnostic row | Schema `lindhard.phase1.kk_quadrature_diag.v1`. Logs `grid_shift`, `gamma_nonpositive_audit`, `trend_floor`, `trend_floor_reached`, `trend_status`, and error against the reference |
| Trend status | Implements [`tolerance_draft_v3.md`](tolerance_draft_v3.md) §3. Fields are `"n/a"` when no trend was evaluated |
| Promotion | Every diagnostic row has `allow_promote=0`. `forbid_diagnostic_feed_into_g` always throws |

`γ ≤ 0` rows carry `row_disposition=gamma_nonpositive_non_promoting`. `PRECISION_HOLD` is not used for this, because the value has no precision fault. It is raised only for non-finite results.

Trend evaluation is available for Fp64 values. Floors for Fp128 and Fp256 are defined, but those rungs still run on the fixed 128-node grid.

---

## 2. Tests

Build directories and the source copy were outside the repository.

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 33/33, including the new `Phase1KkShiftGammaAudit` |
| `test_phase1_kk_precision_ladder` | `0` | Log identical to the previous hardening run |

The first run of the new test failed. It assumed shifted ion values would stay within `1e-3` of the reference, and they do not (§3.1). That assumption was replaced by a check against the size of the ion reversal.

---

## 3. Point checks

These are single-point checks of the controls, not a sweep.

### 3.1 Ion at 1 K, `γ=1`, production step

| `grid_shift` | Error against the reference |
|--------------|-----------------------------|
| `0` | `5.8e-05` |
| `1/8` | `2.5e-03` |
| `1/4` | `4.8e-03` |
| `3/8` | `5.6e-03` |
| `1/2` | `4.4e-03` |

The unshifted error is about 97 times smaller than the worst tested shift. The small 1 K error in the [follow-up note](../q_mu_80_to_0k_audit_followup_note.md) therefore depends on node position and understates the grid sensitivity. The reversal itself is `8.3e-02`, about 15 times the worst error, so it remains. At `h/8` every tested shift agrees with the reference within `1e-13`.

### 3.2 Majority electron at 80 K, `γ=1`, production step

| `grid_shift` | Kept nodes | Thermal shift | Reference |
|--------------|------------|---------------|-----------|
| `0`, `1/8`, `1/4`, `3/8`, `1/2` | 0 | `0` | `2.16e-07` |
| `0.412576…`, node on the edge | 1 | `3.39e-04` | `2.16e-07` |

The planned shifts all miss the thermal layer at the production step. They would agree with each other and still be wrong. A shift that places a node on the edge gives a result about 1,570 times too large. This is the node-alignment failure seen earlier at `γ=(2h)²`, now shown at `γ=1`.

### 3.3 `γ ≤ 0`

At the ion 10 K `τ` with `γ = 0`, `-1`, and `-50`, the sinc sum agrees with the reference within `1e-6` relative. The reference is continuous through `γ=0`, and the response is `0` at `τ=0`. These `γ` values are probes. They are not solutions at fixed density.

### 3.4 Trend status

For the ion at 1 K, steps `h` to `h/16` give `pending`, `decreasing`, `decreasing`, `floor_reached`. Constructed sequences confirm that a zero change with no earlier resolved change, a growing change, a fallback, a non-finite value, and fewer than three grids all fail to pass.

---

## 4. Still missing

- Fixed-density `γ(T)` solver. Added later, see [`fixed_density_gamma_note.md`](fixed_density_gamma_note.md).
- Variable grids on Fp128 / Fp256. Added later, see [`variable_grid_rung_note.md`](variable_grid_rung_note.md).
- Off-ladder temperatures on all rungs.
- Reference precision for electron shifts near 1 K.
- Run HEAD in the ladder log.

---

## 5. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain | `29ee06b9defe08456171278702f29fb95522159e` / **46**. Earlier observed HEAD `5861f7e713d7f07bd645f721f92862c835d413e7`. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 6. Fact / Inference / Proposal

**Fact.** The two controls and the v3 trend status exist in audit-only code, and both suites pass. Shifting the grid raises the ion 1 K error from `5.8e-05` to as much as `5.6e-03`. No planned coarse shift gives the 80 K majority electron a thermal term.

**Inference.** The unshifted production error at one temperature is not a safe estimate of grid error. The spread over shifts is a better one. For electrons, a small spread at the coarse step can mean that every grid missed the layer.

**Proposal.** Before Stage 1, add an edge-aligned shift to the plan and judge shift spread together with kept nodes. Next, add the fixed-density solver for Stage 3. The shift and node-count criteria are now in [plan §4.4](sinc_quadrature_fp_plan.md).

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established. All three species stay `"not_established"`.
- Does not execute the Stage 1–5 sweeps or a fixed-density comparison.
- Does not lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change the production kernel or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
