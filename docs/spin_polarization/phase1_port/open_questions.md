# Phase 1 port — open questions

**Status:** Open. Until an item in this file closes, the corresponding claim is not made.  
**Parents:** [`README.md`](README.md) · [`governance_lock.md`](governance_lock.md) · [`kk_precision_ladder.md`](kk_precision_ladder.md) · [`grok_port_report.md`](grok_port_report.md)  
**Authored:** 2026-12-21

---

## 1. AUTH tickets (Keldysh)

Current checkpoint `b6a6be91`: `authorized=0`, AUTH=NONE. The items below must not proceed on the Lindhard port alone; they require a **separate AUTH** on the Keldysh side. Do not attempt them until the ticket opens.

| ID | Item | Reason | Status |
|----|------|--------|--------|
| **AUTH-K1** | Every path that would set `lindhard_jellium_dual_used` to 1 | Locked. Dual-Res / jellium dual use | OPEN. Held value 0 |
| **AUTH-K2** | Consumption beyond a Dual-Res `a72071c7…` read, recomputation, reseal | Seal is RO | OPEN |
| **AUTH-K3** | Injecting Lindhard Hedin-loop results into Keldysh `src/` | Modification of the reference repository | OPEN |
| **AUTH-K4** | Filling `chi_spin_retarded` with a jellium spin response | Explicitly forbidden by the Stage design | OPEN |
| **AUTH-K5** | Setting `spin_polarized` metadata to 1 and opening the KBE `n_spin=1` path | Currently 0. Owned by Keldysh | OPEN |
| **AUTH-K6** | Connecting 676 Device Outer / Dual-Res `Π₄` to Lindhard | Port forbidden + Keldysh production path | OPEN |
| **AUTH-K7** | Reapplying `Π₄` `spin_degeneracy=2` onto spin blocks | Stage 1 `g_s` ownership | OPEN |
| **AUTH-K8** | Claims related to PHYSICS PASS / `gaps_closed` / `production_d_pi_closed_claimed` | Checkpoint stamps | OPEN |
| **AUTH-K9** | `src/quarkyon/` or a Doc 30 module | Design-Only | OPEN |
| **AUTH-K10** | Doc 31 Propagator Transfer land, Hodge embed | Design-Only | OPEN |
| **AUTH-K11** | CMake change so Keldysh links the new Phase 1 headers | Change of the sibling consumption contract | OPEN |
| **AUTH-K12** | Re-running `22_38_*` AUTH-gated live execute | After the deadline, AUTH=NONE | OPEN |

Intra-Lindhard smoke records are design-possible without Keldysh AUTH. The tickets above become required the moment those results are placed into a Keldysh physics slot.

Close condition: the corresponding AUTH is stated explicitly by the user, and the scope matches the ticket ID. A memo, report, or smoke pass does not close a ticket.

---

## 2. Low-T sweep — `ω≈μ` pre-block

### 2.1 Why pre-block

At low temperature the Fermi–Dirac step concentrates at `ε≈μ`. In Lindhard reduced coordinates the continuum edges sit near

\[
\xi_{\pm}=\frac12\Bigl(\frac{\bar\omega}{\bar q}\pm\bar q\Bigr),
\qquad
\xi_{\pm}^{2}\approx\gamma=\mu/E_F
\]

On an absolute-frequency axis, the same sharpness appears when `ω` is near the chemical potential `μ` (electron `μ~E_F`).

In this neighborhood the following grow together:

- `| (γ−ξ²)/τ |` — Fe electrons at `T→1 K` have `τ~10^{-5}`
- derivatives of the KK / sinc CPV
- on the ion axis, \(M_{\mathrm{Fe}}/m_e\sim 10^5\) makes `ω̄_i` larger than the electron value, so the same absolute `ω≈μ_e` lands at a different place on the ion reduced mesh

