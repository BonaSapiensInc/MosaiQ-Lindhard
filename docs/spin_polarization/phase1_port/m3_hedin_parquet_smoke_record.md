# Phase 1 port — M3 Hedin / Parquet continuum smoke record

**Status:** Engineering record of the M3 continuum smokes. Not a PHYSICS / SC promotion.  
**Parents:** [`README.md`](README.md) · [`roadmap.md`](roadmap.md) · [`governance_lock.md`](governance_lock.md) · [`open_questions.md`](open_questions.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md)  
**Branch:** `feat/lindhard-phase1-port`  
**HEAD at this slice:** `358c2e1cef5c221af9677e29c970d62fce35cd4f`  
**Anchor:** `ddcc132c37b9970d01c8409964bb3873f8cb06cd`  
**Authored:** 2026-12-21

---

## 0. Scope of this record

This file records the M3 gates `S7` (`HEDIN_SK_BASELINE`, `α=0.35`) and `S8` (`SMOKE_OUTER_PARQUET`, `α=1.0`) on the spin-polarized Fe jellium context.

`MOSAIQ_LINDHARD_BUILD_PHASE1` remains **OFF** by default. `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. Production `ion_mass_ratio` remains `1836.15267343`. The public bridge `simulator/include/mosaiq_lindhard/` and the `evaluate_lindhard` signature are unchanged.

Hard exclusions held: no 676 Device Outer loop, no `src/quarkyon/`, no Wigner–Moyal time axis, no `norb==8` lock-in, no Dual-Res reads, no `PHYSICS PASS` strings in logs.

`AUTH-K1`–`AUTH-K12` remain **OPEN**. Live definitions live in [`open_questions.md`](open_questions.md). `lindhard_jellium_dual_used=1` is a permanent non-equivalence guard, not an AUTH ticket.

---

## 1. Defaults

| Item | Value |
|------|-------|
| Fe mass | `M_Fe/m_e = 55.845 × 1836.15267343 = 102539.94604769835 ≈ 1.0254e5` |
| Density seed | Hodge bcc Fe `r_s≈2.1169`, density only |
| Polarization seed | `ζ=0.05` |
| Sample | `q_bar=0.50`, `omega_bar=0.30`, `T=0` |
| Charge / spin couplings | `0.40` / `0.20` |
| Hedin mix | `α=0.35`, `max_iter=3` |
| CS | `tree_level_stub` |
| WT | diagnostic only, projection off |
| Phonon vertex | Migdal, `K_ep=0` |
| Parquet mix | `α=1.0` |
| `DX=C` | LDLT, then LU. Per-block `η_e`, `η_i` recorded as inputs |

---

## 2. Sample residual outputs

Observed on 2026-12-21. Mix residuals and algebraic residuals are separate numbers.

### 2.1 Hedin SK baseline (`α=0.35`)

```text
track=HEDIN_SK_BASELINE alpha=0.35 r_mix_G=0 r_mix_D=0 r_schur=n/a physics_sc_claimed=0 lambda=0 zeta=0.05 M_Fe_over_me=1.0253994604769835e+05 dual_used=0 max_iter=3 W_norm=0 Sigma_norm=0 cs=tree_level_stub wt_projection=0 K_ep=0 eta_e=0 eta_i=0
track=HEDIN_SK_BASELINE alpha=0.35 r_mix_G=0.154491 r_mix_D=0.330111 r_schur=n/a physics_sc_claimed=0 lambda=1 zeta=0.05 M_Fe_over_me=1.0253994604769835e+05 dual_used=0 max_iter=3 W_norm=2.5831125458187754e-01 Sigma_norm=5.3750663114780683e-01 cs=tree_level_stub wt_projection=0 K_ep=0 eta_e=0 eta_i=0
```

High-precision Mix residuals at `λ=1`:

| Residual | Measured |
|----------|----------|
| `r_mix_G` | `1.5449111937785096e-01` |
| `r_mix_D` | `3.3011115084062448e-01` |

`λ=0` restores `W=0`, `Sigma=0`, `G=G_0`, and `D=D_0`. The Hedin stamp does not record `r_schur`.

### 2.2 Outer Parquet smoke (`α=1.0`)

```text
track=SMOKE_OUTER_PARQUET alpha=1 r_schur=0 r_mix_G=n/a physics_sc_claimed=0 r_parquet_axb=5.5511151231257827e-17 lambda=1 zeta=0.05 M_Fe_over_me=1.0253994604769835e+05 dual_used=0 eta_e=0 eta_i=0 solver=LDLT
```

| Residual | Measured |
|----------|----------|
| `r_schur` | `0.0000000000000000e+00` |
| `r_parquet_axb` | `5.5511151231257827e-17` |
| channel `r_dx_s` | `5.5511151231257827e-17` |
| channel `r_dx_t` | `0.0000000000000000e+00` |
| channel `r_dx_u` | `0.0000000000000000e+00` |

A shielded diagnostic run with `η_e=2.0e-3` and `η_i=1.0e-3` recorded `r_schur=3.92523e-17` and kept the two `η` values distinct. A sub-threshold LDLT pivot fell back to LU. Continuum `s/t/u` bubbles were finite.

`r_schur < 1e-8` is the algebraic smoke gate. A value near `1e-15`, or the measured `0`, is a machine residual. It is not SC convergence.

---

## 3. Fact / Inference / Proposal

### 3.1 Fact

- `Phase1HedinParquetSmoke` passed. The Hedin log carries `HEDIN_SK_BASELINE` and `r_schur=n/a`. The Parquet log carries `SMOKE_OUTER_PARQUET` and `r_mix_G=n/a`.
- The two labels do not appear on each other's logs.
- `λ=0` restoration held on the polarized Fe seed.
- KK `fallback_flag=1` raised `PRECISION_HOLD` and did not overwrite Hedin `G`.
- `physics_sc_claimed=0` on both tracks. No log contains `PHYSICS PASS`.
- Dual-Res was not read. `lindhard_jellium_dual_used=0`.

### 3.2 Inference

- The Hedin Mix residual `r_mix_G≈0.154` is a damped-iteration residual on this short smoke. It is not a Hedin fixed-point claim.
- The Parquet `r_schur` and `r_parquet_axb` values are `DX=C` machine residuals. They coexist with a Mix residual of order `10^{-1}` without being merged into one number.
- Continuum `s/t/u` here are channel names plus scalar bubbles. They are not a 676 Device Outer port and not Parquet SC.

### 3.3 Proposal

- Keep M3 as a local smoke record. Do not promote either track to `PHYSICS_SC`.
- Leave AUTH-K1–AUTH-K12 OPEN until a separate Keldysh authorization exists.
- Do not commit or push this slice until the smoke output is reviewed.

---

## 4. CTest and locks

| Configuration | Count | Result |
|---------------|-------|--------|
| `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` | 25 | **25/25 passed** |
| `MOSAIQ_LINDHARD_BUILD_PHASE1=ON` | 31 | **31/31 passed**, including `Phase1HedinParquetSmoke` |

| Guard | Observation |
|-------|-------------|
| Branch / HEAD | `feat/lindhard-phase1-port` @ `358c2e1cef5c221af9677e29c970d62fce35cd4f` |
| Keldysh dirty porcelain | **47**. Read-only |
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime | `0o444`, `2026-11-18 23:03:58 KST` |
| Excluded from staging | `cspell.json`, `scripts/__pycache__/`, `simulator/output/` |
| Commit / push | None |

---

## 5. AUTH tickets

AUTH-K1–AUTH-K12 remain **OPEN**. Live definitions live in [`open_questions.md`](open_questions.md). `lindhard_jellium_dual_used=1` is a permanent non-equivalence guard, not an AUTH ticket. An M3 smoke pass does not close a ticket.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`.
- `physics_sc_claimed=false`.
- M3 smoke passage is an engineering record. It is not Stage 0–5 completion or Keldysh AUTH.
