# MosaiQ-Lindhard Simulator — Usage

**Binary (typical):** `simulator/build/mosaiq_simulator`  
**Theory:** [`theory.md`](theory.md) (Pathway~A = PolyLog-RPA, Pathway~B = LFC–Zeta)  
**Zeta engine blueprint:** [`zeta_rpa_integration.md`](zeta_rpa_integration.md)  
**Baseline:** `d7d7c91`

---

## Response pathways (`--pathway`)

| Token | Manuscript role | Engine status |
|-------|-----------------|---------------|
| `zeta-rpa` | **Pathway~B** — LFC–Zeta production (multi-component) | **Live default** |
| `standard-rpa` | Undressed two-component RPA | Live |
| `zeta-rpa-experimental` | Alternate locked weight (diagnostics) | Live |
| `polylog-rpa` | **Pathway~A** — PolyLog-RPA $\chi^L\mathrm{Li}_s(v\chi^L)$, $s=f$ | **Live** (scalar only; requires `--scalar-diagnostic`) |

Aliases: `rpa` → `standard-rpa`, `polylog` → `polylog-rpa`.

```text
--pathway standard-rpa | zeta-rpa | zeta-rpa-experimental | polylog-rpa
            (default: zeta-rpa — Pathway B, multi-component manuscript pipeline)
```

Zeta-RPA is **not** removed when PolyLog-RPA lands. Both pathways remain selectable for side-by-side comparison.

---

## Examples

```bash
# Pathway B — standard LFC–Zeta production (current default)
./simulator/build/mosaiq_simulator 1.0 10000
./simulator/build/mosaiq_simulator --pathway zeta-rpa 1.0 10000

# Legacy undressed RPA
./simulator/build/mosaiq_simulator --pathway standard-rpa 1.0 10000

# Pathway A — PolyLog-RPA (scalar diagnostic; multi-component S(q,ω) stays on zeta-rpa)
./simulator/build/mosaiq_simulator --pathway polylog-rpa --scalar-diagnostic --gamma 50 1.0 10000
# → output/output_polylog_rpa_scalar.dat  PolyLog χ grid; leaves output_zeta_rpa_scalar.dat untouched
# → output/output_polylog_rpa_roots.dat   zeros of Re ε with a status per row; not plasmons
# → output/output_zeta_rpa_dispersion.dat StandardRPA / Zeta-RPA plasmon comparison (overwritten)

# Scalar Zeta diagnostic grids (Pathway B)
./simulator/build/mosaiq_simulator --scalar-diagnostic --pathway zeta-rpa --gamma 50 1.0 1000
# → output/output_zeta_rpa_scalar.dat
# → output/output_zeta_rpa_dispersion.dat

# Static S(q) Γ-sweep (inherits --pathway; default zeta-rpa)
./simulator/build/mosaiq_simulator --gamma-sweep 1 10,50,100,150
./simulator/build/mosaiq_simulator --pathway standard-rpa --gamma-sweep 1 10,50,100,150
# → output/output_Sq_gamma.dat plus a pathway-specific copy (see below)
```

**Γ-sweep output files.** Every Γ-sweep writes `output_Sq_gamma.dat` and copies it to a file named after the pathway, so a later sweep on another pathway does not lose the earlier copy.

| Pathway | Copy |
|---------|------|
| `standard-rpa` | `output_Sq_gamma_standard.dat` |
| `zeta-rpa` | `output_Sq_gamma_zeta.dat` |
| `zeta-rpa-experimental` | `output_Sq_gamma_zeta_experimental.dat` |

`--pathway polylog-rpa` is refused with `--gamma-sweep`.

**PolyLog χ grid.** `output_polylog_rpa_scalar.dat` has the columns `q omega ReChiL ImChiL ReChiRPA ImChiRPA ReChiPL ImChiPL s ReEps ImEps`.

