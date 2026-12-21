# Phase 1 port — Kim–Moriya comparison specification

**Status:** Pre-implementation comparison specification. Not a comparison result. Not PHYSICS / SC. Not an AUTH close.  
**Parents:** [`README.md`](README.md) · [`../00_design_plan.md`](../00_design_plan.md) · [`roadmap.md`](roadmap.md) · [`open_questions.md`](open_questions.md) · [`remaining_open_questions_ledger.md`](remaining_open_questions_ledger.md) · [`t3_hold_non_approval_packet.md`](t3_hold_non_approval_packet.md)  
**Authored:** 2026-12-21

---

## 0. Scope

This file defines how a later interaction-ON continuum CS–RG–Hedin–Parquet loop would be compared with Kim–Moriya theory. It does not run that comparison. It does not rewrite the Kim–Moriya verdict or Stage 0–5 Exit rules in [`../00_design_plan.md`](../00_design_plan.md).

The Phase 1 port remains a separate track from production charge Zeta-RPA. `evaluate_lindhard` stays four-argument. Phase 1 smokes already on this branch are engineering records. They are not Kim–Moriya agreement and not Moriya SCR closure.

Live AUTH definitions stay owned by [`open_questions.md`](open_questions.md). AUTH-K1–AUTH-K12 remain OPEN. T3 (`AUTH-K2`, `AUTH-K6`, `AUTH-K8`, `AUTH-K9`, `AUTH-K10`, `AUTH-K12`) remains `HELD` / `NON-APPROVED` / OPEN.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this record | `97efca7ce490339f84d0c35713c0922769d4d645` |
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

Kim–Moriya theory cited here is the jellium design in [`../00_design_plan.md`](../00_design_plan.md): Kim same-spin / transverse bubbles plus charge-only ion displacement, and Moriya SCR on the long-wavelength spin channel. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res.

---

## 2. Observable and limit mapping

A later comparison, if authorized, maps observables as follows. Until that comparison runs, these rows are specification only.

| Observable / limit | Kim–Moriya side | Phase 1 port side | Separation rule |
|--------------------|-----------------|-------------------|-----------------|
| Longitudinal spin bubble | Same-spin Lindhard `χ↑`, `χ↓` after per-spin `k_{Fσ}` | Majority / minority `P` slots. `evaluate_lindhard` called per species surface | Do not reuse unpolarized `fermi_wavevector_from_rs` as `k_{Fσ}` |
| Transverse spin susceptibility / channel | Transverse bubble with `Δ` and `f↑ − f↓`. Goldstone window is `q→0`, `ω=0`, transverse gap `0` | Transverse `P^{+−}` / Stage 3 bubble. Not a wrapper of `evaluate_lindhard`. Phase 1 currently uses the Stage 3 static bare bubble on the transverse path | Do not route transverse through charge `{ee,ii,ei}`, Zeta-RPA, Coulomb softening, or `(3/(2π))·(7/40)` |
| Charge / ion | Kim ion is a charge displacement driven by electron density | Charge assembly `P↑+P↓`. Ion block stays charge. `M_Fe/m_e ≈ 1.0254e5` lives only in the Phase 1 context | Do not put spin `I` or `λ` on the ion as if it were a spin species |
| `q→0` | Moriya control wants long wavelength. Stage 0 forbids storing the `q=0` kernel value as the static limit | Reject `q=0` first. Then apply `q_floor`. Continuum WT uses a floor because the kernel divides by `q` | `q=0` is not a comparison sample. Q-WT1 remains OPEN |
| `ω` window | Moriya SCR is controlled only inside explicit `q_c`, `ω_c`, small `|ζ|`. Outside that window the label is `outside SCR control` | Phase 1 smoke samples such as `q_bar=0.50`, `omega_bar=0.30` are continuum engineering points. They are not an SCR mesh | Do not integrate the charge defaults `q̄~50` or `ω̄~30` and call the result Moriya. Q-EP1: ion dual-ω stays recorded only. Default remains Migdal on the electron window |
| `ζ` / `Δ` / occupancy | Finite-magnetization Kim–Moriya needs consistent `ζ`, `Δ`, and `n↑`, `n↓` | Held as inputs. Smoke seeds `ζ=0` and `ζ=0.05` are engineering seeds | Q-Fe1 remains OPEN. Do not plant literature Fe moments as closed physics |
| Density seed | Hodge bcc Fe `r_s≈2.1169` may seed `n` | Density only | Q-Fe3 remains OPEN. Separate from spin occupancy |
| Fe mass | `55.845 × 1836.15267343` | Phase 1 context only. Production ion mass stays `1836.15267343` | Q-Fe2 remains OPEN as the constant-source ticket |
| Parquet `s/t/u` | Not a Moriya SCR observable | Continuum channel names plus scalar bubbles | Q-N1 remains OPEN. 676 Device GE forbidden |
| WT | Not a Moriya control integral | Diagnostic only. Projection off by default | Q-WT1 remains OPEN. A WT residual drop is not Goldstone or current-conservation closure |
| EP / dual-ω | Ion scale `√(m_e/M_Fe)~3×10^{-3}` | Migdal, `K_ep=0` default | Q-EP1 remains OPEN. Do not mix electron and ion ω windows |

Charge-model constants stay out of the spin comparison: `W_ζ`, Coulomb softening `0.01`, and `(3/(2π))·(7/40)`.

Stage 1 `g_s` is applied once on charge / `Π₄` assembly. Spin blocks do not reapply `×2`. That ownership stays with T2 / AUTH-K7, which remains OPEN.

---

## 3. Residual and convergence separation

