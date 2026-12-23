# High-temperature electron stress probe

**Status:** `Q_MU_HIGH_T_ELECTRON_PROBE_NOTE`. Records one audit-only probe of the production grid, judged under v5. **`T_min` stays `"not_established"` for both electron species.** This is not a protocol stage. No earlier run is re-scored. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`tolerance_draft_v5.md`](tolerance_draft_v5.md) · [`v5_trend_gate_run_note.md`](v5_trend_gate_run_note.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Run HEAD (parent / pre-commit):** `c6d2698e1d2468a3f83e2eb50a97c90cc231af9c`

---

## 1. Question and fixed plan

Protocol §2 puts the lowest temperature with any kept residual node at about 1048 K for the majority and 981 K for the minority. **Once nodes survive, does the production grid return the thermal shift?**

All values were fixed in the driver before any `Re χ` was evaluated:

| Item | Value |
|------|-------|
| Sample | `q̄=0.60`, `ω̄=0.40`, `γ=1` (`fixed_unity`), `ζ=0.05` |
| Temperatures | 500, 1000, 1500, 2400 K. All are below the `τ=0.02` switch |
| Steps `h/f` | `f = 1, 16, 64, 256, 1024`, with all seven shifts at each |
| Rungs | Fp64, Fp128, Fp256 |
| Truncation controls | `L/2`, `2L`, `20τ`, `80τ`, no cut. Production step only |

The directive also asked for one reference check. It is read here as a check of the reference itself: the reference was recomputed with 1, 3, and 6 subdivisions per panel at every temperature.

| Provenance | Value |
|------------|-------|
| Command / exit code | `./audit2 probe` / `0` |
| `audit2.cpp` sha256, recorded before the run and unchanged after it | `fa379fe23552d20c67122173f50c7875dda892c2587555d2eb51b6276a4522f2` |
| `probe.log` sha256 | `647a1ec76aa1666106017fcf5b759f4f58e18ae24c781acc8352f9c1c14e9905` |
| Toolchain | Apple clang 21.0.0, x86_64 target, macOS 26.7.3 |
| Rows / excluded | 960 / 0. No fallback |

---

## 2. Production step `h`

Fp64 values at shift 0. "Kept nodes" counts both edges inside `40τ`. `residual_nodes_near_edge` counts nodes inside `4τ`:

| Species | `T` (K) | `τ` | Kept nodes | `residual_nodes_near_edge` | Production shift | Reference shift | `E_abs` |
|---------|---------|-----|------------|----------------------------|------------------|-----------------|---------|
| majority | 500 | `3.730e-03` | 0 | 0 | `0` | `9.766e-06` | `9.766e-06` |
| majority | 1000 | `7.459e-03` | 0 | 0 | `0` | `3.908e-05` | `3.908e-05` |
| majority | 1500 | `1.119e-02` | 2 | 0 | `5.7e-15` | `8.798e-05` | `8.798e-05` |
| majority | 2400 | `1.790e-02` | 4 | 0 | `3.2e-10` | `2.257e-04` | `2.257e-04` |
| minority | 500 | `3.987e-03` | 0 | 0 | `0` | `1.116e-05` | `1.116e-05` |
| minority | 1000 | `7.974e-03` | 2 | 0 | `0` | `4.466e-05` | `4.466e-05` |
| minority | 1500 | `1.196e-02` | 2 | 0 | `3.7e-14` | `1.006e-04` | `1.006e-04` |
| minority | 2400 | `1.914e-02` | 4 | 0 | `1.1e-09` | `2.580e-04` | `2.580e-04` |

| Gate | Result |
|------|--------|
| `shift_status` at `h` | `layer_missed` in every case |
| `tol_abs` | **Fails** in every case |
| `tol_th`, relative | **Fails** in every case. `E_th` is 1 to within `5e-6` |
| `tol_th`, absolute | **Fails**, except majority at 500 K. The AND rule still fails there |
| `t0_delta > 0` | See below |

`t0_delta > 0` holds at 1500 and 2400 K on every rung, and fails at 500 K. At 1000 K it fails for the majority. For the minority at 1000 K it depends on the rung: the shift is `0` on Fp64 and `5.1e-20` on Fp128 and Fp256, below what Fp64 can resolve. That temperature fails.

---

## 3. Refined steps

The status is the same on all three rungs:

| Step | 500 K | 1000 K | 1500 K | 2400 K |
|------|-------|--------|--------|--------|
| `h` | `layer_missed` | `layer_missed` | `layer_missed` | `layer_missed` |
| `h/16` | `layer_missed` | `alignment_sensitive` | `alignment_sensitive` | `alignment_sensitive` |
| `h/64` | `alignment_sensitive` | `alignment_sensitive` | `alignment_sensitive` | `alignment_sensitive` |
| `h/256` | `alignment_sensitive` | `shift_stable` | `shift_stable` | `shift_stable` |
| `h/1024` | `shift_stable` | `shift_stable` | `shift_stable` | `shift_stable` |

- The v5 trend gate passes in all 24 sequences. The origin is `h/64` at 500 K and `h/16` elsewhere.
- At `h/1024` the unshifted `E_abs` is `1.0e-08` and the worst shifted deviation is `2.5e-08`, at every temperature.
- Truncation, rung agreement, and `tol_ref` pass everywhere. The largest Fp128 against Fp64 difference is `1.7e-16`.
- Between 1, 3, and 6 subdivisions the reference changes by at most `5.0e-15`.

---

## 4. Disposition

| Species | Node survival at `h` | `tol_th` at `h` | `T_min` |
|---------|----------------------|-----------------|---------|
| `electron_majority` | From 1500 K in this grid | **Fails** at every temperature | **`"not_established"`** |
| `electron_minority` | From 1000 K in this grid | **Fails** at every temperature | **`"not_established"`** |

---

## 5. Regression checks

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 37/37 |
| `test_phase1_kk_precision_ladder` | `0` | Log byte-identical to the earlier one, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

---

## 6. Guards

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

## 7. Fact / Inference / Proposal

**Fact.** Residual nodes survive at `h` from 1000 K for the minority and 1500 K for the majority. The production grid still returns almost none of the thermal shift, up to 2400 K. The absolute error grows with temperature and exceeds `tol_abs` at every temperature tested.

**Inference.** The surviving nodes lie far out in the exponential tail, near the `40τ` cut, so their weight is negligible. Raising the temperature does not rescue the production step below the `τ=0.02` switch: the missed shift grows roughly as `T²`, while the nearest node stays about `0.31` from the edge in `|γ−s²|`. An electron floor on the production grid and excised path at `γ=1` therefore looks unlikely, at least for samples like this one.

**Proposal.** Treat the electron production step as the limiting item in later stages. Changing it is a production-kernel decision and needs its own directive.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established. Node survival is not accuracy.
- `shift_stable` and `trend_gate=passes` on refined steps say nothing in favor of the production step.
- Temperatures up to 2400 K are numerical test points. No claim is made about the material at those temperatures.
- Does not execute a protocol stage, lift Q-μ HOLD, resolve `mono_hold=0`, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
