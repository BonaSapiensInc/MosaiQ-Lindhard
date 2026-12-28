# GCC 16.2.0 Phase 1 contraction switch and ladder log baselines

**Status:** `Q_MU_GCC16_PHASE1_CONTRACT_OFF_BASELINE_NOTE`. Records an opt-in GNU build switch and separates the ladder log baselines by toolchain. `claim: plausibility_only`.<br>
**Parents:** [`README.md`](README.md) · [`legacy_audit_grid_freeze_note.md`](legacy_audit_grid_freeze_note.md) · [`ladder_log_out_of_repo_erratum_note.md`](ladder_log_out_of_repo_erratum_note.md) · [`docs/usage.md`](../../../usage.md)<br>
**Authored:** 2026-12-28<br>
**Baseline HEAD (parent / pre-commit):** `257e49ae70ccaf3bd55c34b90d080012770b4b7e`

---

## 1. Build switch

`MOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF` in `simulator/CMakeLists.txt` is `OFF` by default. When it is `ON`, every target of that build tree is compiled with `-ffp-contract=off`.

- Configuration fails unless the compiler is GNU and `MOSAIQ_LINDHARD_BUILD_PHASE1=ON`.
- The flag covers the whole build tree. The `Im χ` drift guard of `Phase1KkShiftGammaAudit` compares `imaginary_lindhard` in `mosaiq_lindhard` with `legacy_fp64_chi` in `mosaiq_lindhard_phase1`, so both libraries need the same contraction rule.
- `-march=native` stays on GNU Release builds. With contraction off, the FMA instructions it makes available are not used to fuse multiply-add pairs.
- Clang builds are unchanged. The switch is off by default and cannot be enabled for them.
- The `std::bit_cast` drift guard in `simulator/tests/phase1/test_phase1_kk_shift_gamma_audit.cpp` is unchanged.

## 2. Ladder log baselines

The ladder log is the stdout of `tests/phase1/test_phase1_kk_precision_ladder`. CTest does not check its hash. Each hash below is compared only with builds of the same toolchain.

| Baseline | Toolchain and flags | sha256 |
|----------|---------------------|--------|
| Reference | Apple clang 21.0.0, libc++, `-O3` | `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |
| GCC observation | GCC 16.2.0, libstdc++, `-O3 -march=native -ffp-contract=off` | `bed8df6efa038d884ccee9771ba673812fa1a227aa24a696eaa1ef623fbf74f2` |

- The Apple clang 21.0.0 hash remains the reference for the Phase 1 gates.
- The GCC hash is an observation for GCC 16.2.0 with libstdc++ on macOS x86_64 (Intel Core i9-9980HK). `-march=native` depends on the host CPU, so other hosts and GCC versions are not covered by this hash.
- GCC 16.2.0 without the switch produces `ba767aa655b7d73b5d34459f42ce90c4efa022b064a29183de05bba0963470cb`. That configuration fails `Phase1KkShiftGammaAudit` and is not a baseline.

## 3. Observed `re` difference

Both logs have 1957 lines, and 15 of them differ. These are the three rungs of five `ion_fe` points at `tau` from about `1.99` to `39.8`.

| Field | Rows | Largest absolute difference |
|-------|------|-----------------------------|
| `re` (Fp64) | 5 | `2.0e-14` |
| `t0_delta` (Fp64) | 5 | `2.0e-14` |
| `t0_delta_128` | 15 | `2.0e-14` |
| `fp_slope_128_256`, `fp_slope_ratio` | 15 | `9.4e-22` |
| `fp_slope_log_ratio` | 15 | `1.16` |

- `im` is identical on every rung. `re` is identical on the Fp128 and Fp256 rungs.
- The `re` difference comes from `std::transform_reduce` in `legacy_sum` (`simulator/src/lindhard/phase1/KkLadderAudit.cpp`). libstdc++ sums in a 4-wide tree, and libc++ sums sequentially. An off-repository diagnostic build that summed sequentially reproduced the reference hash.
- The other fields are derived from the Fp64 `re`. `fp_slope_log_ratio` is the logarithm of a ratio whose denominator is a rounding-level difference.
- `legacy_sum` is left unchanged. This difference is recorded as an observation of the GCC baseline.

## 4. Verification

Off-repository builds, Release, Ninja, macOS x86_64, `MOSAIQ_LINDHARD_BUILD_PHASE1=ON`.

| Build | CTest | Ladder log |
|-------|-------|------------|
| GCC 16.2.0 with `MOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF=ON` and a libstdc++ GTest 1.18.0 | 41/41 | GCC observation hash |
| Apple clang 21.0.0 with the switch at its default `OFF` | 41/41 | Reference hash |

- Under GCC 16.2.0, `Phase1KkShiftGammaAudit` ran all 64 of its checks, including the 60 checks (34 `require` sites) that the earlier failure skipped.
- The Apple clang 21.0.0 CTest output matches the `d7d7c91` run except for the timing lines of `Phase1KkVariableGridRungs`.

## 5. Locks

| Lock | State |
|------|-------|
| `FP256` | `OPT_IN_ALLOWED` |
| `review` | `LIFTED` |
| `allow_promote` | `0` |
| `B_res` | `UNADOPTED` |
| `Q-mu` | `HOLD` |
| `physics_sc_claimed` | `false` |
| `dualres_reads` | `0` |
| MosaiQ-Keldysh | `EXCLUDED` |

This change alters no lock, no evaluator, and no test.

## 6. Lineage of the switch

- The switch and §§1–5 were introduced at `a6916f8e3c75b1b325edc5925c67c1b625409f24` (`feat/gcc16-phase1-contract-off`), a child of `main` `257e49ae70ccaf3bd55c34b90d080012770b4b7e`.
- `f4df9fab32601369b39d7e4d55091b8543a93c9d` (`feat/num-r0-xi-diff-001-impl`) is a separate child of `main` and does not contain the switch. Its GCC gate was run on an isolated export of that commit with the `simulator/CMakeLists.txt` change of `a6916f8` applied as an overlay.
- `feat/num-r0-h1-h3-integration` is a child of `f4df9fa` and carries the same `simulator/CMakeLists.txt` change byte for byte. A GCC 16.2.0 Phase 1 build of this branch needs only `-DMOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF=ON` and a libstdc++ GTest 1.18.0. The overlay is no longer used.
- The integration branch also adds `LindhardXiDiffRegressionTest`, so the Phase 1 suite has 42 targets. The 41 targets recorded in §4 keep their names. See the [StandardRPA baseline procedure](../../vertex_gamma_tracks/standard_rpa_baseline_refix.md).
