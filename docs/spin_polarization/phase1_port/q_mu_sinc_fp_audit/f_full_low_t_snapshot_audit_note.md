# F-full low-T snapshot audit

**Status:** `Q_MU_F_FULL_LOW_T_SNAPSHOT_AUDIT`. **Documentation only.** Records an out-of-repository F-full snapshot of production `Re χ` on the named low-`T` collection. No code, test, data, figure, quadrature, or spin-polarized RG kernel is changed. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`root_cause_and_re_chi_scope_note.md`](root_cause_and_re_chi_scope_note.md) · [`f_full_production_transition_note.md`](f_full_production_transition_note.md) · [`stage2_run_note.md`](stage2_run_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-25<br>
**Baseline HEAD (parent / pre-commit):** `f49500b5d91538b3d7183e04284645d61e8be93d`

---

## 1. Result

- **474 out-of-repository F-full snapshots are finite.** No row is NaN or Inf.
- **At `τ>0`, production F-full `Re χ` matches the independent reference to `2.087e-14`.** Against the frozen interval-`h` rung, the same `τ>0` collection differs by up to `5.786e-2`.
- **`Im χ` and `τ=0` `Re χ` are bit-identical** to one quarter of the frozen rung and to the frozen rung.
- **Sub-80 K rows are `not_established` diagnostic snapshots only.** They are not a `T_min` pass or fail.
- **This note does not set `T_min`, lift Q-μ HOLD, promote a row, adopt Q2, Q4, Option B, or the ion `fd_only` draft, or authorize a quadrature edit.** Option C stays flag only. Spin-RG integration remains NO-GO.

---

## 2. 474-row out-of-repository snapshot summary

The collection used production `evaluate_lindhard` (F-full `Re χ` at `τ>0`) and the frozen Fp64 rung, linked and run outside the repository. Numbers below are the recorded snapshot summary.

| Item | Recorded |
|------|----------|
| Snapshot rows | 474 |
| Finite rows | 474 / 474 |
| NaN / Inf rows | 0 |
| `τ>0` worst `|Re χ_F-full − Re χ_ref|` | `2.087e-14` |
| `τ>0` worst `|Re χ_F-full − Re χ_legacy h|` | `5.786e-2` |
| `Im χ` versus one quarter of the frozen rung | bit-identical; worst absolute difference `0` |
| `Re χ` at `τ=0` versus the frozen rung | bit-identical; worst absolute difference `0` |

All 474 rows remain `allow_promote=0` and non-promoting. `T_min` stays `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`.

---

## 3. Stage 2 sample

Production F-full. `q̄=0.50`, `ω̄=0.30`, `ζ=0.05`, `γ=1`. Finite = yes on every printed row. NaN / Inf = no.

### 3.1 Electron majority

| `T` (K) | Tag | `Re χ` F-full | `Im χ` | `|F-full−ref|` | `|F-full−legacy h|` | `ΔRe χ` vs `T=0` |
|---------|-----|---------------|--------|----------------|---------------------|------------------|
| 2450 | not_established | `-0.88120099090175608` | `-0.47123889803846902` | `7.8e-16` | `2.033e-04` | `2.034e-04` |
| 90 | not_established | `-0.88140406754078893` | `-0.47123889803846902` | `1.4e-15` | `2.737e-07` | `2.737e-07` |
| 80 | boundary, not_established | `-0.88140412498879028` | `-0.47123889803846902` | `6.7e-16` | `2.163e-07` | `2.163e-07` |
| 1 | sub-80 diagnostic, not_established | `-0.88140434122910050` | `-0.47123889803846902` | `1.2e-15` | `3.379e-11` | `3.379e-11` |
| 0 | `T=0` baseline, not_established | `-0.88140434126289324` | `-0.47123889803846902` | `0` | `0` | `0` |

The 1 K row is tagged `not_established` diagnostic only. It does not convert a historically `not_run` sub-80 K electron temperature into a pass or a fail.

### 3.2 Ion, `γ=1`, 1 K versus 0 K

At 1 K, ion `γ=1` `Re χ` is `-0.79841269428134942`. Versus 0 K, `ΔRe χ = +0.0830`. The 1 K row is `not_established` diagnostic only. This snapshot does not re-score Stage 3. The ion 1 K → 0 K reversal remains present in production F-full.

---

## 4. Out-of-repository suites, CTest, and the ladder log

Recorded at this HEAD, out of repository, test sources unchanged:

| Check | Recorded |
|-------|----------|
| OFF Release binaries, scratch cwd | 26/26 pass |
| ON Release binaries, scratch cwd | 39/39 pass |
| `test_phase1_kk_precision_ladder` stdout sha256 | `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

CTest itself was not invoked. Several tests set `WORKING_DIRECTORY` to the repository root and would write `output/` there, including `simulator/output/`. Binaries were run from a scratch directory instead. A passing suite is not a `T_min` and not a PHYSICS PASS. The ladder log still describes the legacy grid.

---

## 5. Deferred unnamed derived plasma grids

Existing Q-μ notes do not name an `(r_s, T, q, ω)` derived `ε` / RPA / `S(q)` / plasmon grid for the Q-μ low-`T` χ sweep. Those derived plasma observables were not invented and are deferred. Chi-derived summaries that need only the named reduced samples (`Re χ(T)−Re χ(0)`, finiteness) are the ones recorded here.

---

## 6. Spin-RG remains NO-GO

**Present disposition: no-go.** This note does not integrate CS-RG, does not enable CS one-loop, and does not modify spin-polarized RG kernels. Q-μ HOLD, unset `T_min`, OPEN Q-N1 / Q-WT1 / Q-EP1, and OPEN AUTH-K4 / AUTH-K5 / AUTH-K7 remain in force. The checklist in [`root_cause_and_re_chi_scope_note.md`](root_cause_and_re_chi_scope_note.md) §4 still governs. F-full reference agreement on this named collection is a snapshot of current production. It is not a CS-RG go.

---

## 7. Guards

| Item | Value |
|------|-------|
| Locked ZetaRPA weights, `evaluate_lindhard` signature, `CausalPrimitives.hpp` | Unchanged. Four-argument signature. `CausalPrimitives.hpp` sha256 `cff6ae5010ca746cf8a13790bd739350ad65367326d3755a542dcc37d8ec5f3f` |
| Q2, Q4, Option B, ion `fd_only` draft | Not adopted |
| Option C | Flag only |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Suites | OFF 26/26 and ON 39/39, direct out-of-repository binary runs |
| Ladder log | Byte-identical, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |
| Keldysh HEAD / dirty porcelain, re-observed | `47344781cb2c8ea90231818421898e8aa69b6ce6` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |
| Spin-RG integration | NO-GO |

---

## 8. Fact / Inference / Proposal

**Fact.** At the snapshot collection, HEAD was `f49500b5d91538b3d7183e04284645d61e8be93d` on `feat/lindhard-phase1-port`, parent `b1488439bfceb071396d6d7f6b67644dc8b45c62`. 474 production F-full snapshots are finite, with no NaN or Inf. On that collection, F-full `Re χ` at `τ>0` matches the independent reference to `2.087e-14`, while the frozen `h` rung still differs by up to `5.786e-2`. `Im χ` and `τ=0` `Re χ` remain bit-identical. Stage 2 majority rows at 2450, 90, 80, 1, and 0 K are recorded above. Ion `γ=1` at 1 K has `Re χ` `-0.79841269428134942` and `ΔRe χ = +0.0830` versus 0 K. Sub-80 K rows are tagged `not_established` diagnostic only. OFF 26/26 and ON 39/39 passed as direct binary runs. CTest was not invoked, so `simulator/output/` was not written by that collection. Ladder log sha256 is unchanged. The Q-μ low-`T` derived plasma grid is unnamed and deferred. Keldysh HEAD is `47344781cb2c8ea90231818421898e8aa69b6ce6` with dirty porcelain 46 versus lock 49. Dual-Res seal matched.

**Inference.** Interval-`h` low-`T` failures still describe the frozen former kernel. F-full reference agreement on this named collection is a snapshot of current production, not a `T_min` and not a lift of Q-μ HOLD. Sub-80 K diagnostic values do not convert those temperatures from historically `not_run` floor rows into passes. Absence of a named derived plasma grid on the Q-μ sweep means `ε` / RPA / `S(q)` / plasmon were not snapshotted there. Spin-RG Hedin–Parquet integration remains blocked by Q-μ HOLD, unset `T_min`, and the standing No-Go checklist.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Keep `allow_promote=0` and `physics_sc_claimed=false`. Do not edit quadrature, frozen tolerances, spin-polarized RG kernels, or `evaluate_lindhard`. Keep Option C, flag only. Do not adopt Q2, Q4, Option B, or the ion `fd_only` draft. Do not treat these snapshots as a floor, a promote, or a spin-RG go. Any later derived plasma snapshot on the Q-μ low-`T` sweep needs a named `(r_s, T, q, ω)` grid in its own directive. Do not push this branch.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not approve a quadrature edit, an ion run, a promoting sub-80 K run, or CS-RG integration.
- Does not re-score earlier interval-`h` runs.
- Does not invent a derived plasma grid that the notes do not name.
- Does not adopt Q2, Q4, Option B, or the ion `fd_only` draft.
- Does not close Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, or AUTH-K7.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md`, `governance_lock.md`, the Stage 0 card, or `KkFloorDiagnostic.*`.
- Does not push this branch.
