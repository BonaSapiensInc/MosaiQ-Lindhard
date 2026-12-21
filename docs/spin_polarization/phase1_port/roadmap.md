# Phase 1 port — roadmap (M0–M4)

**Status:** Design-Only. Milestone passage is not an implementation authorization and is not a PHYSICS / SC promotion.  
**Parents:** [`README.md`](README.md) · [`governance_lock.md`](governance_lock.md) · [`grok_port_report.md`](grok_port_report.md)  
**Branch:** `feat/lindhard-phase1-port` (not created). Anchor `ddcc132`.  
**Authored:** 2026-12-21

---

## 0. Milestones at a glance

| ID | Name | Included steps | Default CMake | Promotion |
|----|------|----------------|---------------|-----------|
| **M0** | Document and lock freeze | S1 preparation (this document set) | Unchanged | None |
| **M1** | Skeleton · `DX=C` · `λ=0` | S1–S5 | `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF` by default | None |
| **M2** | KK precision ladder | S6 | Phase 1 ON is local verification only | None |
| **M3** | Hedin / Parquet smokes | S7–S8 | Same | None. Label separation held |
| **M4** | Regression and non-promotion freeze | Existing 25 + Phase 1 tests, Dual-Res reconfirm | Default may remain OFF | `PHYSICS_SC` always false |

M4 completion is an engineering record that “the port smokes reproduce.” It is independent of a Stage 0–5 completion declaration, GitHub Release, Zenodo, and Keldysh AUTH.

---

## 1. M0 — document and lock freeze

**Do.**

- Keep the six documents in this directory as the lock ledger.
- Preserve anchors, seals, and non-claims in [`grok_port_report.md`](grok_port_report.md) and [`governance_lock.md`](governance_lock.md). AUTH-K1–K12 live definitions are owned by [`open_questions.md`](open_questions.md).
- The KK limb convention is owned by [`kk_precision_ladder.md`](kk_precision_ladder.md). The report’s draft `double limb[4]` is superseded by that convention.

**Do not.** Create the branch, write `src/`, write to Keldysh, or operate on Dual-Res beyond re-hashing.

