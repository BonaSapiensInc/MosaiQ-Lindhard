# Phase 1 port — S5–S8 regression smoke verification note

**Status:** Engineering record of a local S5–S8 regression smoke verification. Not a PHYSICS / SC promotion.  
**Parents:** [`README.md`](README.md) · [`roadmap.md`](roadmap.md) · [`m1_ctest_gates_record.md`](m1_ctest_gates_record.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md) · [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md)  
**Branch:** `feat/lindhard-phase1-port`  
**HEAD at verification:** `67d6bbf4d1949e39d44e9f0af2ad612752a1490c`  
**Anchor:** `ddcc132c37b9970d01c8409964bb3873f8cb06cd`  
**Authored:** 2026-12-21

---

## 0. Scope

This note records the local re-run of S5–S8 smokes on HEAD `67d6bbf4d1949e39d44e9f0af2ad612752a1490c`.

`MOSAIQ_LINDHARD_BUILD_PHASE1` remains **OFF** by default. ON is local verification only. `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. Production `ion_mass_ratio` remains `1836.15267343`. The public bridge `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` and the four-argument `evaluate_lindhard` signature are unchanged.

This verification did not edit `src/`, `tests/`, `open_questions.md`, `governance_lock.md`, or Keldysh files. It did not commit during the smoke run. AUTH-K1–AUTH-K12 remain **OPEN**.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at verification | `67d6bbf4d1949e39d44e9f0af2ad612752a1490c` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Keldysh dirty porcelain | **48**. Read-only. Not reverted, cleaned, or overwritten |
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime | `0o444`, `2026-11-18 23:03:58 KST` |
| `dualres_reads` | `0` |
| `lindhard_jellium_dual_used` | `0` |
| `physics_sc_claimed` | `false` |
| `direct_cmake_header_linking` | `forbidden` |
| `keldysh_src_injection` | `forbidden` |
| `dual_res_equivalence_claim` | `forbidden` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Production `ion_mass_ratio` | `1836.15267343` |
| Public bridge | `simulator/include/mosaiq_lindhard/CausalPrimitives.hpp` unchanged |
| `evaluate_lindhard` | Four-argument signature unchanged |
| Push | None |

Keldysh working tree is read-only. This track does not revert, clean, or overwrite it.

---

## 2. CTest totals

Observed on 2026-12-21.

| Configuration | Count | Result |
|---------------|-------|--------|
| `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` | 25 | **25/25 passed** |
| `MOSAIQ_LINDHARD_BUILD_PHASE1=ON` | 31 | **31/31 passed** |

OFF keeps the existing 25 CTest names. ON adds the six Phase 1 gates, including S5–S8.

| # | Gate | Result |
|---|------|--------|
| 29 | `Phase1InteractionOnSmoke` | Passed. `physics_sc_claimed=0` |
| 30 | `Phase1KkPrecisionLadder` | Passed. `physics_sc_claimed=0` |
| 31 | `Phase1HedinParquetSmoke` | Passed. `physics_sc_claimed=0` |

S7 and S8 share `Phase1HedinParquetSmoke` and keep distinct labels.

---

## 3. Per-smoke observations

### 3.1 S5 — `Phase1InteractionOnSmoke`

`λ=0` restoration held on unpolarized and polarized Fe seeds.

| Check | Observation |
|-------|-------------|
| Production mass | `1836.15267343` untouched |
| Phase 1 Fe mass | `M_Fe/m_e ≈ 1.0254e5`. Not hydrogen `1836` |
| `λ=0`, `ζ=0` | `W=0`, `Σ=0`, `G=G0` |
| `λ=0`, `ζ=0.05` | `W=0`, `Σ=0`, `G=G0` |
| `ζ=0` | Majority and minority `k_F` coincide |
| `ζ=0.05` | Majority and minority `k_F` split |
| `λ>0` | `||W||` increases. Charge scale `λ v` and spin scale `λ I` stay separate |
| Label | `HEDIN_SK_BASELINE`, `α=0.35`, `r_schur=n/a` |
| `physics_sc_claimed` | `false` |

Sample `λ=0` logs:

```text
track=HEDIN_SK_BASELINE alpha=0.35 r_mix_G=0 r_mix_D=0 r_schur=n/a physics_sc_claimed=0 lambda=0 zeta=0 M_Fe_over_me=102540 dual_used=0 W_norm=0 Sigma_norm=0
track=HEDIN_SK_BASELINE alpha=0.35 r_mix_G=0 r_mix_D=0 r_schur=n/a physics_sc_claimed=0 lambda=0 zeta=0.05 M_Fe_over_me=102540 dual_used=0 W_norm=0 Sigma_norm=0
```

### 3.2 S6 — `Phase1KkPrecisionLadder`

| Check | Observation |
|-------|-------------|
| Production path | FP64 / binary64 |
| Auto-promote | `allow_promote` default false. An auto-promote attempt fails the gate |
| Ladder logs | Schema `lindhard.phase1.kk_ladder.v1` present. `allow_promote=0`. `physics_sc_claimed=0` |
| Dual-Res | `dualres_reads=0`. `lindhard_jellium_dual_used=0` |
| `ω≈μ` | Pre-block memo logged. Q-μ memo does not raise `allow_promote` |
| Fallback | `fallback_flag` is not fed into `G` |

Ladder JSON stamps `git_lindhard=f17b350ea93f316396ec59a94d43247da676a582`. That value is the **M2 log stamp** compiled into the ladder audit default. It is not the verification HEAD `67d6bbf4d1949e39d44e9f0af2ad612752a1490c`.

### 3.3 S7 — `HEDIN_SK_BASELINE`

| Check | Observation |
|-------|-------------|
| Label / mix | `HEDIN_SK_BASELINE`, `α=0.35`, 3 iterations |
| `λ=0` | Restoration holds. `W=0`, `Σ=0`, `G=G0` |
| Mix residuals at `λ=1`, `ζ=0.05` | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01` |
| Residual separation | Hedin stamp does not record `r_schur`. Log keeps `r_schur=n/a` |
| Defaults | CS `tree_level_stub`. WT projection off. Migdal `K_ep=0` |
| Cross-label | Hedin log does not contain `SMOKE_OUTER_PARQUET` |
| `physics_sc_claimed` | `false`. No `PHYSICS PASS` string |

