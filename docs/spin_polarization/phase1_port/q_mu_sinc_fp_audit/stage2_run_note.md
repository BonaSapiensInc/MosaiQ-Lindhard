# Stage 2 run note

**Status:** `Q_MU_STAGE2_RUN_NOTE`. Records one audit-only Stage 2 run judged under v5, with a fixed-density comparison. **`T_min` stays `"not_established"` for all three species.** No earlier run is re-scored. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) §2–§3 · [`tolerance_draft_v5.md`](tolerance_draft_v5.md) · [`fixed_density_gamma_note.md`](fixed_density_gamma_note.md) · [`high_t_electron_probe_note.md`](high_t_electron_probe_note.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Run HEAD (parent / pre-commit):** `a82460181266790155dc35ae6b63e72b8185b5d1`

---

## 1. Scope and fixed plan

**Stage numbering.** The protocol puts the fixed-density comparison in Stage 3, while the directive for this run asked for it together with Stage 2. The comparison is recorded here as directed. **Stage 3 is not marked as executed.**

All values were fixed in the driver before any `Re χ` was evaluated:

| Item | Value |
|------|-------|
| Sample | `q̄=0.50`, `ω̄=0.30`, `ζ=0.05` |
| `γ` rules | `fixed_unity` (`γ=1`) and `fixed_density` (`γ(T)`), at every temperature |
| Electron temperatures, both species | 2450, 1600, 800 K with `h/f`, `f=1, 16, 64, 256, 1024`; 300, 90 K with `f=1, 64, 256, 1024, 4096` |
| Ion temperatures | 90, 25, 8, 3, 1, 0.5 K with `f=1, 2, 4, 8` |
| Shifts | All seven at each step. Five where `γ≤0` |
| Rungs | Fp64, Fp128, Fp256 |
| Truncation controls | Electrons: `L/2`, `2L`, `20τ`, `80τ`, no cut. Ions: `L/2` and `2L` only. Production step only |
| Ion ladder comparison | 80, 40, 20, 10, 4, 1, 0 K at `h`, unshifted, Fp64 and reference |

**Correction, 2026-12-23.** This table first listed all five truncation controls for every species. The log shows that the three cut controls were run for electrons only. Ion `fd_only` rows have no residual cut, so those controls could not have changed them. No result, gate outcome, or disposition changes.

The sample is the protocol default and the one used in Stage 1. This run is therefore not an independent test of the v5 trend rules.

**0 K baseline.** The committed shift helper uses `γ(T)` in its 0 K baseline too. At fixed density the correct baseline is `γ(0)=1`, so the driver recomputed the thermal shift, its deviation and spread, and `shift_status` against that baseline.

| Provenance | Value |
|------------|-------|
| Command / exit code | `./audit2 stage2` / `0` |
| `audit2.cpp` sha256, recorded before the run and unchanged after it | `fa379fe23552d20c67122173f50c7875dda892c2587555d2eb51b6276a4522f2` |
| `stage2.log` sha256 | `7b3c5d8904c1f160a4dcf56ac8319d52caf670c68ad54f9dd802132e5387541b` |
| Rows / excluded | 3396 / 0. No fallback |

---

## 2. Not run

| Item | Status | Reason |
|------|--------|--------|
| Electrons at 40 K and below | `not_run` | The planned steps do not resolve the thermal layer |
| Electrons above the `τ=0.02` switch, about 2508 K (minority) and 2681 K (majority) | `not_run` | The switch jump is on HOLD |
| Protocol Stages 4–5 | `not_run` | Outside this directive |

---

## 3. Electrons at the production step `h`

Fp64 values at shift 0:

| Species | `T` (K) | Kept nodes | `γ=1`: `E_abs` | `γ=1`: `E_th` | `γ(T)`: `E_abs` | `γ(T)`: `E_th` |
|---------|---------|------------|----------------|---------------|-----------------|----------------|
| majority | 2450 | 4 | `2.03e-04` | 1.000 | `2.03e-04` | 0.566 |
| majority | 1600 | 2 | `8.66e-05` | 1.000 | `8.66e-05` | 0.565 |
| majority | 800 | 0 | `2.16e-05` | 1.000 | `2.16e-05` | 0.565 |
| majority | 300 | 0 | `3.04e-06` | 1.000 | `3.04e-06` | 0.565 |
| majority | 90 | 0 | `2.74e-07` | 1.000 | `2.74e-07` | 0.565 |
| minority | 2450 | 4 | `2.32e-04` | 1.000 | `2.33e-04` | 0.566 |
| minority | 1600 | 2 | `9.90e-05` | 1.000 | `9.90e-05` | 0.565 |
| minority | 800 | 0 | `2.47e-05` | 1.000 | `2.47e-05` | 0.565 |
| minority | 300 | 0 | `3.48e-06` | 1.000 | `3.48e-06` | 0.565 |
| minority | 90 | 0 | `3.13e-07` | 1.000 | `3.13e-07` | 0.565 |

| Gate | Result, the same on all rungs |
|------|-------------------------------|
| `tol_th`, relative | **Fails** in every case, so the AND rule fails in every case |
| `tol_th`, absolute | Passes at 300 and 90 K only |
| `tol_abs` | Passes at 90 K only. The whole thermal shift is already below the limit there |
| `shift_status` at `h` | `layer_missed` in every case |
| `t0_delta > 0` | At `γ=1`, passes at 2450 and 1600 K and fails at 800 K and below. At `γ(T)`, passes everywhere |
| v5 trend gate on refined steps | Passes in every sequence. The finest step is always `shift_stable` |
| `tol_ref`, `tol_rung`, truncation | Pass |
| `tol_n` / `gamma_unity_status` at `γ(T)` | `1` / `distinct` in every case |

`residual_nodes_near_edge` at `h` is 0 in every case.

---

## 4. Ions at the production step `h`

All rows are `fd_only`, so `shift_status="n/a"`. The secondary check is diagnostic only. Fp64 values:

| `T` (K) | Rule | `γ` | `E_abs` | `E_th` | `tol_abs` | `tol_th` | Secondary check at `h` |
|---------|------|-----|---------|--------|-----------|----------|------------------------|
| 90 | `γ=1` | 1 | `1.8e-15` | `6.5e-16` | passes | passes | `fd_only_shift_stable` |
| 25 | `γ=1` | 1 | `2.4e-15` | `2.0e-15` | passes | passes | `fd_only_shift_stable` |
| 8 | `γ=1` | 1 | `1.6e-09` | `4.9e-09` | passes | passes | `fd_only_shift_stable` |
| 3 | `γ=1` | 1 | `1.9e-06` | `5.7e-04` | **fails** | passes | `fd_only_unresolved` |
| 1 | `γ=1` | 1 | `5.8e-05` | `7.0e-04` | **fails** | **fails** | `fd_only_unresolved` |
| 0.5 | `γ=1` | 1 | `4.5e-03` | `1.0e-01` | **fails** | **fails** | `fd_only_unresolved` |
| 90 | `γ(T)` | −268.2 | `5.6e-17` | `0` | passes | passes | `fd_only_shift_stable` |
| 25 | `γ(T)` | −50.53 | `1.2e-16` | `1.3e-16` | passes | passes | `fd_only_shift_stable` |
| 8 | `γ(T)` | −9.255 | `7.2e-14` | `9.8e-14` | passes | passes | `fd_only_shift_stable` |
| 3 | `γ(T)` | −1.107 | `1.8e-07` | `3.3e-07` | passes | passes | `fd_only_shift_stable` |
| 1 | `γ(T)` | 0.7455 | `5.1e-04` | `2.3e-03` | **fails** | **fails** | `fd_only_unresolved` |
| 0.5 | `γ(T)` | 0.9432 | `5.3e-03` | `6.7e-02` | **fails** | **fails** | `fd_only_unresolved` |

- `t0_delta`, `tol_ref`, `tol_rung`, and truncation pass in every row. `tol_n` passes in every `γ(T)` row.
- The v5 trend gate passes in every ion sequence except 90 K, `γ=1`, Fp64, which is `trend_not_passed`. Its changes grow from `3.9e-14` to `7.3e-14`. The same case passes on Fp128 and Fp256.
- Every row with `γ≤0` carries `gamma_nonpositive_audit=1` and is non-promoting. None feeds production `G`.
- The fixed-density rows at 90, 25, 8, and 3 K pass every numerical gate listed here. **They do not give a floor.** v5 does not accept `fd_only` rows as a `T_min` basis, and these rows also have `γ≤0`.

---

## 5. Ion reversal: `γ=1` against fixed density

`Re χ` at `h` on Fp64, with the reference beside it:

| `T` (K) | `γ=1`, production | `γ=1`, reference | `γ(T)`, production | `γ(T)`, reference |
|---------|-------------------|------------------|--------------------|-------------------|
| 8 | −1.204990 | −1.204990 | −0.153778 | −0.153778 |
| 4 (ladder) | −0.952452 | −0.952451 | −0.278735 | −0.278735 |
| 3 | −0.884671 | −0.884669 | −0.347854 | −0.347854 |
| 1 (ladder) | −0.798470 | −0.798413 | −0.657324 | −0.656811 |
| 0.5 | −0.843026 | −0.838570 | −0.807632 | −0.802315 |
| 0 (ladder) | −0.881404 | −0.881404 | −0.881404 | −0.881404 |

| Rule | Production | Reference |
|------|------------|-----------|
| `γ=1` | Reverses below 1 K. `mono_hold=0` | Reverses below 1 K. `mono_hold=0` |
| `fixed_density` | Monotone down to 0 K. `mono_hold=1` | Monotone down to 0 K. `mono_hold=1` |

The sequence and ladder temperatures give the same answer. Production and reference agree in direction under both rules. At 1 K the gap to 0 K is `8.3e-02` at `γ=1` and `2.2e-01` at fixed density. The largest shifted error there is `5.6e-03`, so the direction does not depend on the quadrature error.

**Reading, from the protocol §3 table:** the reversal is absent at fixed density, so at this sample the recorded reversal comes from holding `γ=1`. **`mono_hold=0` and `mono_exception_open` stay as they are.**

---

## 6. Disposition

| Species | Main reason | `T_min` |
|---------|-------------|---------|
| `electron_majority` | `tol_th` fails at every temperature under both rules | **`"not_established"`** |
| `electron_minority` | `tol_th` fails at every temperature under both rules | **`"not_established"`** |
| `ion_fe` | Every nonzero row is `fd_only`. `tol_abs` fails from 3 K down at `γ=1`, and `mono_hold=0` | **`"not_established"`** |

---

## 7. Regression checks

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 37/37 |
| `test_phase1_kk_precision_ladder` | `0` | Log byte-identical to the earlier one, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

---

## 8. Guards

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

## 9. Fact / Inference / Proposal

**Fact.** No species passes every v5 gate. For electrons the production step misses the thermal shift at `γ=1` and still misses about 57% of it at fixed density. For ions the 1 K → 0 K reversal is present at `γ=1` and absent at fixed density, in both production and the reference.

**Inference.** At fixed density the production step picks up the electron change caused by the moving `γ`, but not the thermal smearing. The absolute error is nearly the same under both rules, which fits this reading. The larger shift at fixed density is why `E_th` drops to 0.57 and `t0_delta` passes, so neither is a sign of better quadrature. For ions, `γ=1` lets the density change with temperature, which is the likely source of the reversal.

**Proposal.** These need separate directives:

- Decide whether this comparison is enough to close protocol Stage 3, or whether the ladder temperatures also need shifts and all three rungs.
- Decide whether an accuracy rule for ion `fd_only` rows is wanted. Without one, `ion_fe` cannot get a floor.
- Settle how to judge ion trend changes near the rounding level. The 90 K Fp64 failure is another example.

---

## 10. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established. Passing rows with `fd_only` or `γ≤0` are not a floor.
- The reversal reading holds for one ideal-gas sample. It is not an interacting result.
- Does not mark Stage 3 as executed, or change the `mono_hold=0` or `mono_exception_open` rows.
- Does not lift Q-μ HOLD or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
