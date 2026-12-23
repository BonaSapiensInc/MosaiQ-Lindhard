# Stage 4 run: bracketing the `τ=0.02` switch

**Status:** `Q_MU_STAGE4_RUN_NOTE`. Protocol Stage 4 was run once. **Sample A, where the jump was first recorded: `unresolved`. Sample B: `discretization`. Stage result: `unresolved`.** The switch was not moved and the jump stays on `HOLD`. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. No `T_min` is established. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) §4 · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) §4 · [`tolerance_draft_v6.md`](tolerance_draft_v6.md) · [follow-up note](../q_mu_80_to_0k_audit_followup_note.md) §3.1<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `c39feab7879d93585cd3d11f8657b6b1cbfec2d0`

---

## 1. Result

- **Precision is ruled out as the cause at both samples.** The jump is the same on Fp64, Fp128, and Fp256 to within `1.2e-13`.
- **The jump shrinks at every halving of the step, at both samples.** At `h/256` its largest value over all node shifts is `2.1e-06` at A and `7.4e-07` at B.
- **Sample A misses the fixed limit of `1e-6` by about a factor of two**, so it is `unresolved`. The limit was not changed and no finer step was added after the result was seen.

---

## 2. Fixed before the run

| Item | Value |
|------|-------|
| Sample A | `q̄=0.50`, `ω̄=0.30`, `γ=1`, `ζ=0.05`. The default ladder sample, where the `8.5e-3` jump was recorded |
| Sample B | `q̄=0.85`, `ω̄=0.15`, `γ=1`, `ζ=0.08` |
| Core pair | `τ=0.02` with `fd_only`, and `nextafter(0.02, 0)` with the excised formula |
| Widening pairs | `0.02·(1±δ)`, `δ = 1e-9, 1e-6, 1e-3, 0.01, 0.05, 0.1, 0.25, 0.5` |
| Steps, core pair | `h/f`, `f = 1, 2, 4, 8, 16, 32, 64, 128, 256`, all seven node shifts |
| Steps, widening pairs | `f = 1, 8, 32`, no shift |
| Rungs | Fp64, Fp128, Fp256 |
| Truncation controls | `L/2`, `2L`, `20τ`, `80τ`, no cut, at `f = 1, 32` |
| Range scan | 81 values, `τ = 0.02·2^(k/4)`, `k = −40…40`, at `f = 1, 8, 32`, Fp64, no shift |

`J` is `fd_only` at `0.02` minus the excised value just below it. `Env` is the largest `|J|` over the seven shifts.

| Check | Condition |
|-------|-----------|
| K1, reference | Changes by `<= 1e-12` across the pair, and its own error is `<= 1e-6` |
| K2, precision | At every step and shift, `J` changes by `<= 1e-12` from Fp64 to Fp128 and `<= 1e-30` from Fp128 to Fp256. No fallback |
| K3, grid | On every rung `Env` falls at every halving. At `h/256`, `Env` and the largest `E_abs` of both formulas are `<= 1e-6` |
| K4, truncation | Each control changes `J` by `<= 1e-9` |

- `discretization`: K1 to K4 all hold.
- `precision`: K1 holds and K2 fails.
- `unresolved`: anything else.

These checks are choices made for this run. They were written with the recorded jump and its `h/32` check already known.

| Provenance | Value |
|------------|-------|
| Command / exit code | `./stage4 run` / `0` |
| `stage4.cpp` sha256, recorded before the run and unchanged after it | `fbcf3fe032736ee9c3343786ae9a87f3a1f530a877a5a574b7bde8fc554df921` |
| `stage4.log` sha256 | `09a7b0e63dd5e5fd95bd8f6f09f02d321c6ab2a53eb6284076bff4b01cb386a8` |
| Rows / excluded | 2496 / 0. No fallback |

The driver and log are outside the repository.

---

## 3. Classification

| Check | Sample A | Sample B |
|-------|----------|----------|
| K1 | Holds. Reference changes by `3.3e-16` | Holds. Reference changes by `0` |
| K2 | Holds. Largest changes `8.7e-14` and `3.1e-35` | Holds. Largest changes `1.2e-13` and `3.0e-35` |
| K3 | **Fails.** `Env` falls at every halving, but ends at `2.1e-06` | Holds. `Env` ends at `7.4e-07` |
| K4 | Holds. Largest change `9.0e-13`, from `20τ` | Holds. Largest change `7.4e-13`, from `20τ` |
| **Class** | **`unresolved`** | **`discretization`** |

No rule for combining samples was fixed before the run. The stage result is therefore the more cautious of the two, `unresolved`.

Production `evaluate_lindhard` was called on both sides of the switch and matches the audit formulas to within `3.4e-16`. Its jump is `-8.5183e-03` at A, which reproduces the recorded value, and `-1.0091e-02` at B.

---

## 4. Step refinement

Fp64 values. The Fp128 and Fp256 values of `J` and `Env` are the same to the digits shown.

