# PolyLog G3 Mellin lineage

**Status:** `Q_MU_POLYLOG_G3_MELLIN_LINEAGE_NOTE`. Documentation only. Separates the three uses of the label G3 and records the evidence behind the off-repository G3 Mellin rerun. `claim: plausibility_only`.<br>
**Parents:** [`README.md`](README.md) · [`polylog_fp256_optin_handoff_note.md`](polylog_fp256_optin_handoff_note.md) · [`polylog_g3_conjugation_inversion_audit_note.md`](polylog_g3_conjugation_inversion_audit_note.md)<br>
**Authored:** 2026-12-28<br>
**Baseline HEAD (parent / pre-commit):** `d7d7c91cfc9b82a74629819255155361f2951326`

---

## 1. Three uses of G3

G3 names a point family at `s=0.058` and `Re z=1.01`. The evaluation path depends on which record uses the label.

| Record | Path | `Im z` | Arithmetic |
|--------|------|--------|------------|
| [`polylog_g3_conjugation_inversion_audit_note.md`](polylog_g3_conjugation_inversion_audit_note.md) | Off-repository `inversion+Lerch`. `U=64` counts Euler–Maclaurin terms and `h` is unused. This is not a Mellin mesh | `±1e-2`, `±1e-3`, `±1e-4` | FP64, software FP128 (113-bit), diagnostic FP256 (237-bit) |
| "G3 MPFR rerun" in [`polylog_fp256_optin_handoff_note.md`](polylog_fp256_optin_handoff_note.md) §3 | Off-repository Mellin contour on a `(U, h)` mesh, with left-tail restoration. No Hurwitz or Lerch terms | `±1e-6` | MPFR 4.2.2 at 256 bits |
| `Fp256G3ConjugacyTest` in `simulator/tests/fp256/test_polylog_fp256.cpp` | `D2_jonquiere` of the FP256 library | `±1e-2`, `±1e-3`, `±1e-4`, `±1e-6` | MPFR at 320 internal bits, rounded to 256 |

- The G3 Mellin rerun checks the Mellin contour and its reproducibility. It does not exercise the FP256 library, and `Fp256G3ConjugacyTest` does not exercise the Mellin contour.
- The landed FP256 evaluator comes from the P3 run and P4 v2. Its core in `simulator/src/fp256/PolylogFp256.cpp` matches `p4_run_v2/src/p3_eval.cpp` (sha256 `9dd9b7f21e6fe80dcb2ba500e3b7a739cd674036894759da54820de6f1661ae9`) apart from linkage, and that source revises `p3_run/src/p3_eval.cpp` (sha256 `3d22888740e3b26d980bf5599e5e0b0d60edd3fa3920570ec141fe744534d8ba`).
- The Mellin residuals are `|Q − Li_hp|` and range from `2.66e-14` (`U=64`, `h0/4`) to `1.71e-12` (`U=40`, `h0`). They are not scored against the C1 bound of the handoff note.
- The Mellin scoring rules were chosen for that off-repository check. They are not a governance threshold or a residual bound.

## 2. Independent real and imaginary compensation

The real and imaginary parts each have their own Neumaier accumulator. Terms are added one at a time in a fixed order, and the compensation term of each part is added to that part's sum at the end.

| Where | Accumulator | Order |
|-------|-------------|-------|
| Off-repository `grid_uh/native_g3_grid_uh_driver.cpp` | `acc_re`, `acc_im` | Half-weighted endpoints, then `k = −N+1 … N−1` |
| Off-repository `mpfr_fp256_runner/mpfr_g3_runner.cpp` | `ar`, `ai`, 256 bits | Half-weighted endpoints, then `k = −N+1 … N−1`. Terms are formed in parallel and accumulated sequentially |
| Off-repository `p3_run/p3_spec_v2.json` | Declared as "independent real/imag Neumaier at 320 bits in sequential order" | Kernel term order |
| `simulator/src/fp256/PolylogFp256.cpp`, `Neu` and `Acc` | `Acc::r`, `Acc::i`, 320 bits | Kernel term order of `D1`–`D4` |

- The convention carries over from the Mellin runner to the FP256 library. The Mellin contour itself does not.
- The FP64 production evaluator in `simulator/src/core/ComplexPolylogarithm.cpp` uses a plain `std::complex<double>` sum.
- The Kahan and Neumaier comparison in §8 of the conjugation audit note is a separate G6 FP64 diagnostic (`s=2.0`, `z=2+0.01i`). Its residuals do not describe either accumulator above.

