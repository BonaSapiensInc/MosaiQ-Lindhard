# Phase 1 port — KK precision ladder

**Status:** Design-Only. The FP64 path of production `evaluate_lindhard` / `real_lindhard_kk` is unchanged.  
**Parents:** [`README.md`](README.md) · [`roadmap.md`](roadmap.md) · [`open_questions.md`](open_questions.md) · [`../02_stage0_spec_card.md`](../02_stage0_spec_card.md)  
**Authored:** 2026-12-21  
**Convention priority:** This file owns binary64/128/256 and `uint64_t limbs[4]`. The draft `double limb[4]` in the original [`grok_port_report.md`](grok_port_report.md) is superseded by this convention.

> **Note, 2026-12-23. Not retroactive.** The `N=128` nodes, the `τ=0.02` split, and the path tags below describe the **frozen legacy audit grid**, which the ladder still uses. Since commit `8c8cf8a`, production `Re χ` at `τ>0` uses F-full instead ([transition note](q_mu_sinc_fp_audit/f_full_production_transition_note.md)). Where this file says "production" for those settings, read it as of 2026-12-21. The constant `default_kk_sinc_nodes = 128` keeps its value. No earlier run is re-scored.

---

## 1. Defaults

| Item | Lock |
|------|------|
| Production real type | **FP64 = IEEE binary64 = `double`** |
| Production kernels | Existing `evaluate_lindhard`, `imaginary_lindhard`, `real_lindhard_kk` |
| Production sinc nodes | `default_kk_sinc_nodes = 128` |
| Path split | `τ < 0.02` excised, `τ ≥ 0.02` legacy. The Stage 0 card does not treat the two paths as identical |
| Public bridge | `sinc_hilbert_transform` is FP64. Keep the card fact that production KK does not call this function directly |
| Auto-promote | **Forbidden**. `allow_promote=0` |
| High precision | New symbols for audit and explicit rungs only. Production defaults are unchanged |

`ScalarPhysical = std::floating_point<T>` accepts `float` / `double` / `long double`. `__float128` and software binary128/256 are not added to this concept. High precision uses a separate concept `ExtendedReal`.

Apple and some other platforms use 80-bit extended for `long double`. **Do not label 80-bit as binary128.** binary128 means a software implementation, or a platform that actually provides IEEE binary128.

---

## 2. Rung names

| Rung | IEEE | Bits | Production use |
|------|------|------|----------------|
| `Fp64` / binary64 | binary64 | 64 | **Default. Production and existing CTest** |
| `Fp128` / binary128 | binary128 | 128 | Explicit audit only |
| `Fp256` / binary256 | binary256 | 256 | Explicit audit only. Storage is `UnpackedFP256` |

The promotion pipeline rises only when the caller **specifies** the rung.

```text
rung_request default = Fp64
Fp64 compute → diagnostics (finite, ulp, path_tag, residual_cut)
on failure, do not auto-rerun in Fp128
  → fallback_flag=1; production buffer keeps the Fp64 value plus the failure reason
use Fp128 or Fp256 only when rung_request ∈ {Fp128, Fp256}
comparison audit: run the same input on all three rungs
downcast UnpackedFP256 → binary64 only after the audit record
```

A value with `fallback_flag=1` is not inserted into `G` of the next Hedin iteration. The iteration stops at `PRECISION_HOLD`.

---

## 3. `UnpackedFP256` — `uint64_t limbs[4]` convention

The **significand working representation** of a binary256 value is four little-endian limbs.

```text
struct UnpackedFP256 {
    uint64_t limbs[4];   // limbs[0] = least-significant 64 bits (LSB)
                         // limbs[3] = most-significant 64 bits
                         // the 256-bit field holds the significand working value
    int32_t  exp2;       // power of two. Unbiased integer exponent
    uint8_t  sign;       // 0 = +, 1 = −
    uint8_t  klass;      // 0 finite, 1 zero, 2 inf, 3 nan
    uint32_t flags;      // bit0 overflow, bit1 underflow,
                         // bit2 inexact, bit3 fallback,
                         // bit4 sign_flip_on_downcast
};
```

Convention details:

1. **Storage width.** `limbs[4]` is exactly 256 bits. Packed IEEE binary256 (sign 1 + exponent 19 + significand 237) can be stored, but the default interpretation of this port is **unpacked**. Packed I/O, if needed, is allowed only through a separate conversion function.
2. **Limb order.** `limbs[0]` is the least-significant limb. Shift and add carries run `limbs[0]→limbs[3]`.
3. **Significand.** On normalize, the most-significant bit of `limbs[3]` is set to 1. Alignment with the 237-bit IEEE significand belongs to the conversion layer; kernel accumulation uses unpacked normalization.
4. **Exponent.** `exp2` is an integer. This split keeps ion responses of scale `~10^{-5}` from being forced into one FP64 word with electron scales of `~10^{0}`.
5. **Zero.** If `klass=zero`, `limbs` are 0; `sign` may be retained (+0/−0).
6. **NaN/Inf.** Represented only by `klass`. Do not hide a payload in the limbs. Do not silently replace NaN by 0 on the production path.
7. **Endianness.** Limb indices determine place value independently of host endianness. Do not use a byte-swapped storage format on this struct.
8. **Alignment.** `uint64_t` alignment. Serialization writes the four limbs at fixed width.

If a binary128 working representation is needed, use the same convention reduced to `uint64_t limbs[2]`. The production default remains binary64.

Downcast `UnpackedFP256 → double`:

- Default rounding is round-to-nearest, ties-to-even.
- Record: `ulp_error`, overflow, underflow, `sign_flip`, `fallback_flag`.
- On overflow / underflow / sign flip / non-finite, do not write the downcast value into a Hedin production buffer; set `audit_only=1`.
- On the Fe ion path, if `|χ_i|` is smaller than binary64 min, raise the underflow flag. Do not flush to 0.

---

## 4. Path tags

These names label the existing implementation.

| Tag | Condition | Implementation |
|-----|-----------|----------------|
| `pole_only` | `τ=0`, or the caller explicitly requests the `T=0` limit | Excised path, residual sum 0, analytic Stratonovich only |
| `mixed` | `0<τ<0.02` | Analytic piece + residual sinc |
| `fd_only` | `τ≥0.02` | Legacy softplus CPV |

Electron `τ_e` and ion `τ_i` can differ at the same absolute temperature. If \(M_{\mathrm{Fe}}/m_e\sim 10^5\), then `τ_i/τ_e\sim 10^5`. Do not cover both species with one tag.

Stage 0 card: production Im prefactor, static `Re χ̃<0`, and a ban on storing the `q=0` value as the static limit. The high-precision path follows the same convention. Do not introduce a new prefactor.

---

## 5. Low-temperature ladder

Order: **80 K → 40 K → 20 K → 10 K → 4 K → 1 K → T→0**.

At each rung, split species: `electron_majority`, `electron_minority`, `ion_fe`.

Monotonicity and sign flags:

- `sign_hold`: static density-response sign `Re χ̃<0` is retained.
- `mono_hold`: whether a designated sample moves in the recorded direction as `T` falls. Failure is not a physics-closure failure; it is a path-mix or precision candidate.
- Im oddness: `Im(−ω)=−Im(ω)`, `Im(0)=0`.

Samples near `ω≈μ` are **pre-blocked** from the default sweep. The reason is in [`open_questions.md`](open_questions.md) §2. The measured Q-μ1–Q-μ7 numbers are in [`q_mu_preblock_record.md`](q_mu_preblock_record.md). The count of blocked points stays in the log. Do not lift the block in order to declare the ladder “passed.”

---

## 6. Log schema `lindhard.phase1.kk_ladder.v1`

One JSONL line, or fixed-column CSV. Required keys:

```text
schema            = lindhard.phase1.kk_ladder.v1
git_lindhard
branch            = feat/lindhard-phase1-port
species           = electron_majority | electron_minority | ion_fe
mass_ratio
T_kelvin          = 80 | 40 | 20 | 10 | 4 | 1 | 0
tau
path_tag          = fd_only | pole_only | mixed
q_bar, omega_bar, gamma
omega_near_mu_blocked   = 0|1
rung              = Fp64 | Fp128 | Fp256
re, im
sign_hold, mono_hold
t0_delta
t0_delta_128      = |Re_128 − Re_64|
t0_delta_256      = |Re_256 − Re_128|
fp_slope_128_256
ulp_downcast
overflow, underflow
fallback_flag
allow_promote     = 0
sinc_nodes
eta_shield
lindhard_jellium_dual_used = 0
physics_sc_claimed = 0
rung_request      = Fp64 | Fp128 | Fp256
PRECISION_HOLD    = 0|1
precision_hold_reason
freq_window_tag   = electron_migdal | ion_phonon_dual_omega   (label only)
residual_cut_hits
residual_nodes_total, residual_nodes_survived
row_disposition   = audit_only | mono_exception_open | precision_hold | omega_near_mu_blocked
kernel_evaluated  = 0|1
```

The keys from `rung_request` onward became required after the first audit run. On a row with `kernel_evaluated=0`, kernel-derived fields hold the string `"n/a"`. See [`q_mu_80_to_0k_audit_followup_note.md`](q_mu_80_to_0k_audit_followup_note.md).

`t0_delta` baseline:

- Keep the existing unpolarized-electron `T0LimitTest` regression.
- For the Fe ladder, record the **measured** `t0_delta` of the first audit run as the baseline.
- Do not plant a fake expected value before measurement.
- Later regressions compare relative change against that record.
- Do not copy the electron `T0LimitTest` tolerance onto ion rows.

`fp_slope_128_256` records the convergence slope of `t0_delta_128` and `t0_delta_256`. Historical M2 commit `17196c4` logs the ratio `t0_delta_256 / t0_delta_128`. [`grok_port_report.md`](grok_port_report.md) §3.3.2 writes `log(t0_delta_256 / t0_delta_128)`. The discrepancy is recorded in [`q_mu_preblock_record.md`](q_mu_preblock_record.md). A poor slope does not auto-raise the production rung. Historical M2 commit `17196c4` is not rewritten by that audit.

---

## 7. Implementation notes (after a directive)

- High-precision accumulation uses addition on that rung. Do not reduce an Fp256 path with FP64 `transform_reduce`.
- The CPV resonance tolerance `1e-13` is a binary64 value. On binary128/256, redefine it with that rung’s epsilon and log the change.
- Keep production `N=128`. Sweep `N` only in audits.
- The `|x|>40τ` cut in `softplus_scaled` is a binary64 rationale. On high-precision rungs, log the cut-hit count and do not silently change the cut policy.
- Keep the existing explicit `double` instantiation in `Lindhard.cpp`. High-precision instantiations live only in Phase 1 translation units.

---

## 8. Gate connection

`Phase1KkPrecisionLadder` ([`roadmap.md`](roadmap.md) M2) checks this convention. Core failure conditions:

- production path is not binary64
- auto-promote
- `limbs` convention violated (order, width, packed/unpacked confusion)
- low-T ladder recorded as a default pass without the `ω≈μ` pre-block
- Dual-Res read
- `physics_sc_claimed=1`