| Step | A: `J`, no shift | A: `Env` | A: worst `fd_only` | A: worst excised | B: `J`, no shift | B: `Env` | B: worst `fd_only` | B: worst excised |
|------|------------------|----------|--------------------|------------------|------------------|----------|--------------------|------------------|
| `h` | `-8.5e-03` | `1.5e-01` | `1.4e-01` | `1.1e-02` | `-1.0e-02` | `2.9e-02` | `2.6e-02` | `4.0e-03` |
| `h/2` | `3.8e-03` | `1.6e-02` | `1.4e-02` | `1.7e-03` | `-1.5e-03` | `5.8e-03` | `4.6e-03` | `1.2e-03` |
| `h/4` | `7.6e-05` | `8.0e-03` | `7.2e-03` | `1.2e-03` | `-1.6e-04` | `1.4e-03` | `1.3e-03` | `5.4e-04` |
| `h/8` | `2.2e-04` | `1.5e-03` | `7.2e-04` | `8.5e-04` | `-1.6e-04` | `7.3e-04` | `3.2e-04` | `4.1e-04` |
| `h/16` | `7.4e-05` | `3.4e-04` | `5.6e-05` | `2.8e-04` | `2.5e-05` | `2.9e-04` | `3.6e-05` | `2.5e-04` |
| `h/32` | `-3.3e-06` | `6.4e-05` | `6.0e-07` | `6.4e-05` | `-2.0e-05` | `3.4e-05` | `2.8e-07` | `3.3e-05` |
| `h/64` | `-1.0e-06` | `2.5e-05` | `2.0e-10` | `2.5e-05` | `1.7e-06` | `1.9e-05` | `1.2e-10` | `1.9e-05` |
| `h/128` | `-2.4e-06` | `5.4e-06` | `1.9e-14` | `5.4e-06` | `-8.4e-07` | `1.9e-06` | `1.1e-14` | `1.9e-06` |
| `h/256` | `2.9e-07` | `2.1e-06` | `8.8e-14` | `2.1e-06` | `5.7e-08` | `7.4e-07` | `4.5e-14` | `7.4e-07` |

"Worst" is the largest error against the reference over the seven shifts.

- **The unshifted jump changes sign and does not fall steadily.** At A it is larger at `h/128` than at `h/64`. One unshifted refinement check, such as the earlier `h/32` one, is therefore weak evidence by itself.
- **The two formulas converge at very different rates.** `fd_only` is at rounding level by `h/128`. The excised formula falls roughly as the square of the step, and from `h/64` on it is the whole remaining jump.
- At `h`, the jump depends strongly on where the nodes sit. A shifted grid can give `1.5e-01` at A.

---

## 5. The gap does not depend on `τ`

This prediction was fixed before the run but is not part of the classification. At one `τ`, `fd_only` minus excised should equal the sinc error on the kink of `max(γ−s², 0)`. Apart from the `40τ` cut, that does not depend on `τ`.

**It holds.** Over all 18 values from `τ=0.01` to `0.03`, three steps, three rungs, and both samples, the gap changes by at most `1.4e-15` against a limit of `1e-12`.

---

## 6. Where production exceeds `tol_abs`

From the scan at `γ=1`. "Exceeds" means `E_abs > 1e-6`. Edges are the first and last scan values that exceed it, and every scan value between them does too.

| Step | A: `τ` range | A: largest error | B: `τ` range | B: largest error |
|------|--------------|------------------|--------------|------------------|
| `h`, production | `0.0015` to `1.8` | `1.1e-02` at `τ=0.095` | `0.0015` to `1.8` | `1.2e-02` at `τ=0.095` |
| `h/8` | `0.0015` to `0.067` | `1.0e-04` at `τ=0.02` | `0.0015` to `0.080` | `1.5e-04` at `τ=0.02` |
| `h/32` | `0.0050` to `0.017` | `3.3e-06` at `τ=0.017` | `0.0030` to `0.017` | `1.9e-05` at `τ=0.017` |

- For `ion_fe`, the production range is about 0.003 K to 3.6 K. The next scan values outside it, 0.0025 K and 4.3 K, are within the limit.
- The affected range reaches far beyond the switch. The jump is only its most visible point.
- Each formula taken over the whole scan, at `h`: `fd_only` exceeds the limit from the lowest scan value up to `τ=1.8`, and the excised formula from `0.0015` up to the highest scan value. This is the same at both samples.
- The scan is a sample of points, without shifts. A pass between or outside points is not shown, and **no entry here is a `T_min`.**

---

## 7. Disposition

| Species | `T` at the switch, A / B | `T_min` |
|---------|--------------------------|---------|
| `electron_majority` | 2681 K / 2732 K | **`"not_established"`** |
| `electron_minority` | 2508 K / 2455 K | **`"not_established"`** |
| `ion_fe` | 0.0402 K / 0.0402 K | **`"not_established"`** |

The response depends only on the reduced sample, so one run covers all three species at `γ=1`. No temperature was tested as a floor. The `fd_only` and `mono_hold=0` records are unchanged.

---

## 8. Limits

- Sample A was already known to jump. Only B is a new sample for this question, and it uses the same kernel, reference, and audit code.
- Only `γ=1` was run. Fixed-density `γ(T)` was not.
- The factor of two at A is measured only at `h/256`. That it would pass at a finer step is an expectation, not a result.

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

**Fact.** Stage 4 was run once with everything in §2 fixed beforehand. A is `unresolved` because `Env` at `h/256` is `2.1e-06`. B is `discretization`. Precision and truncation do not explain the jump at either sample.

**Inference.** The jump is very probably discretization at A too: `Env` falls at every halving, the remainder is all excised-formula error, and the gap does not depend on `τ`. The rule was not met, so the class stays `unresolved`. Because the gap does not depend on `τ`, moving the switch at the production step would move the jump, not remove it.

**Proposal.** Under a separate directive, repeat the core pair at finer steps, for example up to `h/1024`, with the limits here unchanged and a rule for combining samples fixed beforehand. Include at least one new sample, because A and B have now been seen. Any change to the switch or the production step is a separate decision.

---

## 12. Non-claims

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
