# Stage 5 run: cross-rung FP gate

**Status:** `Q_MU_STAGE5_RUN_NOTE`. Protocol Stage 5 was run once on a new sample. **The three rungs agree within `tol_rung` on every row, for all three species. No temperature passes the other gates, so no `T_min` is established.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) §5 · [`tolerance_draft_v6.md`](tolerance_draft_v6.md) · [`stage4_recheck_note.md`](stage4_recheck_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `8c44a041d802cf9ddfab3684e04f1f0d12ac6a01`

---

## 1. Result

- **Rounding is not what blocks a floor here.** The largest rung difference is `2.0e-13` from Fp64 to Fp128 and `1.1e-34` from Fp128 to Fp256, against limits of `1e-12` and `1e-30`.
- **No row was held or fell back.** All 3018 logged rows ran on the rung that was requested.
- **Agreement did not give a floor.** All 26 cases (species, temperature, `γ` rule) meet the rung rules, and all 26 fail at least one other gate on every rung.
- **Two gate results still change with the rung** (§5). Neither changes a decision.
- **This does not clear every earlier row.** The 70 K ion `tol_rung` failure in [`v6_ion_run_note.md`](v6_ion_run_note.md) stands (§6).

---

## 2. Fixed before the run

| Item | Value |
|------|-------|
| Sample | `q̄=0.70`, `ω̄=0.25`, `ζ=0.05`. New |
| `γ` rules | `γ=1`, and fixed-density `γ(T)` |
| `electron_majority`, `electron_minority` | 2400, 1200, 600 K at `h/f`, `f = 1, 16, 64, 256, 1024`. 80 K at `f = 1, 64, 256, 1024, 4096` |
| `ion_fe` | 80, 20, 5, 1, 0.1 K at `f = 1, 2, 4, 8, 16` |
| Shifts | All seven node shifts at every step |
| Rungs | Fp64, Fp128, Fp256, each requested explicitly with `allow_promote=0` |
| Also compared | Every truncation control row and the 0 K baseline |
| Limits | `tolerance_draft_v6.md`, unchanged |

Every electron row is below the `τ=0.02` switch and every nonzero ion row is above it.

A temperature is eligible for `T_min` only if all five rules hold for its `γ` rule:

| Rule | Condition |
|------|-----------|
| R1, request | All three rungs are present, and `rung_request` equals the executed `rung` on every row |
| R2, exclusion and propagation | No row on any rung has `fallback_flag=1` or `PRECISION_HOLD=1`. `ulp_downcast=1` alone does not count |
| R3, agreement | Every row meets `tol_rung`, compared only at identical step, extent, cut, and shift |
| R4, other gates | Every other gate passes on all three rungs. A higher rung never stands in for Fp64. `fd_only` ion rows cannot pass (v5 §5, kept by v6) |
| R5, warmer temperatures | Every warmer tested temperature is eligible too |

| Provenance | Value |
|------------|-------|
| Command / exit code | `./stage5 stage5` / `0` |
| `stage5.cpp` sha256, recorded before the run and unchanged after it | `974a8f76661b770f8ecd8d5f640dc7b8dab256f1e61e3bd7e55030f1bd383202` |
| `stage5.log` sha256 | `05e874de1a3434bd839bc731f123f87ec034c224d35c10b6409fda5a9ac2668b` |
| Rows / excluded | 3018 / 0. The 0 K baseline is logged again for each case, so 2949 rows are distinct |

The source was changed once after its plan listing and before any `Re χ` was evaluated, to report `T_min` separately for each `γ` rule. The plan listing was identical before and after. The driver and log are outside the repository.

**Rule check on synthetic faults.** The run had no held rows, so R2 was never triggered by real data. The driver therefore first applies the same decision function to copies of one ion row set with faults written in. All 11 cases gave the expected answer:

- A fallback on Fp64 or Fp128, or a hold on Fp256, blocks the temperature.
- A wrong executed rung, an Fp128 row in the Fp64 slot, or a different grid blocks it.
- A failed Fp64 gate blocks it even when both higher rungs pass, and so does a failed warmer temperature.
- Agreeing rungs with failed gates are not eligible.
- `ulp_downcast=1` alone does not block, and a clean set with its gates forced to pass is eligible.

These are tests of the rules, not results.

---

## 3. Cross-rung result

| Species | Rows | Fallback / hold | `ulp_downcast=1` | Max `|Fp128−Fp64|` | Max `|Fp256−Fp128|` | Over limit | Cross-rung |
|---------|------|-----------------|------------------|--------------------|---------------------|------------|------------|
| `electron_majority` | 984 | 0 / 0 | 656 | `1.4e-16` | `7.1e-38` | 0 | `consistent` |
| `electron_minority` | 984 | 0 / 0 | 656 | `1.1e-16` | `7.3e-38` | 0 | `consistent` |
| `ion_fe` | 1050 | 0 / 0 | 700 | `2.0e-13` | `1.1e-34` | 0 | `consistent` |

- `ulp_downcast=1` appears on every Fp128 and Fp256 row and on no Fp64 row, as expected.
- The largest ion difference is at 80 K with `γ=1`, a factor of five inside the limit.
- `consistent` means R1 to R3 hold at every tested temperature and `γ` rule. It describes this matrix only.

---

## 4. Other gates

Production step, Fp64. The failed gates listed are the same on Fp128 and Fp256, except as described in §5.

| Species | `T` (K) | `E_abs`, `γ=1` / `γ(T)` | `E_th`, `γ=1` / `γ(T)` | Failed for both `γ` rules |
|---------|---------|-------------------------|------------------------|---------------------------|
| `electron_majority` | 2400 | `1.7e-04` / `1.7e-04` | `1.00` / `0.55` | `tol_abs`, `tol_th` |
| `electron_majority` | 1200 | `4.3e-05` / `4.3e-05` | `1.00` / `0.54` | `tol_abs`, `tol_th` |
| `electron_majority` | 600 | `1.1e-05` / `1.1e-05` | `1.00` / `0.54` | `tol_abs`, `tol_th`, no surviving node |
| `electron_majority` | 80 | `1.9e-07` / `1.9e-07` | `1.00` / `0.54` | Relative `tol_th`, no surviving node |
| `electron_minority` | 2400 | `2.0e-04` / `2.0e-04` | `1.00` / `0.55` | `tol_abs`, `tol_th` |
| `electron_minority` | 1200 | `4.9e-05` / `4.9e-05` | `1.00` / `0.54` | `tol_abs`, `tol_th` |
| `electron_minority` | 600 | `1.2e-05` / `1.2e-05` | `1.00` / `0.54` | `tol_abs`, `tol_th`, no surviving node |
| `electron_minority` | 80 | `2.2e-07` / `2.2e-07` | `1.00` / `0.54` | Relative `tol_th`, no surviving node |
| `ion_fe` | 80, 20, 5 | at most `2.4e-08` / `4.6e-10` | at most `2.1e-07` / `6.6e-10` | `fd_only` |
| `ion_fe` | 1 | `5.2e-05` / `3.4e-04` | `6.3e-04` / `1.5e-03` | `tol_abs`, absolute `tol_th`, `fd_only` |
| `ion_fe` | 0.1 | `5.4e-03` / `5.5e-03` | `3.99` / `2.25` | `tol_abs`, `tol_th`, `fd_only` |

- Every electron row at the production step is also `layer_missed`, although the finest step is shift-stable and the trend gate passes.
- At `γ=1`, `t0_delta > 0` also fails for both electron species at 600 K and 80 K on every rung. The 1200 K case is in §5.
- `mono_hold=1` for both electron species.
- For ions at `γ=1`, `mono_hold=0` appears in the reference as well as in production.
- For ions at `γ(T)`, `mono_hold=0` appears in production between 0.1 K and 0 K but not in the reference. The production error at 0.1 K is larger than the step between the two reference values.

---

## 5. Gates that change with the rung

| Case | Fp64 | Fp128 | Fp256 |
|------|------|-------|-------|
| Both electron species, 1200 K, `γ=1`: `t0_delta > 0` | Fails, exactly `0` | Passes | Passes |
| `ion_fe`, 80 K, `γ=1`: trend gate | Fails | Passes | Fails |
| `ion_fe`, 80 K, `γ(T)`: trend gate | Passes | Passes | Fails |

- **Electrons.** The production-step thermal shift is `4.1e-18` for majority and `4.2e-17` for minority. Fp64 cannot resolve that next to a value near `-0.92`, so it gives zero. The reference shifts are `4.3e-05` and `4.9e-05`, so the higher rungs pass this gate without being accurate. The No substitution rule keeps the Fp64 failure.
- **Ions.** The changes that fail the trend are already tiny: below `1e-13` on Fp64 and below `1e-34` on Fp256. The v6 ion floor labels were not computed in this run, so no cause is assigned.

Values within `tol_rung` can therefore still give different pass/fail results when a gate sits near zero.

---

## 6. Rows from earlier stages

Protocol §6 applies this gate to every row that supports a decision. The earlier results were read and not re-scored.

| Source | Recorded cross-rung result |
|--------|----------------------------|
| Stage 1, v5 trend run, high-temperature probe, Stage 2 | Within `tol_rung` |
| v6 ion run | **One failure**, 70 K at `γ=1`: `3.3e-12` against `1e-12`, on the row at step `h/2`, shift `0.375` |
| Stage 3 | No run of its own. It uses the Stage 2 and v6 results |
| Stage 4, both runs | The jump was compared across rungs and is within the same limits |

- The new 80 K ion rows pass, but they are a different sample and temperature. They do not repair the 70 K row.
- The Stage 5 exit condition covers temperatures used for a `T_min` entry. There are no such entries, so it is met only because it has nothing to check.

---

## 7. Disposition

| Species | Cross-rung | Reason no floor is established | `T_min` |
|---------|------------|--------------------------------|---------|
| `electron_majority` | `consistent` | `tol_th` fails at every temperature | **`"not_established"`** |
| `electron_minority` | `consistent` | `tol_th` fails at every temperature | **`"not_established"`** |
| `ion_fe` | `consistent` | Every nonzero row is `fd_only`, and accuracy fails at 1 K and below | **`"not_established"`** |

The `τ=0.02` jump `HOLD`, `mono_hold=0`, and `mono_exception_open` records are unchanged. All five protocol stages now have a recorded result. Under protocol §6 that does not lift Q-μ HOLD.

---

## 8. Limits

- One sample and a few temperatures per species.
- All rungs share the same formulas and quadrature, so agreement cannot reveal an error common to all three.
- Near-pole nodes such as the one in the v6 failure depend on the sample. This run does not show that they are absent elsewhere.

---

## 9. Regression checks

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 38/38 |
| `test_phase1_kk_precision_ladder` | `0` | Log byte-identical to the earlier one, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

---

## 10. Guards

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

## 11. Fact / Inference / Proposal

**Fact.** On this matrix every row ran on its requested rung, none was held, and every comparison is within `tol_rung`. All 26 cases fail at least one other gate on every rung. `T_min` is `"not_established"` for all three species.

**Inference.** The electron floor is limited by the production step, not by precision, because the errors are the same on all three rungs and are far larger than the rung differences. Higher precision alone would not produce a floor.

**Proposal.** Two separate directives could follow. One is a closing summary of the five stages that keeps Q-μ on `HOLD`. The other is a review of the production quadrature at low `τ` and near the switch, which would change production values. Neither follows automatically from this note.

---

## 12. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established, for any species. Rung agreement is not evidence for one.
- Does not lift Q-μ HOLD, accept the `τ=0.02` jump, or move the switch.
- Does not re-score an earlier run or remove the 70 K `tol_rung` failure.
- Does not resolve the `mono_hold=0` exception or report a v6 ion floor label.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