```text
track=HEDIN_SK_BASELINE alpha=0.35 r_mix_G=0 r_mix_D=0 r_schur=n/a physics_sc_claimed=0 lambda=0 zeta=0.05 ...
track=HEDIN_SK_BASELINE alpha=0.35 r_mix_G=0.154491 r_mix_D=0.330111 r_schur=n/a physics_sc_claimed=0 lambda=1 zeta=0.05 ...
```

### 3.4 S8 — `SMOKE_OUTER_PARQUET`

| Check | Observation |
|-------|-------------|
| Label / mix | `SMOKE_OUTER_PARQUET`, `α=1.0` |
| Algebraic residuals | `r_schur=0`. `r_parquet_axb=5.5511151231257827e-17` |
| Residual separation | Parquet log keeps `r_mix_G=n/a` |
| Smoke gate | `r_schur < 1e-8` is algebraic only |
| Shielded diagnostic | `η_e=2.0e-3`, `η_i=1.0e-3` stay distinct. Shielded `r_schur=3.92523e-17` |
| `DX=C` | Sub-threshold LDLT pivot falls back to LU |
| Continuum `s/t/u` | Finite |
| Cross-label | Parquet log does not contain `HEDIN_SK_BASELINE` |
| `physics_sc_claimed` | `false` |

```text
track=SMOKE_OUTER_PARQUET alpha=1 r_schur=0 r_mix_G=n/a physics_sc_claimed=0 r_parquet_axb=5.5511151231257827e-17 lambda=1 zeta=0.05 ... solver=LDLT
```

`r_schur=0` and values near `1e-15` are machine residuals. They are not SC convergence.

---

## 4. Fact / Inference / Proposal

**Fact.** On HEAD `67d6bbf4d1949e39d44e9f0af2ad612752a1490c`, OFF CTest passed 25/25 and ON CTest passed 31/31. S5 `λ=0` restoration and the `1836.15267343` mass guard held. S6 ladder passed with no auto-promote. S7 kept Mix residuals separate from `r_schur=n/a`. S8 kept algebraic residuals separate from `r_mix_G=n/a`. `physics_sc_claimed=false`. `dualres_reads=0`. Keldysh dirty porcelain observed **48**. Dual-Res seal held. This verification made no commit and no push.

**Inference.** These smokes reproduce the earlier M1–M3 engineering records on the current HEAD. S6 `git_lindhard=f17b350…` is a compiled M2 log stamp, not evidence that the ladder was rebuilt from that SHA during this re-run. Mix residuals of order `10^{-1}` can coexist with algebraic `r_schur` near machine zero without being merged or promoted.

**Proposal.** Keep AUTH-K1–AUTH-K12 OPEN. Do not promote S5–S8 smokes to PHYSICS / SC. Do not ingest these results into Keldysh. Do not rewrite the M2 `git_lindhard` stamp from this note. Do not push this branch from this record.

---

## 5. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- `r_schur=0` or `r_schur ~ 1e-15` is not SC.
- S6 `git_lindhard=f17b350…` is an M2 log stamp, not a current-HEAD claim.
- No Keldysh writes, reverts, or cleans.
- This note does not close AUTH-K1–AUTH-K12.
- This document set alone does not open further `src/` / `tests/` / CMake work.
