# PolyLog opt-in FP256 library handoff

**Status:** `Q_MU_POLYLOG_FP256_OPTIN_HANDOFF_NOTE`. Records the owner resolution that lands the opt-in FP256 polylogarithm library.
**Parents:** [`README.md`](README.md) · [`polylog_g3_conjugation_inversion_audit_note.md`](polylog_g3_conjugation_inversion_audit_note.md)<br>
**Authored:** 2026-12-28<br>
**Owner resolution:** 2026-12-28 12:23 KST<br>
**Baseline HEAD (parent / pre-commit):** `816e405c1b0210e34c521e952a8aa1e07eb42c99`<br>
**Integration patch sha256:** `660cf7f7daca416ced0ddd75255cb001c6d56daf5924dd576458c77009c13170`

---

## 1. What landed

- `MOSAIQ_LINDHARD_BUILD_FP256` in `simulator/CMakeLists.txt`, default `OFF`.
- Library `mosaiq_lindhard_fp256`: `simulator/include/mosaiq/lindhard/fp256/PolylogFp256.hpp` and `simulator/src/fp256/PolylogFp256.cpp`.
- Dependency lookup `simulator/cmake/FindMosaiqMpfr.cmake`. MPFR 4.2.2 and GMP 6.3.0 are user-installed shared libraries linked dynamically and are not bundled.
- Tests in `simulator/tests/fp256/`: `Fp256P3ReferenceTest`, `Fp256G3ConjugacyTest`, `Fp256G6CancellationTest`, `Fp256UnsupportedTest`.

The evaluator computes with MPFR at 320 internal bits and rounds the result once to 256 bits with `MPFR_RNDN`. It is a software implementation and is not native binary256 hardware.

## 2. Scope and limits

- The default build stays FP64 / `std::complex<double>` and does not use MPFR. `simulator/src/core/ComplexPolylogarithm.cpp` is unchanged, and `mosaiq_lindhard` and `mosaiq_simulator` do not link the FP256 library.
- The Apple clang 80-bit `long double` fallback is not adopted.
- Integer `s` on the unit circle and near-integer `s` are unverified.
- The external reviewer did not independently check the patch.
- Verified toolchains are GCC 16.2.0, LLVM clang 22.1.8, and LLVM clang 23.1.3 on macOS x86_64.

## 3. Evidence lineage

All evidence was produced outside the repository.

| Stage | Result | Checksum file sha256 |
|-------|--------|----------------------|
| G3 MPFR rerun | `SHA256SUMS` 24/24 OK, `log_integrity=PASS`, `rerun_2x=PASS`, `U=40` tail `2.38e-16` isolated to `U=40` | `ac304e6d632d82741cfb6817f290e674dd59a36351d2454fc042ffcf70e5cddb` |
| G6 design1 | C1 FAIL | `a80e738b1ab363c2bc0f68e9d58bea6256899f4841feaf26aa4d3bc1e76a7480` |
| G6 error decomposition | Residual traced to Hurwitz term rounding | `1543b2a3f1784aa19e9a18d388ece11d687b3e2cb526fd9d4ef87572046bbae2` |
| G6 revision1 | C1 PASS | `c0470381db61945f2c0a32fd0994a2a1eccf25bcd5942c688480e6fa6ecf3c2e` |
| P3 run | 67/67 PASS, unseen subset 24/24 PASS | `04a1be39cbbd64bc25d648d912d2b7bfb82df76f4a692e32e35df7248ccf6a96` |
| P4 v2 toolchains | 3/3 PASS | `0a5be3e4eaa93961c53e0912618e85297428a76ff982c07a9bc42740cbd5b267` |
| Staged integration | Contract tests PASS with the option OFF and ON on all three toolchains | `6a2295832e03b7f09cf77b7229b666d6da0873e5d7ca73b8eb5ec8b9400bc06f` |

The residual bound is C1: `|Q − Li_hp| ≤ κ · 2^-256 · (1+|Li_hp|)`, with `κ ≥ 1`.

## 4. Locks

| Lock | State |
|------|-------|
| `FP256` | `OPT_IN_ALLOWED` (was `NO-GO`) |
| `review` | `LIFTED` (was `BLOCKED`) |
| `allow_promote` | `0` |
| `B_res` | `UNADOPTED` |
| `Q-mu` | `HOLD` |
| `physics_sc_claimed` | `false` |
| `dualres_reads` | `0` |
| Keldysh | `EXCLUDED` |
| `signoff_ref` | `NONE` |

All other locks are unchanged. Earlier notes are left as written.

## 5. Closure

The owner closes this topic. Full high-precision generalization is deferred to a later separate project.
