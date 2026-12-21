# Phase 1 port — Q-N1 continuum Parquet definition boundary review

**Status:** `Q_N1_REVIEW_OPEN`. Definition-boundary review of continuum Parquet `s/t/u`. `claim: plausibility_only`. Q-N1 remains OPEN. Not Parquet SC. Not a 676 Outer port. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`open_questions.md`](open_questions.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md) · [`m3_hedin_parquet_smoke_record.md`](m3_hedin_parquet_smoke_record.md) · [`q_fe1_fe3_seed_boundary_review.md`](q_fe1_fe3_seed_boundary_review.md)  
**Authored:** 2026-12-21

---

## 0. Review header

| Field | Value |
|-------|-------|
| `review_id` | `Q-N1-CONTINUUM-PARQUET-BOUNDARY-REVIEW-001` |
| Live ticket | Q-N1. Jellium-bubble definition of continuum Parquet `s/t/u` |
| Live owner | [`open_questions.md`](open_questions.md) §3. Left unedited |
| `status` | `Q_N1_REVIEW_OPEN` |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |
| Q-N1 | OPEN |

This packet records why the S8 `SMOKE_OUTER_PARQUET` algebraic residuals are not a Q-N1 close. Live Q-N1 text stays owned by [`open_questions.md`](open_questions.md). This review does not edit that ledger.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this review | `df253c4b1b542bf6427415c061811690876feaa0` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Keldysh dirty porcelain | **49**. Untracked `artifacts/22_38_d5_live_work/`. Read-only. Not reverted, cleaned, or overwritten |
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
| AUTH-K1 / AUTH-K11 | CLOSED within approved T1 boundary / manifest scope |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE` |
| T2 AUTH-K4 / K5 / K7 | OPEN |
| T3 AUTH-K2 / K6 / K8 / K9 / K10 / K12 | `HELD` / `NON-APPROVED` / OPEN |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Why Q-N1 remains OPEN and distinct from the Parquet smoke

| Holding | Current record | Why this is not Q-N1 close |
|---------|----------------|----------------------------|
| Live question | Jellium-bubble definition of continuum Parquet `s/t/u` | The ticket asks for the bubble definition. A finite smoke pass does not supply that definition |
| Channel-name rule | Take 676 channel names only. Device GE is forbidden | Naming `s/t/u` after 676 channels is not a Device Outer port and not a definition close |
| Smoke label | `SMOKE_OUTER_PARQUET`, `α=1.0` | Engineering smoke. Cross-unlabeled from `HEDIN_SK_BASELINE` |
| Continuum bubbles | Finite scalar `s/t/u` bubbles on Fe jellium, per-channel `DX=C` | Continuum `s/t/u` here are channel names plus scalar bubbles. They are not a jellium-bubble definition |
| `r_schur` | `0` | Algebraic `DX=C` / Schur machine residual. `r_schur < 1e-8` is the smoke gate. `r_schur=0` is not SC |
| `r_parquet_axb` | `5.5511151231257827e-17` | Algebraic Parquet `AX=B` residual. Not Parquet SC and not a Kim–Moriya match |
| `r_mix_G` | `"n/a"` on the Parquet track | String preserved. Not numeric `0`. Mix is not recorded on this track |
| Sample point | `q_bar=0.50`, `omega_bar=0.30`, `ζ=0.05` | Out-of-grid engineering record. `outside SCR control` |

The S5–S8 regression re-run kept those Parquet numbers as engineering records. Gate 4 PASS is residual hygiene. It is not Q-N1 close, not Parquet SC, and not Kim–Moriya agreement.

---

## 3. Unmerged residuals, `"n/a"` strings, and forbidden equivalence

| Field | Holding |
|-------|---------|
| Hedin Mix | `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur="n/a"`. Unmerged |
| Parquet algebraic | `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G="n/a"`. Unmerged |
| `"n/a"` | String preserved. Not numeric `0` |
| Merging | Forbidden. Mix residuals are not added to algebraic residuals |
| `norb` | Continuum default `phase1_default_norb=1`. `norb==8` construction rejected |
| 676 Outer | No 676 Device Outer port. `forbidden_device_outer_super=676`. `norb=26` lock-in rejected |
| AUTH-K6 | HELD. No `Π₄` / 676 comparison contract |

Finite smoke bubbles and small algebraic residuals do not create 676 Outer equivalence, `norb==8` equivalence, or a Q-N1 definition.

---

## 4. Remaining physics, residual, and AUTH holds

| ID / hold | Status |
|-----------|--------|
| **Q-N1** | OPEN. Continuum Parquet definition |
| **Q-Fe1** | OPEN. `ζ` / `Δ` / occupancy remain parameters |
| **Q-Fe2** | OPEN. Mass-source ticket |
| **Q-Fe3** | OPEN. Hodge `r_s` is density only |
| **Q-WT1** | OPEN. WT diagnostic. Flooring is not Goldstone or Ward–Takahashi closure |
| **Q-EP1** | OPEN. Migdal, `K_ep=0`. Dual-ω recorded only |
| **Q-μ1–Q-μ7** | Pre-block recorded. HOLD as a full low-T ladder pass |
| AUTH-K3 | OPEN. Unapproved. `DEFERRED_OUT_OF_SCOPE`. No Keldysh ingest |
| T2 | OPEN |
| T3 | HELD / NON-APPROVED |

`physics_sc_claimed` stays `false`. This review does not open `src/` / `tests/` / CMake and does not edit `open_questions.md` or `governance_lock.md`.

---

## 5. Fact / Inference / Proposal

**Fact.** This file records a Q-N1 continuum Parquet definition boundary review. Status is `Q_N1_REVIEW_OPEN`. Claim is `plausibility_only`. Q-N1 remains OPEN. The live question is the jellium-bubble definition of continuum Parquet `s/t/u`, with 676 channel names only and Device GE forbidden. S8 `SMOKE_OUTER_PARQUET` recorded `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, and `r_mix_G="n/a"`. Those numbers stay unmerged algebraic engineering residuals. `"n/a"` stays a string. Continuum `s/t/u` remain channel names plus scalar bubbles. There is no 676 Outer port and no `norb==8` equivalence. Q-Fe1–Q-Fe3, Q-WT1, and Q-EP1 remain OPEN. Q-μ remains HOLD as a full low-T ladder pass. AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD. [`open_questions.md`](open_questions.md) was not edited. `physics_sc_claimed=false`. This review does not open `src/` / `tests/` / CMake. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. No push.

