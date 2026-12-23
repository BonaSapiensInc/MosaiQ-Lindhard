# Phase 1 port — Q-μ `80→0 K` audit run report

**Status:** `Q_MU_80_TO_0K_AUDIT_RUN_REPORT`. The existing ladder runner was executed and exited `0`. Contract conformance is **partial** (§5). `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD as a full ladder. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`q_mu_80_to_0k_audit_contract_spec.md`](q_mu_80_to_0k_audit_contract_spec.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md) · [`kk_precision_ladder.md`](kk_precision_ladder.md) · [`open_questions.md`](open_questions.md) · [`governance_lock.md`](governance_lock.md)  
**Track:** `Q-μ`  
**Run date:** 2026-12-23  
**Audit HEAD (parent of the recording commit):** `80f510f60fcd5ed0525caba4b20297b4a93e0947`

---

## 0. Outcome

| Item | Result |
|------|--------|
| Audit executed | Yes. Existing runner only, on its built-in default sample |
| Runner exit status | `0` |
| Rows | 63 of 63 expected (3 species × 7 temperatures × 3 rungs). None missing, duplicated, or filled in |
| Contract §3 stops | None observed. Several are not observable from runner output (§6) |
| Contract §2 conformance | Partial. `rung_request` and `PRECISION_HOLD` are not logged, and the pre-block is a logged flag rather than a runtime gate (§5) |
| Row-level exceptions | `mono_hold=0` on the three `ion_fe` 0 K rows. The runner does not assert this field |
| Electron thermal content | None at this sample. `t0_delta=0` on all 42 electron rows (§4) |
| Q-μ full ladder | HOLD. Not lifted by this report |

---

## 1. Execution

| Step | Command (repository-relative; `<build>` is a temporary directory outside the repository) | Exit |
|------|------|------|
| Configure | `cmake -S simulator -B <build> -DMOSAIQ_LINDHARD_BUILD_PHASE1=ON -DCMAKE_BUILD_TYPE=Release` | `0` |
| Build | `cmake --build <build> --target test_phase1_kk_precision_ladder -j 8` | `0` |
| CTest | `ctest --test-dir <build> -R '^Phase1KkPrecisionLadder$' -V --no-tests=error` | `0`, 1/1 passed, 2.21 s |
| Direct run | `test_phase1_kk_precision_ladder` | `0`, 1456 `pass` lines, 0 `FAIL` lines, empty stderr |

`Phase1KkPrecisionLadder` is the only ladder runner found in the repository. It ran twice, once through CTest and once directly, and the 63 parsed rows were identical. No other CTest was run. `BUILD_PHASE1=ON` was a command-line override for the temporary build; the repository default stays `OFF`.

Toolchain: Apple clang 21.0.0, `x86_64`. Direct-run log sha256: `e5e3a0b1fecd92d228ec19252b2bcaad5f5d00dfd72b25f6d75c4ae3d8be5d15`. The raw log is not committed.

Every row carries `git_lindhard=f17b350ea93f316396ec59a94d43247da676a582`. That is a default argument compiled into the runner, not the audited HEAD.

---

## 2. Anchors and guards

| Item | Value |
|------|-------|
| Branch | `feat/lindhard-phase1-port` |
| Audit HEAD | `80f510f60fcd5ed0525caba4b20297b4a93e0947` |
| Parent of audit HEAD | `8fc4c474fcd269d8e54fb09f6efa790ea9ecb233` |
| Base anchor | `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Prior lock observation of Keldysh HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Keldysh HEAD, re-observed | `5861f7e713d7f07bd645f721f92862c835d413e7` |
| Keldysh dirty porcelain, re-observed | **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only; not ingested, written, reverted, or cleaned |
| Dual-Res sha256, re-checked | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime, re-checked | `0o444`, `2026-11-18 23:03:58 KST` |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0`. Dual-Res was hashed and stat-checked only |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |
| Production `ion_mass_ratio` | `1836.15267343`. Separate from Fe mass `55.845 × 1836.15267343` |
| Public bridge / `evaluate_lindhard` | `CausalPrimitives.hpp` and the four-argument signature unchanged |

---

## 3. Rung table

Sample: `q̄=0.50`, `ω̄=0.30`, `γ=1`, `ζ=0.05`. Values are as printed by the runner (seven significant digits), so rungs that differ below that precision print alike. `Δ128` is `|Re χ(Fp128) − Re χ(Fp64)|` and `Δ256` is `|Re χ(Fp256) − Re χ(Fp128)|`; both are per-temperature values repeated on each rung row. `t0_delta` is `|Re χ(T) − Re χ(0)|` on the same rung.

| Species | `T` (K) | Rung | `τ` | `path_tag` | `Re χ` | `Im χ` | `t0_delta` | `Δ128` | `Δ256` | `mono_hold` | `ulp_downcast` | `fallback_flag` |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `electron_majority` | 80 | Fp64 | `5.967536e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_majority` | 80 | Fp128 | `5.967536e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 80 | Fp256 | `5.967536e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 40 | Fp64 | `2.983768e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_majority` | 40 | Fp128 | `2.983768e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 40 | Fp256 | `2.983768e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 20 | Fp64 | `1.491884e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_majority` | 20 | Fp128 | `1.491884e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 20 | Fp256 | `1.491884e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 10 | Fp64 | `7.459420e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_majority` | 10 | Fp128 | `7.459420e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 10 | Fp256 | `7.459420e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 4 | Fp64 | `2.983768e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_majority` | 4 | Fp128 | `2.983768e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 4 | Fp256 | `2.983768e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 1 | Fp64 | `7.459420e-06` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_majority` | 1 | Fp128 | `7.459420e-06` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 1 | Fp256 | `7.459420e-06` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 0 | Fp64 | `0.000000e+00` | `pole_only` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_majority` | 0 | Fp128 | `0.000000e+00` | `pole_only` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_majority` | 0 | Fp256 | `0.000000e+00` | `pole_only` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 80 | Fp64 | `6.379288e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_minority` | 80 | Fp128 | `6.379288e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 80 | Fp256 | `6.379288e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 40 | Fp64 | `3.189644e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_minority` | 40 | Fp128 | `3.189644e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 40 | Fp256 | `3.189644e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 20 | Fp64 | `1.594822e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_minority` | 20 | Fp128 | `1.594822e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 20 | Fp256 | `1.594822e-04` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 10 | Fp64 | `7.974110e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_minority` | 10 | Fp128 | `7.974110e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 10 | Fp256 | `7.974110e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 4 | Fp64 | `3.189644e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_minority` | 4 | Fp128 | `3.189644e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 4 | Fp256 | `3.189644e-05` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 1 | Fp64 | `7.974110e-06` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_minority` | 1 | Fp128 | `7.974110e-06` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 1 | Fp256 | `7.974110e-06` | `mixed` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 0 | Fp64 | `0.000000e+00` | `pole_only` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `0` | `0` |
| `electron_minority` | 0 | Fp128 | `0.000000e+00` | `pole_only` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `electron_minority` | 0 | Fp256 | `0.000000e+00` | `pole_only` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `1` | `1` | `0` |
| `ion_fe` | 80 | Fp64 | `3.982242e+01` | `fd_only` | `-3.424593e+00` | `-9.525063e-01` | `2.543188e+00` | `2.943174e-14` | `9.542345e-36` | `1` | `0` | `0` |
| `ion_fe` | 80 | Fp128 | `3.982242e+01` | `fd_only` | `-3.424593e+00` | `-9.525063e-01` | `2.543188e+00` | `2.943174e-14` | `9.542345e-36` | `1` | `1` | `0` |
| `ion_fe` | 80 | Fp256 | `3.982242e+01` | `fd_only` | `-3.424593e+00` | `-9.525063e-01` | `2.543188e+00` | `2.943174e-14` | `9.542345e-36` | `1` | `1` | `0` |
| `ion_fe` | 40 | Fp64 | `1.991121e+01` | `fd_only` | `-2.451199e+00` | `-9.625325e-01` | `1.569795e+00` | `3.631653e-15` | `2.969212e-36` | `1` | `0` | `0` |
| `ion_fe` | 40 | Fp128 | `1.991121e+01` | `fd_only` | `-2.451199e+00` | `-9.625325e-01` | `1.569795e+00` | `3.631653e-15` | `2.969212e-36` | `1` | `1` | `0` |
| `ion_fe` | 40 | Fp256 | `1.991121e+01` | `fd_only` | `-2.451199e+00` | `-9.625325e-01` | `1.569795e+00` | `3.631653e-15` | `2.969212e-36` | `1` | `1` | `0` |
| `ion_fe` | 20 | Fp64 | `9.955606e+00` | `fd_only` | `-1.775556e+00` | `-9.825684e-01` | `8.941518e-01` | `2.145931e-15` | `1.566293e-36` | `1` | `0` | `0` |
| `ion_fe` | 20 | Fp128 | `9.955606e+00` | `fd_only` | `-1.775556e+00` | `-9.825684e-01` | `8.941518e-01` | `2.145931e-15` | `1.566293e-36` | `1` | `1` | `0` |
| `ion_fe` | 20 | Fp256 | `9.955606e+00` | `fd_only` | `-1.775556e+00` | `-9.825684e-01` | `8.941518e-01` | `2.145931e-15` | `1.566293e-36` | `1` | `1` | `0` |
| `ion_fe` | 10 | Fp64 | `4.977803e+00` | `fd_only` | `-1.316330e+00` | `-1.022510e+00` | `4.349253e-01` | `1.223933e-15` | `7.984039e-37` | `1` | `0` | `0` |
| `ion_fe` | 10 | Fp128 | `4.977803e+00` | `fd_only` | `-1.316330e+00` | `-1.022510e+00` | `4.349253e-01` | `1.223933e-15` | `7.984039e-37` | `1` | `1` | `0` |
| `ion_fe` | 10 | Fp256 | `4.977803e+00` | `fd_only` | `-1.316330e+00` | `-1.022510e+00` | `4.349253e-01` | `1.223933e-15` | `7.984039e-37` | `1` | `1` | `0` |
| `ion_fe` | 4 | Fp64 | `1.991121e+00` | `fd_only` | `-9.524516e-01` | `-1.139992e+00` | `7.104729e-02` | `1.066854e-15` | `9.228332e-37` | `1` | `0` | `0` |
| `ion_fe` | 4 | Fp128 | `1.991121e+00` | `fd_only` | `-9.524516e-01` | `-1.139992e+00` | `7.104729e-02` | `1.066854e-15` | `9.228332e-37` | `1` | `1` | `0` |
| `ion_fe` | 4 | Fp256 | `1.991121e+00` | `fd_only` | `-9.524516e-01` | `-1.139992e+00` | `7.104729e-02` | `1.066854e-15` | `9.228332e-37` | `1` | `1` | `0` |
| `ion_fe` | 1 | Fp64 | `4.977803e-01` | `fd_only` | `-7.984704e-01` | `-1.591859e+00` | `8.293394e-02` | `1.938186e-16` | `6.233624e-37` | `1` | `0` | `0` |
| `ion_fe` | 1 | Fp128 | `4.977803e-01` | `fd_only` | `-7.984704e-01` | `-1.591859e+00` | `8.293394e-02` | `1.938186e-16` | `6.233624e-37` | `1` | `1` | `0` |
| `ion_fe` | 1 | Fp256 | `4.977803e-01` | `fd_only` | `-7.984704e-01` | `-1.591859e+00` | `8.293394e-02` | `1.938186e-16` | `6.233624e-37` | `1` | `1` | `0` |
| `ion_fe` | 0 | Fp64 | `0.000000e+00` | `pole_only` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `0` | `0` | `0` |
| `ion_fe` | 0 | Fp128 | `0.000000e+00` | `pole_only` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `0` | `1` | `0` |
| `ion_fe` | 0 | Fp256 | `0.000000e+00` | `pole_only` | `-8.814043e-01` | `-1.884956e+00` | `0.000000e+00` | `3.185129e-17` | `5.966500e-38` | `0` | `1` | `0` |

On all 63 rows: `fallback_flag=0`, `overflow=0`, `underflow=0`, `allow_promote=0`, `physics_sc_claimed=0`, `lindhard_jellium_dual_used=0`, `omega_near_mu_blocked=0`, `sign_hold=1`. `sign_hold` is computed once from the static Fp64 value and copied to the other rungs, so it is not an independent Fp128 / Fp256 check.

### 3.1 Precision metadata

| Field | Fp64 | binary128 / Fp128 | binary256 / Fp256 |
|-------|------|-------------------|-------------------|
| Role | Production default | Explicit audit rung | Explicit audit rung |
| Rows | 21 | 21 | 21 |
| `rung_request` | Not emitted | Not emitted | Not emitted |
| `path_tag` | On each row | On each row | On each row |
| `fallback_flag=1` rows | 0 | 0 | 0 |
| `ulp_downcast=1` rows | 0 | 21 | 21 |
| `PRECISION_HOLD` | Not emitted | Not emitted | Not emitted |

The runner evaluates all three rungs unconditionally, so the higher rungs are not a rerun after an Fp64 failure. In the source, the ladder's internal hold flag is raised only by `fallback_flag`, `overflow`, or `underflow`. All three are `0` on every row, so no hold trigger appears, but the runner neither prints nor asserts that flag. Separate runner checks passed for rejecting auto-promotion and for refusing to feed a synthetic `fallback_flag` value into `G`.

---

## 4. Findings in the rows

1. **`ion_fe` is not monotone down to 0 K.** `mono_hold=0` on all three rungs at 0 K. `Re χ` rises from `-3.424593` at 80 K to `-7.984704e-01` at 1 K, then falls to `-8.814043e-01` at 0 K. `t0_delta` is larger at 1 K (`8.293394e-02`) than at 4 K (`7.104729e-02`). The runner logs `mono_hold` without asserting it, so its exit `0` does not cover this. The path tag also changes from `fd_only` to `pole_only` at this step. The run does not establish whether the cause is physical or numerical.
2. **The electron rows carry no thermal response.** `t0_delta` is exactly `0` at every temperature and rung. In the source, the finite-T residual is set to zero when `|γ−(kh)²| > 40τ`. The largest electron cutoff is `40τ ≈ 0.0255` (minority, 80 K), while the closest quadrature node is about `0.313` away. Every residual term is therefore cut, and the `mixed` rows reduce to the `T=0` expression.
3. **Majority and minority `χ` rows coincide.** Both are evaluated at the same reduced `q̄`, `ω̄`, `γ`, and neither has a surviving thermal term. They are not two independent tests of the kernel.
4. **`residual_cut_hits=0` is not informative.** The cut count is held in a local variable and is never copied to the log row, so the logged zero does not mean that no cut occurred.

The run reproduces the `τ`, path-tag, `Δ128`, and `Δ256` values in [`q_mu_preblock_record.md`](q_mu_preblock_record.md) to printed precision. That is a reproducibility check, not independent evidence.

---

## 5. Contract §2 conformance

| Contract item | Observed | Conformance |
|---------------|----------|-------------|
| `q_zero_reject_first=true` | The ladder throws on `q̄ ≤ 0` before any kernel evaluation. The `q=0` check passed | Met |
| `q_floor=1.0e-4` | Constant is asserted and logged. No runtime branch applies it, so `0 < q̄ < 1.0e-4` would not be rejected or floored | Partial. Not exercised at `q̄=0.50` |
| `omega_near_mu_delta=0.05` | Logged as `delta_mu`. The predicate is computed after `χ` and does not stop evaluation. `q_mu_eval_preblock=1` is a fixed value | Partial. No effect here: the sample is outside the window (`min|ξ²−γ|=0.6975`) |
| Edge probe `q̄=ω̄=1` | Predicate returns blocked, and it is the only counted block. `χ` is not evaluated there | Met as a predicate check |
| Ladder order | All seven temperatures for all three species. `T=0` is also evaluated first as the reference | Met |
| Fp64 production default | Held | Met |
| Rung metadata logged separately | `rung`, `path_tag`, `fallback_flag` logged. `rung_request` and `PRECISION_HOLD` missing | Not met |
| Q-μ5 overlap log | `q_mu_overlap_logged=0` on all rows. Species keep their own `E_F` | Met |
| `freq_window_tag` | Not emitted. The runner has no `electron_migdal` or `ion_phonon_dual_omega` path, so nothing was mixed | Not exercised |
| Mass separation | Ion rows use `1.025399e+05`. The production mass check `1836.15267343` passed | Met |

Closing the unmet and partial items needs changes to the runner or a new directive. This report does not make them.

---

## 6. Contract §3 stop review

| Stop | Basis | Triggered |
|------|-------|-----------|
| `allow_promote != 0` | Logged on every row | No |
| `physics_sc_claimed != false` | Logged on every row | No |
| `dualres_reads != 0` | Runner check passed, but the value is a fixed `0` in source. The runner opens no files | No |
| `lindhard_jellium_dual_used != 0` | Logged on every row | No |
| `residuals_merged != false` | Not emitted. Residuals are kept separate in §7 | No, by document review |
| `"n/a"` coerced to `0` | Not emitted by the runner. Strings are preserved in §7 | No, by document review |
| Frequency windows mixed | No such window is evaluated | No |
| Mass sources mixed | Ion and production checks passed | No |
| Input order | `q=0` rejected first | No. The §5 gaps remain |
| Q-μ5 collapsed | Species-local windows | No |
| Auto-promote, or fallback fed into `G` | Runner checks passed | No |
| Stage 0 edge repair or `δ_μ` widening | No source edit. `δ_μ=0.05` | No |
| Neighboring gates closed or HOLD lifted | None declared here | No |
| Keldysh writes or Dual-Res payload read | Re-observation in §2 | No |
| Production surface changed | No `src/`, `tests/`, or CMake edit | No |

"No" means that no trigger was observed on the stated basis. It is not a pass and not a Q-μ close.

---

## 7. Unmerged residual holdings

| Label | `r_mix_G` | `r_mix_D` | `r_schur` | `r_parquet_axb` |
|-------|-----------|-----------|-----------|-----------------|
| `HEDIN_SK_BASELINE` (α=0.35), earlier record | `1.544911e-01` | `3.301112e-01` | `"n/a"` | Not listed in the contract |
| `SMOKE_OUTER_PARQUET` (α=1.0), earlier record | `"n/a"` | Not listed in the contract | `0` | `5.5511151231257827e-17` |
| This run, in-grid | `"n/a"` | `"n/a"` | `"n/a"` | `"n/a"` |

The first two rows are carried over and were not re-measured. The ladder runner computes no Hedin or Parquet residual. `"n/a"` is a string and not numeric `0`. `Δ128` and `Δ256` are rung differences, not residuals of either label.

---

## 8. Non-equivalence and document checks

- The pre-block, the earlier `T=0` numeric run, S6 CTest, prior Q-μ reviews, the M4 freeze, the contract, the Q-N1 / Q-WT1 / Q-EP1 scope notes, and the CS-RG schema names are not the `80→0` K audit.
- This run is one `(q̄, ω̄)` sample. It is not a full-ladder physics pass and not a sweep over `q̄` or `ω̄`.
- Two-fermion jellium is not Dual-Res. No Dual-Res equivalence is claimed.
- Q-μ5 overlap logging is not dual-ω and does not close Q-EP1.
- Unpublished-material leak check: no hits in a keyword search over this report and the README change. A keyword search cannot exclude paraphrase.

---

## 9. Fact / Inference / Proposal

**Fact.** `Phase1KkPrecisionLadder` ran at `80f510f60fcd5ed0525caba4b20297b4a93e0947` and exited `0` with 63 rows. No §3 stop was observed. No row has `fallback_flag=1`. `mono_hold=0` on the three `ion_fe` 0 K rows. `t0_delta=0` on all electron rows. `rung_request`, `PRECISION_HOLD`, and `freq_window_tag` are not emitted. Keldysh dirty porcelain was **46** against the prior lock observation **49**, and the Dual-Res seal was unchanged.

**Inference.** The small `Δ128` and `Δ256` values support arithmetic consistency of one discretized formula across rungs at this sample. All rungs share the same quadrature step, node count, and cutoff, so they do not bound discretization or cutoff error. The electron rows test the `T=0` expression rather than low-T thermal behavior. The run therefore does not support lifting Q-μ HOLD.

**Proposal.** Keep Q-μ on HOLD. Under a separate directive that permits source and test edits: log `rung_request` and `PRECISION_HOLD`; make `q_floor` and the pre-block act before evaluation; propagate `residual_cut_hits`; decide how `mono_hold=0` should be handled; study the ion 1 K to 0 K step with varied quadrature; and add samples where the electron thermal term survives.

---

## 10. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Runner exit `0` is not full contract conformance and does not lift Q-μ HOLD.
- Does not close Q-N1, Q-WT1, or Q-EP1, and does not lift T2, AUTH-K3, or T3.
- Does not raise `physics_sc_claimed` or change `allow_promote=0`.
- Does not promote binary128 / binary256 into production.
- Does not merge residuals or treat `"n/a"` as numeric `0`.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `src/`, `tests/`, CMake, `open_questions.md`, or `governance_lock.md`.
- Does not push this branch.
