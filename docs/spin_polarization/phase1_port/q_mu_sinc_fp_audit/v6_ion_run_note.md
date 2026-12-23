# First v6 ion audit run

**Status:** `Q_MU_V6_ION_RUN_NOTE`. Records one audit-only ion run judged under v6, with `floor_diagnostic` labels. **`T_min` stays `"not_established"` for all three species.** This is not a protocol stage. No earlier run is re-scored or labeled. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`tolerance_draft_v6.md`](tolerance_draft_v6.md) · [`v6_floor_labels_note.md`](v6_floor_labels_note.md) · [`stage2_run_note.md`](stage2_run_note.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Run HEAD (parent / pre-commit):** `8e76f94102ba45c2b9d8a26ad03d78adf2c729a5`

---

## 1. Fixed plan

All values were fixed in the driver before any `Re χ` was evaluated. The input gate accepted every sample.

| Item | Value |
|------|-------|
| Sample | `q̄=0.85`, `ω̄=0.15`, `ζ=0.08`. Not used in any earlier run |
| Species | `ion_fe` only |
| `γ` rules | `fixed_unity` (`γ=1`) and `fixed_density` (`γ(T)`) |
| Temperatures | 70, 15, 5, 1.5, 0.7 K |
| Steps `h/f` | `f = 1, 2, 5, 10` |
| Shifts | All seven at each step. Five where `γ≤0`. The trend and labels follow shift 0 |
| Rungs | Fp64, Fp128, Fp256 |
| Truncation controls | `L/2`, `2L`, `20τ`, `80τ`, no cut, at **every** step |
| Ladder comparison | 80, 40, 20, 10, 4, 1, 0 K at `h`, unshifted, Fp64 and reference |

| `T` (K) | `τ` | `γ(T)` |
|---------|-----|--------|
| 70 | `34.84` | −195.5 |
| 15 | `7.467` | −24.55 |
| 5 | `2.489` | −3.945 |
| 1.5 | `0.7467` | 0.4176 |
| 0.7 | `0.3484` | 0.8816 |

For `fixed_density` the 0 K baseline is `γ=1`, as in the Stage 2 run.

| Provenance | Value |
|------------|-------|
| Command / exit code | `./v6run v6` / `0` |
| `v6run.cpp` sha256, recorded before the run and unchanged after it | `844a98b0e647dfd963ef20d2f17db90550566c3ec6a5be25410de0ced65ee20b` |
| `v6run.log` sha256 | `4bfa7b6dd17139567e13460b0e04b1e6f1c642ff10f642bd5e7fd75e2e239fd8` |
| Rows / excluded | 1460 / 0. No fallback |

**Not run.** Both electron species are `not_run`: v6 adds no electron rule, and the production step already failed `tol_th` in every earlier electron run. Protocol Stages 3–5 are `not_run`.

**Limits of independence.** The sample is new, but the kernel, reference, and audit code are the same as before.

---

## 2. Trend gate and labels

**The v5 trend gate passes in all 30 sequences.** Every label below therefore sits on a passing sequence. The run contains no trend failure for a label to explain.

| `T` (K) | Rule | Fp64 | Fp128 | Fp256 |
|---------|------|------|-------|-------|
| 70 | `γ=1` | `rounding_floor_limited` | `rounding_floor_limited` | `truncation_floor_limited` |
| 15 | `γ=1` | `rounding_floor_limited` | `none` | `not_measured` |
| 5 | `γ=1` | `none` | `none` | `not_measured` |
| 1.5 | `γ=1` | `none` | `none` | `not_measured` |
| 0.7 | `γ=1` | `none` | `none` | `not_measured` |
| 70 | `γ(T)` | `rounding_floor_limited` | `rounding_floor_limited` | `truncation_floor_limited` |
| 15 | `γ(T)` | `rounding_floor_limited` | `rounding_floor_limited` | `not_measured` |
| 5 | `γ(T)` | `rounding_floor_limited` | `none` | `not_measured` |
| 1.5 | `γ(T)` | `none` | `none` | `not_measured` |
| 0.7 | `γ(T)` | `none` | `none` | `not_measured` |

| Label | Count |
|-------|-------|
| `rounding_floor_limited` | 8 |
| `truncation_floor_limited` | 2 |
| `none` | 12 |
| `not_measured` | 8, all on Fp256, which has no `r(N)` |

- The truncation label was withheld twice as `truncation_not_resolved`, both on Fp128: 70 K at `γ=1` and 15 K at `γ(T)`. No other condition withheld a label.
- `unresolved_at_floor=1` in 4 sequences. All four also met v5 §4.2.
- All 360 cut controls changed the value by exactly `0`, as expected on `fd_only` rows. `t(N)` is the `2L` effect alone.

The two truncation labels, at 70 K on Fp256:

| Rule | Changes | `T_tr` |
|------|---------|--------|
| `γ=1` | `2.6e-26`, `3.7e-39`, `7.1e-41` | `1.7e-38`, `2.9e-38`, `3.3e-38` |
| `γ(T)` | `2.9e-41`, `1.3e-41`, `2.5e-43` | `6.2e-41`, `1.0e-40`, `1.2e-40` |

---

## 3. Production step and other gates

Fp64 values at `h`, shift 0. `shift_status="n/a"` on every row. The secondary check is diagnostic only:

| `T` (K) | Rule | `E_abs` | `E_th` | `tol_abs` | `tol_th` | `tol_rung` | Secondary check |
|---------|------|---------|--------|-----------|----------|------------|-----------------|
| 70 | `γ=1` | `9.8e-15` | `4.3e-15` | passes | passes | **fails** | `fd_only_shift_stable` |
| 15 | `γ=1` | `1.8e-12` | `2.8e-12` | passes | passes | passes | `fd_only_shift_stable` |
| 5 | `γ=1` | `4.5e-08` | `4.0e-07` | passes | passes | passes | `fd_only_shift_stable` |
| 1.5 | `γ=1` | `1.7e-04` | `1.9e-03` | **fails** | **fails** | passes | `fd_only_unresolved` |
| 0.7 | `γ=1` | `1.6e-03` | `2.7e-02` | **fails** | **fails** | passes | `fd_only_unresolved` |
| 70 | `γ(T)` | `4.9e-17` | `2.4e-16` | passes | passes | passes | `fd_only_shift_stable` |
| 15 | `γ(T)` | `1.8e-16` | `0` | passes | passes | passes | `fd_only_shift_stable` |
| 5 | `γ(T)` | `8.2e-10` | `1.2e-09` | passes | passes | passes | `fd_only_shift_stable` |
| 1.5 | `γ(T)` | `4.4e-05` | `1.3e-04` | **fails** | **fails** | passes | `fd_only_unresolved` |
| 0.7 | `γ(T)` | `2.4e-03` | `1.8e-02` | **fails** | **fails** | passes | `fd_only_unresolved` |

- The `tol_th` failures are in the absolute part only. The relative part passes everywhere.
- **`tol_rung` failure.** At 70 K, `γ=1`, Fp128 and Fp64 differ by `3.3e-12` against the limit `1e-12`. It happens on one row, step `h/2` at shift `0.375`. The label at that temperature uses shift 0 rows, where the difference is at most `2.5e-14`, so v6 §3.3 did not withhold it. The temperature still fails `tol_rung`.
- `ε_trunc`, `t0_delta`, `tol_ref`, and fallback pass everywhere. `tol_n` passes in every `γ(T)` row. The largest reference change between subdivisions is `1.4e-14`.
- Rows with `γ≤0` carry `gamma_nonpositive_audit=1`. None feeds production `G`.

---

## 4. Monotonicity

`Re χ` at `h` on Fp64, with the reference beside it:

| `T` (K) | `γ=1`, production | `γ=1`, reference | `γ(T)`, production | `γ(T)`, reference |
|---------|-------------------|------------------|--------------------|-------------------|
| 1.5 | −0.840016 | −0.840186 | −0.579208 | −0.579164 |
| 1 (ladder) | −0.845057 | −0.845024 | −0.705296 | −0.704719 |
| 0.7 | −0.868340 | −0.866701 | −0.797976 | −0.795545 |
| 0 (ladder) | −0.928485 | −0.928485 | −0.928485 | −0.928485 |

| Rule | Production, all rungs | Reference |
|------|-----------------------|-----------|
| `γ=1` | Reverses at low temperature. `mono_hold=0` | Same |
| `fixed_density` | Monotone down to 0 K. `mono_hold=1` | Same |

This matches the direction seen in Stage 2, now at a second sample. **It does not close Stage 3, lift `mono_hold=0`, or close `mono_exception_open`.**

---

## 5. Disposition

| Species | Main reason | `T_min` |
|---------|-------------|---------|
| `electron_majority` | `not_run` here | **`"not_established"`** |
| `electron_minority` | `not_run` here | **`"not_established"`** |
| `ion_fe` | Every nonzero row is `fd_only`. `tol_abs` and `tol_th` fail at 1.5 K and below, `tol_rung` fails at 70 K for `γ=1`, and `mono_hold=0` for `γ=1` | **`"not_established"`** |

Rows at `γ(T)` pass every other gate at 70, 15, and 5 K. They are still `fd_only` with `γ≤0`, so they give no floor.

---

## 6. Regression checks

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 38/38 |
| `test_phase1_kk_precision_ladder` | `0` | Log byte-identical to the earlier one, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

---

## 7. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain, re-observed | `64e6aedae2cb710d14fc24911a86193d3ffbc4c3` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 8. Fact / Inference / Proposal

**Fact.** The trend gate passes in all 30 ion sequences. The labels appear on 10 of them. No temperature qualifies for a floor. The reversal is present at `γ=1` and absent at fixed density, in production and the reference.

**Inference.**

- The labels work as coded, but **this run does not show that they are useful**. They appeared only on passing sequences, so a label does not mark a problem by itself.
- Rounding labels cluster at high temperature, where the sums converge within a step or two and only rounding is left. That fits the warning in [`v6_floor_labels_note.md`](v6_floor_labels_note.md) §5.
- The `tol_rung` failure is probably a near-pole node. On that grid one node lies about `1.2e-05` from the pole `ξ = (ω̄/q̄ − q̄)/2`, where binary64 loses digits to cancellation. This was not tested separately.

**Proposal.** These need separate directives:

- Decide whether labels should be reported only when the trend gate fails. That needs a new tolerance draft before the next run.
- Decide what closes Stage 3, now that two samples agree on the direction.
- Decide whether an ion `fd_only` accuracy criterion is wanted. Without one, `ion_fe` cannot get a floor.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established. Labels and passing `fd_only` rows are not a floor.
- The reversal reading holds for ideal-gas samples. It is not an interacting result.
- Does not re-score or label any earlier run.
- Does not execute or close a protocol stage, lift Q-μ HOLD, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
