# v5 trend-gate audit run on a new sample

**Status:** `Q_MU_V5_TREND_GATE_RUN_NOTE`. Records one audit run judged under v5. **`T_min` is `"not_established"` for all three species.** This is not a protocol stage; Stages 2–5 remain unexecuted. Stage 1 is not re-scored. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`tolerance_draft_v5.md`](tolerance_draft_v5.md) · [`trend_gate_fields_note.md`](trend_gate_fields_note.md) · [`stage1_run_note.md`](stage1_run_note.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Run HEAD (parent / pre-commit):** `a76f53b65ac98addf3318e224bc58b896c2ecce5`

---

## 1. Sample and fixed steps

All values were fixed in the driver before any `Re χ` was evaluated.

| Item | This run | Stage 1 |
|------|----------|---------|
| `q̄`, `ω̄` | `0.70`, `0.20` | `0.50`, `0.30` |
| `γ`, `ζ` | `1`, `0.10` | `1`, `0.05` |
| Electron temperatures | 150, 100 K | 80 K |
| Ion temperatures | 100, 30, 6, 2 K | 80, 40, 20, 10, 4, 1 K |
| Electron steps `h/f` | `f = 1, 32, 128, 512, 2048, 8192` | `f = 1, 16, 256, 1024, 4096` |
| Ion steps `h/f` | `f = 1, 3, 6, 12` | `f = 1, 2, 4, 8` |
| Shifts | All seven at every step | Coarsest and finest only |

| Species | `T` (K) | `τ` |
|---------|---------|-----|
| `electron_majority` | 150, 100 | `1.084744e-03`, `7.231629e-04` |
| `electron_minority` | 150, 100 | `1.240017e-03`, `8.266778e-04` |
| `ion_fe` | 100, 30, 6, 2 | `49.77803`, `14.93341`, `2.986682`, `0.9955606` |

- Temperatures are off the ladder. The input gate accepted the sample before any kernel call.
- Everything ran on Fp64, Fp128, and Fp256. The trend follows shift 0.
- Extent (`L/2`, `2L`) and cut (`20τ`, `80τ`, none; electrons only) were varied at the production step `h` only.

**Limits of independence.** v5 §1 warns that its trend rules were written after Stage 1 output was seen. This run avoids repeating the Stage 1 sample, but it is only a partial test: it uses the same kernel, `γ=1`, and reference. The electron steps were chosen with near-edge node counts, which are arithmetic on node positions, so that at least three grids would follow the origin.

---

## 2. Provenance

| Item | Value |
|------|-------|
| Command / exit code | `./v5run` / `0` |
| `v5run.cpp` sha256, recorded before the run and unchanged after it | `92b6052e420e5d1fa31dbf19688eec31e3b84d386affe952c4c309798712f2c2` |
| `v5run.log` sha256 | `db1a14ca5bbc6f67b31dbec6c0cebb31bcded690e8398acadbd8c903986f66c0` |
| Toolchain | Apple clang 21.0.0, x86_64 target, macOS 26.7.3 |
| Rows / excluded | 924 / 0. No fallback |

The driver was built outside the repository and calls only the committed audit code.

---

## 3. Electrons

### 3.1 Shift status

The status is the same on all three rungs, for both species and both temperatures:

| Step | `residual_nodes_near_edge` | `shift_status` |
|------|----------------------------|----------------|
| `h` | 0 | `layer_missed` |
| `h/32` | 0 | `layer_missed` |
| `h/128` | 1 | `alignment_sensitive` |
| `h/512` | 3–6 | `alignment_sensitive` |
| `h/2048` | 14–24 | `shift_stable` |
| `h/8192` | 57–98 | `shift_stable` |

### 3.2 Trend gate

The origin is `h/128` in every case. The printed changes are the same on all three rungs:

| Species | `T` (K) | `pre_resolution` changes | Judged changes | `trend_gate` |
|---------|---------|--------------------------|----------------|--------------|
| majority | 150 | `1.39e-07`, `9.87e-07` | `5.71e-07`, `4.07e-08`, `4.41e-09` | `passes` |
| majority | 100 | `8.32e-09`, `4.41e-07` | `2.24e-07`, `3.67e-08`, `4.41e-09` | `passes` |
| minority | 150 | `2.90e-07`, `1.17e-06` | `7.20e-07`, `4.11e-08`, `4.41e-09` | `passes` |
| minority | 100 | `2.35e-08`, `6.01e-07` | `3.19e-07`, `3.86e-08`, `4.41e-09` | `passes` |

### 3.3 Production row

| Species | `T` (K) | Production shift | Reference shift | `tol_abs` | `tol_th` |
|---------|---------|------------------|-----------------|-----------|----------|
| majority | 150 | `0` | `5.996e-07` | Passes | **Fails**, relative error 1 |
| majority | 100 | `0` | `2.665e-07` | Passes | **Fails**, relative error 1 |
| minority | 150 | `0` | `7.836e-07` | Passes | **Fails**, relative error 1 |
| minority | 100 | `0` | `3.483e-07` | Passes | **Fails**, relative error 1 |

No residual node survives at `h`, so `t0_delta > 0` and node survival also fail.

---

## 4. Ions

Every row is `fd_only`. `shift_status` and the near-edge count stay `"n/a"`.

### 4.1 Trend gate

| `T` (K) | Rung | Changes | `trend_gate` |
|---------|------|---------|--------------|
| 100 | Fp64 | `2.0e-14`, `2.5e-13`, `4.7e-13` | **`trend_not_passed`** |
| 100 | Fp128, Fp256 | `4.7e-28`, `1.7e-29`, `1.5e-28` | **`trend_not_passed`** |
| 30 | Fp64 | `7.1e-15`, `8.4e-14`, `1.4e-13` | **`trend_not_passed`** |
| 30 | Fp128 | `1.4e-17`, `1.7e-35`, `4.3e-36` | `passes` |
| 30 | Fp256 | `1.4e-17`, `6.0e-50`, `8.4e-74` | `passes` |
| 6 | Fp64 | `2.5e-08`, `1.9e-14`, `3.2e-14` | **`trend_not_passed`** |
| 6 | Fp128 | `2.5e-08`, `6.5e-23`, `2.1e-36` | `passes` |
| 6 | Fp256 | `2.5e-08`, `6.5e-23`, `3.1e-43` | `passes` |
| 2 | Fp64 | `4.0e-05`, `2.9e-13`, `1.6e-14` | `passes` |
| 2 | Fp128, Fp256 | `4.0e-05`, `3.0e-13`, `2.3e-23` | `passes` |

`unresolved_at_floor=1` on Fp64 at 100 and 30 K. A later change rose above the floor in both, so v5 §4.2 could not be used. `floor_conditions_met` is `0` in every sequence of this run.

### 4.2 Production row and other gates

| `T` (K) | `E_abs` at `h`, Fp64 | `tol_abs` | `tol_th` | Truncation |
|---------|----------------------|-----------|----------|------------|
| 100 | `1.7e-14` | Passes | Passes | **Fails on Fp256**: `1.49e-08` with `L/2`, limit `1e-8` |
| 30 | `4.4e-15` | Passes | Passes | Passes |
| 6 | `2.5e-08` | Passes | Passes | Passes |
| 2 | `4.0e-05` | **Fails** | **Fails** the absolute part | Passes |

- With `2L` the change at 100 K is `5.3e-28`. The driver judged `ε_trunc` on the largest change of any truncation control, and that result is kept.
- `mono_hold=0` at 0 K on every rung, using the ladder rule on this run's temperatures. The ladder's own `mono_exception_open` rows are not affected.

### 4.3 Secondary check, diagnostic only

`fd_only_unresolved` at 2 K on step `h`, with a spread of `1.9e-04`. Every other set is `fd_only_shift_stable`. Under v5 §5 neither label can support `T_min`.

---

## 5. Disposition

| Gate | Electrons, 150 and 100 K | `ion_fe` |
|------|--------------------------|----------|
| v5 trend gate | Passes on all rungs | Fails at 100 K on all rungs, and at 30 and 6 K on Fp64 |
| `shift_stable` at the finest step | Yes | `"n/a"` |
| `tol_abs`, production row | Passes | Fails at 2 K |
| `tol_th`, production row | **Fails** | Fails at 2 K |
| `t0_delta > 0`, node survival | **Fails** | Passes / `"n/a"` |
| `mono_hold`, this run | `1`, because every production value is identical | **`0`** at 0 K |
| Truncation at `h` | Passes | Fails at 100 K on Fp256 |
| Rung agreement, reference, fallback | Pass | Pass |
| **`T_min`** | **`"not_established"`** | **`"not_established"`** |

The largest rung differences are `7.1e-13` for Fp128 against Fp64 and `3.6e-34` for Fp256 against Fp128. The largest reference error is `1.4e-14`. `tol_n` does not apply, because every row uses `γ=1` as `fixed_unity`.

---

## 6. Regression checks

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 37/37 |
| `test_phase1_kk_precision_ladder` | `0` | Log byte-identical to the earlier one, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

---

## 7. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain, re-observed | `63a38b5153e35f3055fe4bd7c3f133009f0f579f` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 8. Fact / Inference / Proposal

**Fact.** The electron trend gate passes in all 12 sequences, with the origin at `h/128`. Every electron production row still fails `tol_th`. The ion trend gate fails in 5 of 12 sequences. No species passes every gate.

**Inference.**

- The electron origin rule works as intended on this sample. It does not help the production step, which still misses the thermal layer.
- The Fp64 ion failures look like accumulated rounding above the `64·ε` floor. The same sums on Fp128 and Fp256 do not show changes of that size.
- The 100 K failure on Fp128 and Fp256 is probably the tail cut off at `L`. Its changes, about `1e-28`, are comparable to the `5.3e-28` change seen with `2L`. This was not tested separately.
- In both cases the values agree with the reference far inside `tol_abs`. They still count as failures.

**Proposal.** Do not raise the floor to fit this output; v3 §3.1 rules that out. If the ion trend gate is to be usable, decide by separate directive how to treat changes below a truncation or rounding level that is measured independently. Any such rule would apply to a later run only. The electron floor needs a different production step or a hotter range, and neither is proposed as a kernel change here.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established for any species.
- `trend_gate=passes` settles the trend only. It is not an accuracy result for the production step.
- Is not Stage 2, and does not re-score Stage 1 or any earlier run.
- Does not lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