Stderr prints a pathway header, e.g.  
`ResponsePathway: ZetaRPA (production multi-component Zeta-RPA; strong-coupling window)`.

**ZetaRPA rows at small $\bar q$.** Two-component ZetaRPA output ends with a `non_neutral` column. A value of 1 means that the channel weights break charge neutrality at that $\bar q$: their leftover term exceeds 1% of the static $\varepsilon$. The other columns are not changed. Use `--pathway standard-rpa` there if neutrality matters.

**PolyLog zeros are not plasmons.** They are written only when `--pathway polylog-rpa` and `--scalar-diagnostic` are both given, and always to their own file.

---

## Performance notes

| Pathway | Cost driver | Recommendation |
|---------|-------------|----------------|
| **B — LFC–Zeta** | One scalar $W_\zeta(f)$ (or channel-wise $W_\zeta^{st}$) then RPA algebra | Production meshes, manuscript figures, Γ-sweeps |
| **A — PolyLog-RPA** | Complex $\mathrm{Li}_s(z)$ at every causal $(q,\omega)$ node | Diagnostic benchmarks and theoretical validation; expect substantially higher wall time |

PolyLog-RPA evaluates complex $\mathrm{Li}_s(z)$ at every causal $(q,\omega)$ node. For $|z|<1$ it tries the power series first. If the series does not converge, it returns no value below $|z|=0.75$ and falls back to the Mellin integral between $0.75$ and $1$. For $|z|\ge 1$ it uses the Mellin integral, except at $z=1$, where it returns $\zeta(s)$ for $s>1$ and no value otherwise. The Mellin path shifts its contour off the branch cut, restores the left tail, and returns no value when the sums at $h$ and $h/2$ differ by more than $10^{-6}(1+|\mathrm{Li}_s|)$. Prefer Pathway~B for routine campaigns and manuscript figures.

---

## Shared thermodynamics

Both pathways use the same thermodynamic distance

$$
f=\alpha\frac{\Gamma^{\beta}}{1+\gamma\,r_s^{-\delta}\,\tau}\,,
$$

with production locks $\alpha=0.05$, $\beta=\gamma=\delta=1$. Pathway~A sets the polylog order $s=f$; Pathway~B uses the zeta argument $1+f$ in $W_\zeta=f\,\zeta(1+f)$. Weak coupling ($f\to 0$) returns ordinary RPA on both pathways.

---

## Build and toolchains

The default build is FP64 / `std::complex<double>` and does not link MPFR. `mosaiq_lindhard` and `mosaiq_simulator` do not link the FP256 library even when it is built.