## 3. Evidence of the G3 Mellin rerun

All paths in this section are relative to the off-repository audit directory `mosaiq_sinc_audit`.

| Item | Record |
|------|--------|
| Checksum file | `SHA256SUMS`, sha256 `ac304e6d632d82741cfb6817f290e674dd59a36351d2454fc042ffcf70e5cddb`, 24/24 OK |
| Log integrity | `log_integrity=PASS` from `manifests/check_integrity.py`, 48 records |
| Repeatability | `rerun_2x=PASS` in `manifests/rerun_manifest.json`, `max_diff=0.0` against a tolerance of `1e-65` |
| Baseline commit | `816e405c1b0210e34c521e952a8aa1e07eb42c99` |
| Input | `inputs/fp256_test_points.json`, sha256 `6354a30674666b39e6cc1f24e048f06b307c523946ca874370bb227c473ef117`, frozen 2026-12-28 09:27:18 KST, 12 points |
| Input plan | `grid_uh/schema.md` and `grid_uh/run_grid_uh.py`, both listed in `manifests/prior_files_before.sha256` |
| Runner | `mpfr_fp256_runner/mpfr_g3_runner.cpp`, sha256 `ea3e5f38cbb323808d7700c29210371a6b34e8a6be13cd53ae2f54a99f204cf6` |
| Oracle | `oracle_120dps/li_hp_120dps.json`, sha256 `9ef44a52a2436e2522be85aa01a619030667302992328f38137b4bb1afdd82e5` |
| Score | `mpfr_fp256_score/score.json`, sha256 `c5556e2d31592415e4f76127c9afbdd88280939b59b82743b352c2831faa3097` |

- **Mesh.** `h0 = 2.44140625e-5` is the returned fine step. The points are `U=40` and `U=48` at `h0` and `h0/2`, and `U=56` and `U=64` at `h0/4`, each on both half-planes.
- **120-dps oracle.** mpmath 1.3.0 `polylog` at 120 digits, checked against 150 digits. It was written at 09:25:54 KST, before the inputs were frozen, and only the scorer reads it.
- **`U=40` tail.** The reference value `2.38e-16` is attached only to the four `U=40` points. The computed tail estimate there is `2.3839e-16`. The estimate is `5.03e-20` at `U=48`, `1.06e-23` at `U=56`, and `2.24e-27` at `U=64`.
- **P3 oracle.** The P3 reference set has its own 120-dps oracle, `p3_run/oracle/li_hp_p3_120dps.json`, under the P3 checksum file of the handoff note.

**Retention.** The original audit directory stays under `/tmp/mosaiq_sinc_audit`. On 2026-12-28 it was also copied to the off-repository archive `~/MosaiQ-Lindhard-archive/d7d7c91/`. The archived evidence verifies against its `SHA256SUMS`: `mosaiq_sinc_audit` 24/24, `mosaiq_p0_ctest_d7d7c91` 71/71, and `mosaiq_fp256_integration` 77/77. `ARCHIVE_SHA256SUMS` covers the checksum files of every archived set.

- The archive is on the same local disk as the repository. No copy on separate media or in remote storage is confirmed.
- `manifests/check_integrity.py` and `manifests/prior_files_before.sha256` use absolute paths under `/tmp/mosaiq_sinc_audit`, so that check cannot be rerun unchanged once `/tmp` is cleared.

## 4. Cross-checks

| Item | State |
|------|-------|
| `oculus-merge-review-table.md`, sha256 `e60e4de9e2b44fdb8020a7de71759022848d0f546be05483c80f31510e32c720` | Agrees. It records the same checksum, oracle, and input hashes and the same compensation convention |
| `oculus-merge-decision-report.md`, sha256 `6a04f466d054b5323e039daaa36831ca6ecf74e61017313ba48bce22aad250f0` | No conflict. It does not discuss G3 |
| `p1-2-integer-s.patch`, sha256 `f16343439de599b2f3ff50a7b0c9e8dac8004b77cefa36cc263231d36d13dc8c` | Agrees. `Unsupported` is `s > 0.5` and `|s − round(s)| < 2^-20` on the unit circle |
| Copy of `mosaiq_sinc_audit` on separate media or in remote storage | `UNVERIFIED` |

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

This note changes no lock, no evaluator, and no test. The merge into `main` stays on `HOLD`.
