# Phase 1 port — Kim–Moriya comparison run protocol

**Status:** `PROTOCOL_SPECIFIED`. Pre-execution run protocol for a future separately authorized Kim–Moriya comparison. No run executed by this document. Not a comparison result. Not PHYSICS / SC. Not an AUTH close.  
**Parents:** [`README.md`](README.md) · [`kim_moriya_comparison_procedure.md`](kim_moriya_comparison_procedure.md) · [`kim_moriya_gate_audit_record.md`](kim_moriya_gate_audit_record.md) · [`kim_moriya_comparison_spec.md`](kim_moriya_comparison_spec.md) · [`input_and_residual_criteria.md`](input_and_residual_criteria.md)  
**Authored:** 2026-12-21

---

## 0. Protocol header

| Field | Value |
|-------|-------|
| `protocol_id` | `KM-COMPARISON-RUN-PROTOCOL-001` |
| `status` | `PROTOCOL_SPECIFIED` |
| Comparison run | Not executed by this document |
| Authorization | A later separate directive is required before any run |
| Output claim | `plausibility_only` |
| `physics_sc_claimed` | `false` |

This file specifies how a later authorized comparison run would be set up, labeled, and stopped. It does not execute that run. It does not rewrite the Kim–Moriya verdict or Stage 0–5 Exit rules.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this protocol | `ae19f072f3ce18f7e6e66bad25b7ae125785cbbf` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Prior local observations | `a33c7584ffd1bf0162f5ebee86f7081a70d04d45`, `c661a8c6450a693f4c5ffe38c21665b7ed9866da` |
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

## 2. Input and mesh rules

A later authorized run must apply these rules before any sample is evaluated.

| Rule | Requirement |
|------|-------------|
| `q=0` first reject | Reject `q=0` before any kernel or ladder evaluation. `q=0` is not a comparison sample |
| `q_floor` | After rejection, apply `q_floor`. Stage 0 floor remains `1.0e-4`. Continuum WT uses a floor because the kernel divides by `q` |
| Smoke seeds | Current smoke seeds `q_bar=0.50`, `omega_bar=0.30` remain continuum engineering points. Label them `outside SCR control` unless an explicit SCR window is separately named |
| Explicit SCR window | Moriya SCR is controlled only inside explicit `q_c`, `ω_c`, and small `|ζ|`. A sample inside that named window may carry an SCR-window label. A sample outside it must carry `outside SCR control` |
| Non-SCR labels | Charge defaults `q̄~50` / `ω̄~30` are not Moriya. Do not integrate them and call the result Moriya |
| Held seeds | `ζ=0` / `0.05`, Hodge `r_s≈2.1169` density only, charge / spin couplings `0.40` / `0.20`. These remain parameters. Q-Fe1, Q-Fe2, Q-Fe3 stay OPEN |
| Q-EP1 | Default remains Migdal on the electron window, `K_ep=0`. Do not mix electron and ion ω windows |
| Q-μ | Reject `q=0` first, then apply the `ω≈μ` pre-block with `δ_μ=0.05`. Q-μ passage is not a full low-T ladder pass |

---

## 3. Channel isolation and non-mixing rules

| Channel | Requirement |
|---------|-------------|
| Longitudinal | Same-spin `χ↑`, `χ↓` after per-spin `k_{Fσ}=(6π² n_σ)^{1/3}`. Do not reuse unpolarized `fermi_wavevector_from_rs` as `k_{Fσ}` |
| Transverse | Stage 3 bare static bubble with `Δ` and `f↑−f↓`. Not a wrapper of `evaluate_lindhard` |
| Charge / ion | Charge assembly `P↑+P↓`. Ion block stays charge. `M_Fe/m_e ≈ 1.0254e5` lives only in the Phase 1 context |
| No `g_s` double-count | Stage 1 `g_s` is applied once on charge / `Π₄` assembly. Spin blocks do not reapply `×2` |
| No charge constants on spin | Do not route transverse or spin through charge `{ee,ii,ei}`, Zeta-RPA, Coulomb softening, `W_ζ`, or `(3/(2π))·(7/40)` |

Failure of any isolation rule is a hard stop.

---

## 4. Output and residual schema

A later authorized run must emit residuals on separate fields. Merging them into one Kim–Moriya residual is forbidden.