**Exit.** The six documents exist, and Dual-Res sha256 `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, mode `0o444`, mtime `2026-11-18 23:03:58 KST` are unchanged.

---

## 2. M1 — skeleton, `DX=C`, `λ=0`

**Do.** (only after an implementation directive)

- Branch `feat/lindhard-phase1-port` from `ddcc132`.
- Paths: `simulator/include/mosaiq/lindhard/phase1/`, `simulator/src/lindhard/phase1/`, `simulator/tests/phase1/`.
- The public bridge `simulator/include/mosaiq_lindhard/` stays unchanged. Do not expose Phase 1 to an `AS_SUBPROJECT` parent.
- `Phase1Guards`, `ConvergenceStamp`, `TriadSpan`, `HedinKernelView`, `KbeBoundary`, `FeJelliumState`.
- `DxEqC`: LDLT → LU fallback, `η` shield, `||DX−C||` residual. No explicit inverse API.
- At `λ=0`: `W=0`, `Σ=0`, `G=G₀`.

**Gates.**

| Gate | Pass | Fail |
|------|------|------|
| `Phase1DxEqCFallback` | Analytic `2×1` fixture to `1e-13`; LU after LDLT failure; singular `D` finite after `η`; Langreth `X^K` | LU not attempted; singular case passed with `η=0`; SDet used as a pass condition |
| `Phase1ChannelIsolation` | Transverse path does not call Coulomb/Zeta | `norb==8` allowed; TwoTime stepper allowed |
| `Phase1InteractionOnSmoke` (`λ=0` portion) | `W=Σ=0`, Fe mass, `g_s` applied once | Hydrogen mass; `evaluate_lindhard` widened |
| Existing 25 CTest cases | All pass with Phase 1 OFF | Kernel / Stage 0–5 expected values change |

**Exit.** M1 gates pass and the existing 25 remain. `physics_sc_claimed=0`.

---

## 3. M2 — KK precision ladder

**Do.** Add an audit path only, under the convention in [`kk_precision_ladder.md`](kk_precision_ladder.md). Production `evaluate_lindhard` remains FP64 on the existing path.

**Gate `Phase1KkPrecisionLadder`.**

- Required keys of schema `lindhard.phase1.kk_ladder.v1`.
- Per-species `path_tag`: `fd_only` / `pole_only` / `mixed`.
- Ladder `80→40→20→10→4→1→T→0` K. Majority, minority, and ion recorded separately.
- `allow_promote=0`. An auto-promote attempt fails the gate.
- FP256→FP64 downcast: ULP, overflow, underflow, `fallback_flag`.
- Samples near `ω≈μ` are excluded from the default sweep mesh under the measured pre-block rule in [`q_mu_preblock_record.md`](q_mu_preblock_record.md), and the exclusion is logged.
- The first-run `t0_delta` is a **measured baseline**. Do not plant a fake expected value before measurement.
- Keep the existing unpolarized-electron `T0LimitTest` regression. Do not copy its tolerance onto ion rows.

**Exit.** Ladder logs exist, and the production FP64 path does not contradict the Stage 0 card. Precision failure is recorded as `PRECISION_HOLD` and is not hidden.

---

## 4. M3 — Hedin baseline and Parquet smoke

The two tracks use **different CTest cases, different labels, and different residuals**.

| Track | mix | Residual inspected | Label | Meaning of smoke pass |
|-------|-----|--------------------|-------|------------------------|
| SK Hedin | `α=0.35` | Mix `r_G`, `r_D` | `HEDIN_SK_BASELINE` | Damped iteration is finite; `λ=0` restoration holds |
| Outer/Parquet | `α=1.0` | Algebraic `r_schur`, `r_parquet_axb` | `SMOKE_OUTER_PARQUET` | `DX=C` / channel GE residual |

Reference numbers (Keldysh 22_29, read-only): `r_schur≈2.44×10^{-15}` and `r_G≈0.154` coexisted in one run. The former is an algebraic residual; the latter is an SC residual.

**Defaults (M3).** CS `tree_level_stub`. WT projection off (diagnostic only). Migdal `K_ep=0`. `EP_W` / `EP_D` / Parquet / CS one-loop are opt-in and are not the M3 default path. The Parquet smoke is enabled only at S8.

**Gates.**

- `Phase1LabelFirewall`: neither track can set `physics_sc_claimed` to true.
- Hedin run logs record `r_schur=n/a` or a separate field. Parquet run logs do not treat Mix as SC.
- `r_schur<1e-8` is the smoke algebraic gate. Values near `1e-15` are recorded numbers, not promotion keys.

**Exit.** The two labels are separated in the logs, and a smoke pass does not produce SC wording.

---

## 5. M4 — regression and non-promotion freeze

**Do.**

1. Phase 1 OFF: existing `ctest` 25/25.
2. Phase 1 ON: 25 + Phase 1 tests.
3. Reconfirm Dual-Res sha / mode / mtime (read only).
4. Confirm the Keldysh working tree was not dirtied by this port.
5. Logs show `physics_sc_claimed=0`, `lindhard_jellium_dual_used=0`.

**Exit.** All five hold. The M4 record keeps the non-claims in [`README.md`](README.md).

---

## 6. Gate list

| Gate ID | Milestone | Kind |
|---------|-----------|------|
| `GOV_DUALRES_RO` | M0, M4 | Dual-Res seal |
| `GOV_KELDYSH_RO` | M0, M4 | Keldysh read-only |
| `GOV_DUAL_USED_0` | Entire track | `lindhard_jellium_dual_used=0` |
| `Phase1LabelFirewall` | M1, M3 | Label firewall |
| `Phase1DxEqCFallback` | M1 | `DX=C` |
| `Phase1ChannelIsolation` | M1 | Channels · `norb` · boundary |
| `Phase1InteractionOnSmoke` | M1, M3 | `λ` continuation |
| `Phase1KkPrecisionLadder` | M2 | KK ladder |
| Existing 25 CTest cases | M1–M4 | Production · Stage 0–5 regression |
| `NO_PHYSICS_SC` | Entire track | `PHYSICS_SC` always false |

A failed gate does not open the next milestone. Do not relax tolerances to force a pass.

---

## 7. Promotion rules

Promotion is **the act of raising a label**. Only the records below are allowed. Everything else is forbidden.

### 7.1 Allowed records

- Smoke pass → `ok=1` on that smoke’s label.
- Algebraic `r_schur` record → `SMOKE_OUTER_PARQUET` engineering residual.
- Mix residual record → `HEDIN_SK_BASELINE` iteration residual.
- KK ladder measurement → schema v1 log. The first measurement is the baseline.

### 7.2 Forbidden promotions

| Observation | Label that must not be raised |
|-------------|-------------------------------|
| `r_schur ~ 1e-15` | `PHYSICS_SC`, Hedin SC, Parquet SC |
| Decrease of `α=0.35` Mix residual | `PHYSICS_SC`, PHYSICS PASS |
| `α=1.0` smoke pass | SC success of `HEDIN_SK_BASELINE`, Physics SC |
| Decrease of WT `residual_after` | Ward-identity closure, current-conservation proof |
| KK Fp256 audit agreement | Change of production default precision, auto-promote authorization |
| Stage 5 SCR Exit held | SC / spontaneous ferromagnetism of this port |
| Reproduction of unpolarized Hodge Fe `r_s` | Closure of the Spin-Polarized Fe baseline |
| This port’s smokes | Filling Keldysh `chi_spin_retarded`, `spin_polarized=1` |

### 7.3 Promotions that require AUTH

Any promotion that touches Keldysh slots, Dual-Res lifecycle, external contracts, or PHYSICS stamps is not attempted until the matching AUTH-K1–K12 ticket in [`open_questions.md`](open_questions.md) closes. `lindhard_jellium_dual_used=1` is a permanent non-equivalence guard and is not an AUTH close. Intra-Lindhard smoke records are design-possible without Keldysh AUTH; AUTH becomes required the moment those results enter an external contract, a Keldysh ingest, or a Keldysh physics slot.

### 7.4 Default CMake

`MOSAIQ_LINDHARD_BUILD_PHASE1` defaults to **OFF**. ON is for local port verification. The production CLI default path and the existing 25 tests must remain identical with the flag OFF.

---

## 8. Order when an implementation directive exists

Same as S1→S8 in [`README.md`](README.md) §2. This roadmap only locks that order as milestones, gates, and promotion rules. Without a directive, work stops at M0.