| Option | Default | Effect |
|--------|---------|--------|
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` | Builds the `lindhard/phase1` port |
| `MOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF` | `OFF` | Compiles a GNU Phase 1 build with `-ffp-contract=off`. Requires GNU and `MOSAIQ_LINDHARD_BUILD_PHASE1=ON` |
| `MOSAIQ_LINDHARD_BUILD_FP256` | `OFF` | Builds the opt-in `mosaiq_lindhard_fp256` library against user-installed MPFR 4.2.2 and GMP 6.3.0 |

Full CTest runs recorded at `d7d7c91` (Release, Ninja, macOS x86_64):

| Toolchain | Configuration | Result |
|-----------|---------------|--------|
| Apple clang 21.0.0 | Default | 28/28 passed |
| Apple clang 21.0.0 | `MOSAIQ_LINDHARD_BUILD_PHASE1=ON` | 41/41 passed |
| LLVM clang 22.1.8 | `MOSAIQ_LINDHARD_BUILD_FP256=ON` | 32/32 passed |
| GCC 16.2.0 with Homebrew GTest 1.18.0 (libc++) | `MOSAIQ_LINDHARD_BUILD_FP256=ON` | Build failed at `test_berezinian`; `BerezinianTest` did not run |

These results are off-repository logs (`mosaiq_p0_ctest_d7d7c91`, `SHA256SUMS` sha256 `d34fde977a9485d649a5d4705d93b6390bea5d29eba26d2e77497d96876ce6b9`).

Full CTest runs with GCC 16.2.0 and a GTest 1.18.0 built by GCC 16.2.0 against libstdc++ (`a932437`, Release, Ninja, macOS x86_64):

| Configuration | Result |
|---------------|--------|
| Default | 28/28 passed |
| `MOSAIQ_LINDHARD_BUILD_PHASE1=ON` | 40/41 passed; `Phase1KkShiftGammaAudit` failed |
| `MOSAIQ_LINDHARD_BUILD_FP256=ON` | 32/32 passed |

These results are off-repository logs kept in an off-repository local archive. The evidence is covered by `SHA256SUMS.evidence` (sha256 `acf265bca2e8edc2798f0ce51d6d4c7034e5fb0b71521a8fb72165499d49ee84`). The archive's `SHA256SUMS` (sha256 `43b1e87e6fdacfb3d3f9fd27272698b60138ea8d4dceda4506b8e9ad52d6e0e0`) also covers that file and the documentation patch.

- **GCC 16.2.0 and GTest.** Homebrew's `libgtest.a` is built against libc++ (`std::__1`), while GCC links libstdc++. Build and install GTest with the same GCC and set `-DGTest_DIR=<install root>/lib/cmake/GTest`. Do not replace the Homebrew GTest, which the clang builds use.
- **GCC 16.2.0 and Phase 1.** The bit-for-bit `Im χ` drift guard of `Phase1KkShiftGammaAudit` fails at 13 of 336 points, with a largest absolute difference of `5.6e-15`. The test stops at that first failure. The ladder log also differs from its locked hash. Use Apple clang 21.0.0 for the Phase 1 gates. The causes were isolated in off-repository builds of `7b93150` (Release, Ninja, macOS x86_64). Those builds are separate from the archive evidence above.
  - **Cause: FMA contraction.** `simulator/CMakeLists.txt` adds `-march=native` only to GNU Release builds. On this host that enables FMA, and GCC's default `-ffp-contract=fast` fuses multiply-add pairs. The Apple clang 21.0.0 baseline targets a CPU without FMA. Adding `-march=native` to Apple clang 21.0.0 reproduces the failure. With GCC 16.2.0, either `-ffp-contract=off` or removing `-march=native` restores Phase 1 to 41/41.
  - **Asymmetric contraction.** `imaginary_lindhard` in `simulator/src/engine/Lindhard.cpp` fuses both softplus terms. `legacy_fp64_chi` in `simulator/src/lindhard/phase1/KkLadderAudit.cpp` fuses one and evaluates the other as a separate multiply and add. At `omega = 0` the frozen value therefore keeps a residual of about `2.8e-15` (after scaling by a quarter) where production gives `-0.0`. Each of the 13 differences equals one ULP of the softplus operand times the prefactor.
  - **Ladder log.** The largest `im` difference, about `2.23e-14`, comes from the same FMA contraction. It is four times the audit difference because the ladder records the frozen value, and it disappears with `-ffp-contract=off`. The largest `re` difference, about `2.0e-14`, comes from accumulation order. libstdc++'s `std::transform_reduce` sums in a 4-wide tree, while libc++ sums sequentially. FMA adds smaller `re` differences. A diagnostic build with `-ffp-contract=off` and a sequential sum in `legacy_sum` reproduces the locked hash.
  - **GTest.** The Phase 1 tests do not link GTest, and GTest does not take part in this computation. Configuring GCC 16.2.0 with the Homebrew libc++ GTest produced byte-identical binaries of `test_phase1_kk_shift_gamma_audit` and `test_phase1_kk_precision_ladder`.
  - **Skipped checks.** The 34 `require` sites (60 checks at run time) after the failed guard were not verified separately in the default GCC 16.2.0 configuration. They passed in the two configurations above that disable FMA.
  - **Policy.** The Phase 1 gates stay on Apple clang 21.0.0. Relaxing the bit-for-bit check is not recommended; keep it as a drift guard.
  - **Portability.** Architectures where FMA is on by default, and other toolchains that contract floating-point expressions, can show the same failure.
  - **Opt-in switch.** `-DMOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF=ON` adds `-ffp-contract=off` to every target of a GNU Phase 1 build and keeps `-march=native`. At `a6916f8`, where the switch was introduced, GCC 16.2.0 passes Phase 1 41/41 with it, including the checks that were skipped before. Apple clang 21.0.0 is unaffected and also passes 41/41. The switch is carried unchanged onto the `f4df9fa` lineage by `feat/num-r0-h1-h3-integration`.
  - **Ladder log baselines.** The reference hash is the Apple clang 21.0.0 value `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. GCC 16.2.0 with the switch has its own observed hash, `bed8df6efa038d884ccee9771ba673812fa1a227aa24a696eaa1ef623fbf74f2`, recorded on macOS x86_64. Compare each build only with its own toolchain's hash. The `re` difference of up to about `2.0e-14` from libstdc++'s 4-wide `std::transform_reduce` is kept as an observation, and the code is unchanged. See the [GCC baseline note](spin_polarization/phase1_port/q_mu_sinc_fp_audit/gcc16_phase1_contract_off_baseline_note.md).
