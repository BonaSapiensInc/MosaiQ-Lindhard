# Phase 1 port — input and residual criteria

**Status:** Criteria specification. Not a physics close. Not a Q-item close. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`kim_moriya_comparison_spec.md`](kim_moriya_comparison_spec.md) · [`s5_s8_regression_smoke_note.md`](s5_s8_regression_smoke_note.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md)  
**Authored:** 2026-12-21

---

## 0. Scope

This file specifies input handling and residual / convergence criteria for the Phase 1 port track.

Open Q items named here stay OPEN. Parameter values used by current smokes are engineering inputs. They do not close Q-Fe1, Q-Fe2, Q-Fe3, Q-N1, Q-WT1, or Q-EP1.

Live definitions of those Q items stay owned by [`open_questions.md`](open_questions.md). This file does not edit that ledger.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this record | `e4d8c23dfe4a5e17d14e6b4d5ab44040b23022ab` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `c661a8c6450a693f4c5ffe38c21665b7ed9866da` |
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

AUTH-K1–AUTH-K12 remain OPEN. T3 remains `HELD` / `NON-APPROVED`.

---

## 2. Input criteria and open Q boundaries

Held engineering inputs on the current smoke path:

| Input | Held smoke value | Role |
|-------|------------------|------|
| `q_bar` | `0.50` | Continuum sample. Not a Moriya `q_c` claim |
| `omega_bar` | `0.30` | Continuum sample. Not a Moriya `ω_c` claim |
| `T` | `0` on M3 / S7–S8 smokes | Engineering seed |
| Charge coupling | `0.40` | `λ v` axis. Separate from spin |
| Spin coupling | `0.20` | `λ I` axis. Separate from charge |
| `ζ` seed | `0` and `0.05` | Input parameter. Not a measured Fe moment |
| Density seed | Hodge bcc Fe `r_s≈2.1169` | Density only |
| Production ion mass | `1836.15267343` | Unchanged |
| Phase 1 Fe mass | `55.845 × 1836.15267343` | Phase 1 context only |

### 2.1 Open Q boundaries

| ID | Parameter-only handling | Non-closing rule |
|----|-------------------------|------------------|
| **Q-Fe1** | `ζ`, `Δ`, and majority/minority occupancy stay caller inputs. `n_σ = n (1 ± ζ)/2`. `k_{Fσ}=(6π² n_σ)^{1/3}` | Smoke seeds `ζ=0` / `0.05` do not close Q-Fe1. Do not plant literature Fe moments as closed physics. Hodge MH-06 remains unpolarized 4s `Z=2` |
| **Q-Fe2** | Production mass stays `1836.15267343`. Phase 1 Fe mass stays `55.845 × 1836.15267343` in the Phase 1 context | Using those numbers in smokes does not close the constant-source ticket |
| **Q-Fe3** | Hodge `r_s≈2.1169` may seed `n` only | Density seed is not spin occupancy. Q-Fe3 stays OPEN |
| **Q-N1** | Continuum Parquet `s/t/u` may use 676 channel names only | Finite smoke bubbles do not close the jellium-bubble definition. Device GE forbidden |
| **Q-WT1** | Reject `q=0`. Apply `q_floor`. WT stays diagnostic, projection off | A WT residual drop does not close Q-WT1, Goldstone, or current conservation |
| **Q-EP1** | Default remains Migdal on the electron window, `K_ep=0` | dual-ω is recorded only. Recording it does not close Q-EP1. Do not mix electron and ion ω windows |

`k_{Fσ}` must not be taken from unpolarized `fermi_wavevector_from_rs`. Charge constants `W_ζ`, Coulomb softening `0.01`, and `(3/(2π))·(7/40)` stay out of spin inputs.

A later change of any held smoke input still leaves the matching Q item OPEN until a separate directive records it.

---

## 3. Residual and convergence criteria

Residuals stay on separate labels. Merging them into one convergence number is forbidden. `"n/a"` is not numeric `0`.

| Residual | Owner / label | Pass / record rule | Forbidden reading |
|----------|---------------|--------------------|-------------------|
| `r_mix_G` | `HEDIN_SK_BASELINE`, `α=0.35` | Finite Mix residual on `G`. Hedin log records Mix and `r_schur=n/a` | PHYSICS SC, Moriya `λ` closure, Kim–Moriya agreement |
| `r_mix_D` | `HEDIN_SK_BASELINE`, `α=0.35` | Finite Mix residual on ion `D`. Not merged with `r_mix_G` into one score | Same as `r_mix_G` |
| `r_schur` | `SMOKE_OUTER_PARQUET`, `α=1.0` | Algebraic smoke gate `r_schur < 1e-8`. Hedin track keeps `r_schur=n/a` | SC. `r_schur~1e-15` or `r_schur=0` is a machine residual |
| `r_parquet_axb` | `SMOKE_OUTER_PARQUET`, `α=1.0` | Algebraic `AX=B` residual. Parquet log keeps `r_mix_G=n/a` | Parquet SC |
| Q-μ1–Q-μ7 | KK ladder pre-block | Evaluation-point `ω≈μ` block, `δ_μ=0.05`. `q=0` rejected first | Full low-T ladder physics pass |
| Full low-T ladder | Not passed | Would be a later `80→0` K precision / path audit | Not claimed by Q-μ or by S6 CTest |

S5–S8 recorded values remain engineering records:

| Track | Recorded residuals |
|-------|--------------------|
| Hedin `λ=1`, `ζ=0.05` | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur=n/a` |
| Parquet `λ=1`, `ζ=0.05` | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G=n/a` |

Non-merging rule:

1. Do not add Mix residuals to algebraic residuals.
2. Do not treat `"n/a"` as `0`.
3. Do not raise `physics_sc_claimed` from any residual, including a small `r_schur`.
4. Do not treat Q-μ pre-block passage as a full low-T ladder pass.
5. `HEDIN_SK_BASELINE` and `SMOKE_OUTER_PARQUET` stay cross-unlabeled.

`ConvergenceStamp` has no setter for `physics_sc_claimed`. Held value remains `false`.

---

## 4. Fact / Inference / Proposal

**Fact.** This file specifies input handling and residual criteria. Q-Fe1, Q-Fe2, Q-Fe3, Q-N1, Q-WT1, and Q-EP1 remain OPEN. Current smoke seeds stay parameters only. Residuals `r_mix_G`, `r_mix_D`, `r_schur`, and `r_parquet_axb` stay unmerged. Q-μ1–Q-μ7 remain a pre-block, not a full low-T ladder pass. `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. `dualres_reads=0`. Keldysh dirty porcelain observed **48**. Dual-Res seal held. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh.

**Inference.** Holding inputs as parameters keeps Fe occupancy, mass-source, density-seed, Parquet definition, WT `q=0`, and dual-ω questions from being closed by smoke defaults. Residual separation keeps Mix, algebraic, and pre-block records from being read as SC or as a full ladder pass.

**Proposal.** Keep the named Q items OPEN. Keep residual labels separate. Do not promote smoke residuals. Do not treat Q-μ as a full low-T ladder pass. Do not repair Keldysh. Do not push this branch from this criteria note.

---

## 5. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Q-Fe1 / Q-Fe2 / Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1 close.
- Q-μ pre-block is not a full low-T ladder physics pass.
- `r_schur=0` or `r_schur ~ 1e-15` is not SC.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- AUTH-K1–AUTH-K12 remain OPEN. T3 remains HELD / NON-APPROVED.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