The Stage 0 card locked that at the particle–hole edge `q̄=ω̄=1` the appendix real part becomes NaN, and `std::max` discards that point so the gate opens. If the low-T ladder used the same edge as a default pass sample, precision failure, path mix, and edge singularity would collapse into one number.

Therefore the **default ladder sweep pre-blocks the `ω≈μ` neighborhood first.** Blocked points are not discarded; they are counted with `omega_near_mu_blocked=1`. A run that lifts the block is a separate log and is not a default-ladder pass condition.

### 2.2 Definitions still open

The items below must be fixed as numbers before implementation. Until they are fixed, the ladder gate is not recorded as a “full pass.”

| ID | Question | Current provisional rule |
|----|----------|--------------------------|
| **Q-μ1** | Treat `ω≈μ` as absolute Hartree, or as reduced `ω̄≈γ` | Per species. Electrons use `μ_σ`; ions use `μ_i`. One window does not cover both species |
| **Q-μ2** | Block half-width `δ_μ` | Undecided. Whether `δ_μ` is a multiple of `k_B T` or of `E_F` is undecided |
| **Q-μ3** | Priority of `ω≈μ` versus `q_floor` as `q→0` | Stage 0: do not use the `q=0` value as card state. The order of applying `q_floor` and `δ_μ` together is undecided |
| **Q-μ4** | Two windows when majority/minority `μ_↑≠μ_↓` | Two windows under polarization. Need to confirm reduction to one window when `ζ=0` |
| **Q-μ5** | When ion `μ_i` and electron `μ_e` overlap on the absolute axis | Keep per-species windows. Record the overlap in the log only |
| **Q-μ6** | Exclude blocked points from KK-sum nodes, or only from evaluation `ω` | Default is evaluation-point pre-block. Exclusion of integration nodes is a separate decision |
| **Q-μ7** | Use the same window on `T=0` `pole_only` | Provisional: yes. The edge is sharpest at `τ=0` |

### 2.3 What the pre-block does not do

- Does not repair the Stage 0 card edge NaN in order to pass.
- Does not adopt `sinc` of production Im as the real-part card.
- Does not widen the block half-width after the fact to fit `sign_hold` / `mono_hold`.
- Does not copy the electron `T0LimitTest` tolerance onto ion rows.

### 2.4 Close condition

This section closes when Q-μ1–Q-μ7 are recorded as numbers and per-species rules, and `Phase1KkPrecisionLadder` can check those rules in code. Before that, M2 requires only that “the pre-block memo is present in the log.”

---

## 3. Other open items (after AUTH and `ω≈μ`)

| ID | Question | Note |
|----|----------|------|
| Q-Fe1 | Input values for polarization `ζ`, exchange splitting `Δ`, and majority/minority occupancy | Keep as input parameters before planting measured or literature numbers in code. Hodge MH-06 is unpolarized 4s `Z=2` |
| Q-Fe2 | Fe atomic-mass constant | The report calculation is `55.845 × 1836.15267343`. Fix the constant source in one place at implementation time |
| Q-Fe3 | Whether to use Hodge `r_s≈2.1169` as a density seed | Density only. Keep separate from spin occupancy |
| Q-N1 | Jellium-bubble definition of continuum Parquet `s/t/u` | Take 676 channel names only; Device GE is forbidden |
| Q-WT1 | Continuum WT `q=0` limit and `q_floor` | Design together with the Stage 0 `q=0` ban |
| Q-EP1 | Fe ion dual-ω window | Phase 1 default is Migdal on the electron window. dual-ω is recorded only |
| Q-BR1 | Local Keldysh `origin/main` `ba90e76` vs checkpoint `b6a6be91` | The reference is `b6a6be91`. Ignore the dirty tree |

---

## 4. What this file does not authorize

- Issuing AUTH tickets
- Declaring a full low-T ladder pass while the `ω≈μ` window remains open
- PHYSICS / SC / Dual-Res usage claims
- Writes to Keldysh