- **CTest count.** `LindhardXiDiffRegressionTest` adds one target to every test build. The counts above predate it, so the default suite now has 29 targets and the Phase 1 suite has 42. See the [StandardRPA baseline procedure](spin_polarization/vertex_gamma_tracks/standard_rpa_baseline_refix.md).
- **80-bit `long double`.** The Apple clang 80-bit `long double` fallback is not adopted.
- **GCC 16 `__float128`.** Limited to off-repository diagnostics (`GCC16_float128=OFFREPO_DIAG_ONLY`).

---

## Integer and near-integer `s` in the FP256 library

The FP256 library is used from C++ through `mosaiq/lindhard/fp256/PolylogFp256.hpp`. The simulator CLI does not call it.

- **Unit circle.** `||z| − 1| ≤ 2^-200`. Use `evaluate_polylog_fp256_unit` to place a point on it.
- **Distance to an integer.** `d = |s − round(s)|`. Exact integer `s` has `d = 0`. Near-integer `s` has `s > 0.5` and `0 < d < 2^-20`.
- **On the unit circle.** Both return `Unsupported` with no value, because the code blocks `s > 0.5` and `d < 2^-20`. Integer and near-integer `s` there are unverified.
- **Off the unit circle.** Both skip `D2_jonquiere` and are evaluated through `D1_series` or `D3_inversion_lerch`. Exact integers were verified only at the P3 points for `s = 2` and `s = 3`. Near-integer `s` is unverified, and the library emits no runtime warning for it.
- **Rejected inputs.** `s ≤ 0`, non-finite or unparsable input, and real `z ≥ 1` return `Rejected`.

The FP64 reference evaluator `evaluate_polylog_reference` uses a different rule. It returns no value for `|s − round(s)| < 1e-6` around a positive integer, whether or not `z` is on the unit circle. `2^-20` is about `9.54e-7`. The FP64 production evaluator `evaluate_complex_polylog` has no integer-`s` rule.

---

## Locks and exclusions

| Lock | State |
|------|-------|
| `FP256` | `OPT_IN_ALLOWED` |
| `review` | `LIFTED` |
| `allow_promote` | `0` |
| `B_res` | `UNADOPTED` |
| `Q-mu` | `HOLD` |
| `physics_sc_claimed` | `false` |
| `dualres_reads` | `0` |

MosaiQ-Keldysh is `EXCLUDED`. Dual-Res is not read (`dualres_reads=0`). See the [FP256 handoff note](spin_polarization/phase1_port/q_mu_sinc_fp_audit/polylog_fp256_optin_handoff_note.md).