**Inference.** An algebraic smoke can record finite continuum bubbles and machine residuals without defining the jellium bubble named by Q-N1. Taking 676 channel names keeps the continuum labels aligned with existing channel language while Device GE and the 676 Outer loop stay forbidden.

**Proposal.** Keep Q-N1 OPEN. Do not treat `r_schur=0` or `r_parquet_axb=5.5511151231257827e-17` as Parquet SC or as a definition close. Do not merge residuals. Do not treat `"n/a"` as `0`. Do not open a 676 Outer port or a `norb==8` lock. Do not close Q-Fe1–Q-Fe3, Q-WT1, Q-EP1, or Q-μ from this review. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this review.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Q-N1 close.
- `SMOKE_OUTER_PARQUET` passage is not the jellium-bubble definition of continuum Parquet `s/t/u`.
- `r_schur=0` and `r_parquet_axb=5.5511151231257827e-17` are algebraic machine residuals.
- Continuum `s/t/u` are not a 676 Outer port and not `norb==8` equivalence.
- `"n/a"` is not numeric `0`. Residuals stay unmerged.
- Output claim remains `plausibility_only`.
- Q-Fe1–Q-Fe3, Q-WT1, and Q-EP1 remain OPEN. Q-μ pre-block is not a full low-T ladder pass.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
