# Stage 4 re-check: the `τ=0.02` switch down to `h/1024`

**Status:** `Q_MU_STAGE4_RECHECK_NOTE`. Protocol Stage 4 was run a second time, with finer steps and one new sample. **All three samples are `discretization`, so the stage classification is `discretization`.** The switch was not moved and the jump stays on `HOLD`. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. No `T_min` is established. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`stage4_run_note.md`](stage4_run_note.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) §4 · [`tolerance_draft_v6.md`](tolerance_draft_v6.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `dad2ed6f0210ab268dc5932140900f0e112b51a2`

---

## 1. Result

- **The `τ=0.02` jump is discretization error at all three samples.** At `h/1024` its largest value over all node shifts is between `3.2e-08` and `1.4e-07`, against the unchanged limit of `1e-6`.
- **It is not a precision or truncation effect.** Neither changes the jump by more than `1.3e-12`.
- **Production is unchanged.** It still uses step `h`, where the jump is `3.2e-03` to `1.0e-02` in size. Knowing the cause does not remove the error.

The first run's `unresolved` result stays as recorded in [`stage4_run_note.md`](stage4_run_note.md). This run does not re-score it.

---

## 2. Fixed before the run

| Item | Value |
|------|-------|
| Sample A | `q̄=0.50`, `ω̄=0.30`, `γ=1`, `ζ=0.05`. Seen before |
| Sample B | `q̄=0.85`, `ω̄=0.15`, `γ=1`, `ζ=0.08`. Seen before |
| Sample C | `q̄=0.65`, `ω̄=0.35`, `γ=1`, `ζ=0.08`. **New** |
| Core pair | `τ=0.02` with `fd_only`, and `nextafter(0.02, 0)` with the excised formula |
| Steps | `h/f`, `f = 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024`, all seven node shifts |
| Rungs | Fp64, Fp128, Fp256 |
| Truncation controls | `L/2`, `2L`, `20τ`, `80τ`, no cut, at `f = 1, 32` |
| Combining rule | `discretization` only if all three samples are `discretization`. Otherwise `unresolved` |

`J` is `fd_only` at `0.02` minus the excised value just below it. `Env` is the largest `|J|` over the seven shifts.

| Check | Condition |
|-------|-----------|
| K1, reference | Changes by `<= 1e-12` across the pair, and its own error is `<= 1e-6` |
| K2, precision | At every step and shift, `J` changes by `<= 1e-12` from Fp64 to Fp128 and `<= 1e-30` from Fp128 to Fp256. No fallback |
| K3, grid | On every rung `Env` falls at every halving. At the finest step, `Env` and the largest `E_abs` of both formulas are `<= 1e-6` |
| K4, truncation | Each control changes `J` by `<= 1e-9` |

**Every numeric limit is the same as in the first run.** The one difference is that K3 is read at `h/1024`, the finest step here, instead of `h/256`. That step was chosen because sample A missed the limit at `h/256`.

The widening pairs and range scan of the first run were not repeated.

| Provenance | Value |
|------------|-------|
| Command / exit code | `./recheck run` / `0` |
| `recheck.cpp` sha256, recorded before the run and unchanged after it | `b7909d72b7457e304cc91b886c10cbde6c7a4de2f76082871c9f7651bf7c761d` |
| `recheck.log` sha256 | `251c09bf46c02f70694ee0251b299b3ac893b772ec5ba227974894fb1aff63e3` |
| Rows / excluded | 1566 / 0. No fallback |
| Overlap with the first run | All 54 step summaries for A and B, `h` to `h/256` on three rungs, are identical |

The driver and log are outside the repository.

---

## 3. Classification

| Check | Sample A | Sample B | Sample C |
|-------|----------|----------|----------|
| K1, change of the reference | `3.3e-16` | `0` | `0` |
| K2, Fp64 to Fp128 | `2.8e-13` | `2.0e-13` | `2.0e-13` |
| K2, Fp128 to Fp256 | `1.2e-34` | `8.6e-35` | `2.1e-34` |
| K3, `Env` falls at every halving | Yes | Yes | Yes |
| K3, `Env` at `h/1024` | `1.4e-07` | `3.2e-08` | `4.9e-08` |
| K4, largest change, from `20τ` | `9.0e-13` | `7.4e-13` | `1.2e-12` |
| **Class** | **`discretization`** | **`discretization`** | **`discretization`** |

**Stage classification, by the combining rule: `discretization`.**

Production `evaluate_lindhard` matches the audit formulas on both sides of the switch to within `3.4e-16`. Its jump is `-8.5183e-03` at A, `-1.0091e-02` at B, and `+3.2494e-03` at C.

---

## 4. Step refinement

Fp64 `Env`. Fp128 and Fp256 give the same values to the digits shown.

| Step | A | B | C |
|------|---|---|---|
| `h` | `1.5e-01` | `2.9e-02` | `8.7e-02` |
| `h/2` | `1.6e-02` | `5.8e-03` | `1.9e-02` |
| `h/4` | `8.0e-03` | `1.4e-03` | `2.0e-03` |
| `h/8` | `1.5e-03` | `7.3e-04` | `1.0e-03` |
| `h/16` | `3.4e-04` | `2.9e-04` | `2.6e-04` |
| `h/32` | `6.4e-05` | `3.4e-05` | `5.4e-05` |
| `h/64` | `2.5e-05` | `1.9e-05` | `7.6e-06` |
| `h/128` | `5.4e-06` | `1.9e-06` | `5.0e-06` |
| `h/256` | `2.1e-06` | `7.4e-07` | `1.5e-06` |
| `h/512` | `2.8e-07` | `1.1e-07` | `3.9e-07` |
| `h/1024` | `1.4e-07` | `3.2e-08` | `4.9e-08` |

- **From `h/64` on, the remaining jump is all excised-formula error.** The largest `fd_only` error is at most `2.0e-10` at `h/64` and `2.8e-13` at `h/1024`.
- The fall is uneven, by a factor of 1.5 to 10 per halving, because it depends on where the nodes sit.
- C is also above `1e-6` at `h/256`, so A was not a special case there.

---

## 5. Disposition

| Species | `T` at the switch, A / B / C | `T_min` |
|---------|------------------------------|---------|
| `electron_majority` | 2681 K / 2732 K / 2732 K | **`"not_established"`** |
| `electron_minority` | 2508 K / 2455 K / 2455 K | **`"not_established"`** |
| `ion_fe` | 0.0402 K / 0.0402 K / 0.0402 K | **`"not_established"`** |

No temperature was tested as a floor. The `fd_only`, `mono_hold=0`, and `mono_exception_open` records are unchanged.

---

## 6. Limits

- **Only C is a new sample.** A and B were expected to pass from the trend in the first run.
- All samples use the same kernel, reference, and audit code.
- Only `γ=1` was run. Fixed-density `γ(T)` was not.
- The result covers the cause of the jump. It does not show that production is accurate near the switch. The first run found production above `tol_abs` from about `τ=0.0015` to `1.8` at A and B.

---

## 7. Regression checks

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 38/38 |
| `test_phase1_kk_precision_ladder` | `0` | Log byte-identical to the earlier one, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

---

## 8. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 9. Fact / Inference / Proposal

**Fact.** With limits unchanged and the combining rule fixed beforehand, all three samples meet K1 to K4. The stage classification is `discretization`. The switch, the production step, and every `HOLD` are unchanged.

**Inference.** The jump has the same cause at other `γ=1` samples in all likelihood, because it comes from summing the kink of `max(γ−s², 0)` on a finite grid. Its size and sign depend on the sample and on node position.

**Proposal.** Two separate directives could follow. One is Stage 5, the cross-rung gate, with its rows and limits fixed first. The other is a decision on the production quadrature near the switch, which would change production values and needs its own review. Neither follows automatically from this note.

---

## 10. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not accept the `τ=0.02` jump, move the switch, or lift its `HOLD`.
- No `T_min` is established, for any species.
- Does not lift Q-μ HOLD or resolve the `mono_hold=0` exception.
- Does not execute Stage 5, re-score an earlier run, or change a recorded result.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