A later comparison must keep these numbers apart. Merging them into one “Kim–Moriya residual” is forbidden.

| Quantity | Label / owner | What it may indicate | What it must not indicate |
|----------|---------------|----------------------|---------------------------|
| `r_mix_G` | `HEDIN_SK_BASELINE`, `α=0.35` | Hedin Mix residual on `G` | PHYSICS SC, Moriya `λ` closure, Kim table agreement |
| `r_mix_D` | `HEDIN_SK_BASELINE`, `α=0.35` | Hedin Mix residual on ion `D` | Same as `r_mix_G`. Not merged with algebraic residuals |
| `r_schur` | `SMOKE_OUTER_PARQUET`, `α=1.0` | Algebraic `DX=C` / Schur residual. Log field is `n/a` on the Hedin track | SC convergence. `r_schur~1e-15` or `r_schur=0` is a machine residual |
| `r_parquet_axb` | `SMOKE_OUTER_PARQUET`, `α=1.0` | Algebraic Parquet `AX=B` residual. Mix field is `n/a` on this track | Parquet SC or Kim–Moriya match |
| Q-μ1–Q-μ7 | KK ladder pre-block | Evaluation-point `ω≈μ` block with `δ_μ=0.05` | Full low-T ladder physics pass |
| Full low-T ladder | Not recorded as passed | Would be a later precision / path audit across `80→0` K | Not claimed by the pre-block record or by S6 CTest passage |
| Moriya `⟨m²⟩` | Stage 5 design, `λ` off by default | Controlled-window `coth·Im` integral | Not a Phase 1 smoke output. Not filled into `chi_spin_retarded` |

S5–S8 re-run values stay engineering records:

- Hedin `λ=1`, `ζ=0.05`: `r_mix_G=1.544911e-01`, `r_mix_D=3.301112e-01`, `r_schur=n/a`
- Parquet `λ=1`, `ζ=0.05`: `r_schur=0`, `r_parquet_axb=5.5511151231257827e-17`, `r_mix_G=n/a`

Those numbers do not enter a Kim–Moriya score.

`physics_sc_claimed` remains `false`. `ConvergenceStamp` has no setter. `HEDIN_SK_BASELINE` and `SMOKE_OUTER_PARQUET` cannot raise `PHYSICS_SC`.

---

## 4. AUTH non-closing rule

This specification does not close AUTH-K1–AUTH-K12.

| Track | Tickets | Status after this spec |
|-------|---------|------------------------|
| T1 | AUTH-K1, AUTH-K3, AUTH-K11 | OPEN. Drafts / dry validation only |
| T2 | AUTH-K4, AUTH-K5, AUTH-K7 | OPEN. Ownership audit / contract draft only |
| T3 | AUTH-K2, AUTH-K6, AUTH-K8, AUTH-K9, AUTH-K10, AUTH-K12 | `HELD` / `NON-APPROVED` / OPEN |

A Kim–Moriya comparison, if later run inside Lindhard, still would not:

- change Dual-Res lifecycle beyond read-only inspection (AUTH-K2)
- open a `Π₄` / 676 comparison contract (AUTH-K6)
- promote PHYSICS PASS / SC (AUTH-K8)
- start `src/quarkyon/` or Doc 30 (AUTH-K9)
- start Doc 31 transfer or Hodge embed (AUTH-K10)
- run new Dual-Res live jobs past sealed `0o444` (AUTH-K12)
- fill Keldysh `chi_spin_retarded` or ingest smokes into Keldysh (AUTH-K3 / AUTH-K4)

`lindhard_jellium_dual_used=1` stays outside AUTH as a permanent non-equivalence guard. Held value remains `0`. `dualres_reads=0`.

Close condition remains: the user states the matching AUTH explicitly, and the scope matches the ticket ID.

---

## 5. Fact / Inference / Proposal

**Fact.** This file specifies a pre-implementation Kim–Moriya comparison map. No comparison run was executed. AUTH-K1–AUTH-K12 remain OPEN. T3 remains `HELD` / `NON-APPROVED`. Q-Fe1–Q-Fe3, Q-N1, Q-WT1, and Q-EP1 remain OPEN. Q-μ1–Q-μ7 remain a pre-block record, not a full low-T ladder pass. `physics_sc_claimed=false`. `lindhard_jellium_dual_used=0`. `dualres_reads=0`. Keldysh dirty porcelain observed **48**. Dual-Res seal held. This record does not edit `open_questions.md`, `src/`, `tests/`, or Keldysh.

**Inference.** The interaction-ON CS–RG–Hedin–Parquet loop and Kim–Moriya theory can share continuum jellium language only after channel, `q→0`, ω-window, and residual separations are held. Current Phase 1 smokes exercise pieces of that map. They do not establish Kim–Moriya agreement, Moriya SCR control, or transverse Goldstone closure.

**Proposal.** Keep this file as a specification. Do not run a comparison until a separate directive exists. Keep AUTH-K1–AUTH-K12 OPEN and T3 HELD. Do not promote residuals or Q-μ. Do not fill `chi_spin_retarded`. Do not repair Keldysh. Do not push this branch from this spec.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Not a Kim–Moriya agreement result and not Moriya SCR closure.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- Q-μ pre-block is not a full low-T ladder physics pass.
- `r_mix_G`, `r_mix_D`, `r_schur`, and `r_parquet_axb` stay unmerged.
- T3 remains HELD / NON-APPROVED.
- This spec does not close AUTH-K1–AUTH-K12 or Q-Fe1–Q-Fe3 / Q-N1 / Q-WT1 / Q-EP1.
- No Keldysh writes, reverts, or cleans.
- This document set alone does not open `src/` / `tests/` / CMake.