| Field | Label / owner | Rule |
|-------|---------------|------|
| `r_mix_G` | `HEDIN_SK_BASELINE`, `α=0.35` | Mix residual on `G`. Not a Kim–Moriya score |
| `r_mix_D` | `HEDIN_SK_BASELINE`, `α=0.35` | Mix residual on ion `D`. Not merged with `r_mix_G` |
| `r_schur` | `SMOKE_OUTER_PARQUET`, `α=1.0` | Algebraic residual. Hedin track records `"n/a"` |
| `r_parquet_axb` | `SMOKE_OUTER_PARQUET`, `α=1.0` | Algebraic residual. Parquet Mix field records `"n/a"` |
| `"n/a"` | String | Preserve the JSON / log string `"n/a"`. Not numeric `0` |
| `claim` | Output stamp | `plausibility_only` |
| `physics_sc_claimed` | Guard | Always `false`, including when `r_schur=0` or `r_schur~1e-15` |

Non-merging rules:

1. Do not add Mix residuals to algebraic residuals.
2. Do not treat `"n/a"` as `0`.
3. Do not raise `physics_sc_claimed` from any residual.
4. `HEDIN_SK_BASELINE` and `SMOKE_OUTER_PARQUET` stay cross-unlabeled.
5. Existing S5–S8 values remain engineering records. They are not comparison-run outputs.

The explicit non-claim on every later output is `plausibility_only`. A plausibility label is not Kim–Moriya agreement, not Moriya SCR closure, and not PHYSICS / SC.

---

## 5. Hard stop and AUTH guards

Stop immediately if a later run would do any of the following:

| Guard | Held value |
|-------|------------|
| AUTH-K3 | Remains `DEFERRED_OUT_OF_SCOPE`. No Keldysh slot ingest |
| T2 | AUTH-K4 / AUTH-K5 / AUTH-K7 remain OPEN |
| T3 | AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 remain `HELD` / `NON-APPROVED` |
| `chi_spin_retarded` fill | Forbidden |
| Dual-Res read / open / copy / chmod / reseal / consumption | Forbidden. `dualres_reads=0` |
| Keldysh repair / revert / clean / overwrite | Forbidden |
| Keldysh `src/` injection | Forbidden |
| Direct CMake Phase 1 header linking | Forbidden |
| `lindhard_jellium_dual_used=1` | Forbidden. Held value `0` |
| PHYSICS / SC promotion | Forbidden. `physics_sc_claimed=false` |
| Run without a separate directive | Forbidden. This protocol does not authorize execution |

AUTH-K1 and AUTH-K11 remain closed within T1 boundary / manifest scope. That close does not authorize a comparison run or ingest.

---

## 6. Fact / Inference / Proposal

**Fact.** This file specifies a pre-execution Kim–Moriya comparison run protocol. No run was executed. Input / mesh rules require `q=0` first reject, `q_floor`, smoke seeds labeled `outside SCR control`, and explicit SCR-window versus non-SCR labels. Channel rules isolate longitudinal `k_{Fσ}`, transverse Stage 3 bare static, and charge / ion, with no `g_s` double-count and no charge constants on spin. Output schema keeps `r_mix_G`, `r_mix_D`, `r_schur`, and `r_parquet_axb` unmerged, preserves `"n/a"`, and stamps `plausibility_only`. Hard stops hold AUTH-K3 deferred, T2 OPEN, T3 HELD, no `chi_spin_retarded` fill, no Dual-Res read, no Keldysh repair, and `physics_sc_claimed=false`. Keldysh dirty porcelain observed **49**, with untracked `artifacts/22_38_d5_live_work/`. Dual-Res seal held. `dualres_reads=0`. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh. No push.

**Inference.** A run protocol can lock mesh, channel, residual, and AUTH guards before any comparison numbers exist. Specifying the protocol is distinct from authorizing or executing a run.

**Proposal.** Keep this file as a protocol. Do not execute a comparison until a separate directive exists. Keep AUTH-K3 deferred. Keep T2 OPEN and T3 held. Do not fill `chi_spin_retarded`. Do not read Dual-Res. Do not repair Keldysh. Do not push this branch from this protocol.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- No comparison run was executed by this document.
- Output claim, if a later run is authorized, remains `plausibility_only`.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- Q-μ pre-block is not a full low-T ladder physics pass.
- `"n/a"` is not numeric `0`. Residuals stay unmerged.
- AUTH-K3 remains deferred. T2 remains OPEN. T3 remains HELD / NON-APPROVED.
- This protocol does not close Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
