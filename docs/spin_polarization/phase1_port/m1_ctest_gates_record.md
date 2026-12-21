# Phase 1 port — M1 CTest gates and `λ=0` smoke record

**Status:** Engineering record of the M1 CTest / `λ=0` smoke slice. Not a PHYSICS / SC promotion.  
**Parents:** [`README.md`](README.md) · [`roadmap.md`](roadmap.md) · [`governance_lock.md`](governance_lock.md) · [`open_questions.md`](open_questions.md)  
**Branch:** `feat/lindhard-phase1-port`  
**Anchor:** `ddcc132c37b9970d01c8409964bb3873f8cb06cd`  
**Authored:** 2026-12-21

---

## 0. Scope of this record

This file records the M1 gates that ran after the header/skeleton pass: `Phase1LabelFirewall`, `Phase1ChannelIsolation`, `Phase1DxEqCFallback`, and `Phase1InteractionOnSmoke` (including `λ=0` restoration).

`MOSAIQ_LINDHARD_BUILD_PHASE1` remains **OFF** by default. `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. Production `ion_mass_ratio` remains `1836.15267343`. The public bridge `simulator/include/mosaiq_lindhard/` and the `evaluate_lindhard` signature are unchanged.

M2 (`Phase1KkPrecisionLadder`) and M3 (full Hedin / Parquet smokes) are outside this record.

---

## 1. Branch and build contract

| Item | Value |
|------|-------|
| Branch | `feat/lindhard-phase1-port` |
| Anchor / parent | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Language | C++20 (`-std=c++20`) |
| Warnings | `-Wall -Wextra -Wpedantic -Werror` |
| Assertions | Phase 1 library and Phase 1 tests compile with `-UNDEBUG` |
| Default CMake | `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` |
| Phase 1 ON | Local verification only. `AS_SUBPROJECT` + Phase 1 ON is rejected |
| Header smoke TU | `simulator/src/lindhard/phase1/phase1_header_smoke.cpp` |

Phase 1 paths:

- `simulator/include/mosaiq/lindhard/phase1/`
- `simulator/src/lindhard/phase1/`
- `simulator/tests/phase1/`

---

## 2. CTest results

Observed on 2026-12-21.

| Configuration | Count | Result |
|---------------|-------|--------|
| `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` | 25 | **25/25 passed** |
| `MOSAIQ_LINDHARD_BUILD_PHASE1=ON` | 29 | **29/29 passed** |

ON adds four gates. The existing 25 names and expected values are unchanged.

| # | Gate | Result |
|---|------|--------|
| 26 | `Phase1LabelFirewall` | Passed. `physics_sc_claimed=0` |
| 27 | `Phase1ChannelIsolation` | Passed. `physics_sc_claimed=0` |
| 28 | `Phase1DxEqCFallback` | Passed. `physics_sc_claimed=0` |
| 29 | `Phase1InteractionOnSmoke` | Passed. `physics_sc_claimed=0` |

---

## 3. Verified contracts

### 3.1 Label firewall

- `HEDIN_SK_BASELINE` uses `alpha=0.35` and records the Mix residual. The log field is `r_schur=n/a`.
- `SMOKE_OUTER_PARQUET` uses `alpha=1.0` and records algebraic `r_schur` only. The log field is `r_mix_G=n/a`.
- `PHYSICS_SC` has no setter. `physics_sc_claimed` remains `false`.
- Smoke logs emit `physics_sc_claimed=0`. The string `PHYSICS PASS` is rejected.
- An algebraic `r_schur ~ 1e-15` is a smoke residual. It is not an SC residual.

### 3.2 Channel isolation

- `make_phase1_field(8)` is rejected.
- `TwoTimeContour` remains a type-only marker. Stepper calls are rejected.
- The Phase 1 transverse path uses the Stage 3 bare bubble only. Charge-only RPA helpers are not invoked on that path.
- Continuum default `norb=1` is accepted.

### 3.3 `DX=C` fallback

Allowed inverse: linear solve only. No explicit `D^{-1}`, no `(I-K)^{-1}`, no `log-det` / SDet claim.

| Case | Observation |
|------|-------------|
| Analytic `N_e=2`, `N_p=1` | `D=[2]`, `X=C/D`, `Ã=[[1.5,-0.5],[-0.5,2.5]]`. LDLT. `r_dx` and `r_schur` below `1e-13` |
| Sub-threshold LDLT pivot | Symmetric `D` with first pivot `1e-16`. LDLT fails. LU succeeds |
| Singular `D=0`, `eta=0` | Throws |
| Singular `D=0`, `eta>0` | Finite `X`. Per-block `eta_e` and `eta_i` stay distinct |
| Langreth cell | `D^K=0.3`. `X^K` satisfies `D^R X^K = C^K - D^K X^A` |

`r_dx` / `r_schur` stay separate from Mix / SC. Mix residual and `r_schur` are not merged into one number.

### 3.4 Interaction-on smoke and `λ=0` restoration

Phase 1 Fe context: `M_Fe/m_e = 55.845 × 1836.15267343 = 102539.94604769835 ≈ 1.0254e5`. Production hydrogen ratio `1836.15267343` is untouched. Hodge bcc Fe `r_s≈2.1169` is a density seed only. `k_{Fσ}=(6π² n_σ)^{1/3}`.

Sample: `q_bar=0.50`, `omega_bar=0.30`. Charge coupling `0.40`. Spin coupling `0.20`. Polarization seeds `ζ=0` and `ζ=0.05`.

| `λ` | Observation |
|-----|-------------|
| `λ=0` | `W=0`, `Sigma=0`, `G=G_0` on both unpolarized and polarized seeds |
| `λ>0` | Charge scale is `λ v`. Spin scale is `λ I`. Couplings stay separate. `||W||` increases with `λ` |

Interaction logs use `HEDIN_SK_BASELINE`, `dual_used=0`, and `physics_sc_claimed=0`. The stage ledger records `P, W, Mix` names. That ledger is a smoke record, not a closed Hedin SC loop.

---

## 4. Locks reconfirmed with this slice

| Guard | Observation |
|-------|-------------|
| Lindhard branch / anchor | `feat/lindhard-phase1-port` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | Requested `b6a6be91da0430a487e3dbe306dab7888469d7fe`. Local observed `origin/main` `ba90e76d2c3f5735cab541086a2921644c13361f` |
| Keldysh working tree | Read-only. Dirty porcelain count **47** |
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime | `0o444` (`-r--r--r--`), `2026-11-18 23:03:58 KST` |
| `lindhard_jellium_dual_used` | `0` |
| `physics_sc_claimed` | `false` |
| Production ion mass | `1836.15267343` |
| Public `evaluate_lindhard` | Four-argument signature unchanged |

Reference truth for Keldysh remains **`b6a6be91` plus the sealed Dual-Res**. Local `ba90e76` and the dirty tree do not replace that checkpoint.

---

## 5. Open AUTH tickets

AUTH-K1–AUTH-K12 remain **OPEN**. Live definitions live in [`open_questions.md`](open_questions.md). `lindhard_jellium_dual_used=1` is a permanent non-equivalence guard, not an AUTH ticket. Held values stay `lindhard_jellium_dual_used=0` and `dualres_reads=0`.

| ID | Item | Status |
|----|------|--------|
| AUTH-K1 | External contract and artifact boundary changes | OPEN |
| AUTH-K2 | Lifecycle changes beyond read-only inspection for the sealed Dual-Res artifact | OPEN |
| AUTH-K3 | Explicit external ingest of Lindhard outputs or smokes into Keldysh; no direct source injection | OPEN |
| AUTH-K4 | Spin-channel ownership changes for Keldysh `chi_spin_retarded` | OPEN |
| AUTH-K5 | Opening Keldysh `spin_polarized=1` and KBE `n_spin=1` | OPEN |
| AUTH-K6 | Explicit external comparison or benchmark contracts between `Π₄` / 676 and Lindhard smokes | OPEN |
| AUTH-K7 | Spin-block `spin_degeneracy=2` reapplication policy changes | OPEN |
| AUTH-K8 | Top-level PHYSICS PASS / `gaps_closed` / `production_d_pi_closed_claimed` promotion | OPEN |
| AUTH-K9 | Initiating `src/quarkyon/` or Doc 30 modules | OPEN |
| AUTH-K10 | Initiating Doc 31 propagator transfer or Hodge embed | OPEN |
| AUTH-K11 | Artifact / schema manifest exchange for external contract verification; excludes direct CMake linking of Phase 1 headers into Keldysh | OPEN |
| AUTH-K12 | New AUTH-gated live runs beyond the sealed `0o444` artifact | OPEN |

A smoke pass does not close a ticket. Intra-Lindhard records stay design-possible without Keldysh AUTH.

---

## 6. Exclusions

This slice does not:

- Modify, commit, or push `MosaiQ-Keldysh`
- Open, rewrite, chmod, or reseal Dual-Res
- Set `lindhard_jellium_dual_used` to 1
- Raise `physics_sc_claimed`, `parquet_sc_claimed`, or `a5_sc_complete`
- Claim PHYSICS PASS, Hedin SC, Parquet SC, or Transfer land
- Port 676 Device Outer, create `src/quarkyon/`, or add a Wigner–Moyal time axis
- Lock `norb==8`
- Widen `evaluate_lindhard` or edit `simulator/include/mosaiq_lindhard/`
- Change production `ion_mass_ratio=1836.15267343`
- Merge into or push `main`
- Stage `scripts/__pycache__/` or `simulator/output/`
- Open M2 KK ladder gates or M3 full Hedin / Parquet smokes
- Use SDet / `log-det` / an explicit inverse as a Phase 1 pass condition

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`.
- `physics_sc_claimed=false`.
- M1 gate passage is an engineering smoke record. It is not Stage 0–5 completion, a GitHub Release, Zenodo, or Keldysh AUTH.
