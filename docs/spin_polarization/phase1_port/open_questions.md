# Phase 1 port — open questions

**Status:** AUTH tickets remain Open. Q-μ1–Q-μ7 are recorded in [`q_mu_preblock_record.md`](q_mu_preblock_record.md). Until an AUTH item in this file closes, the corresponding claim is not made.  
**Parents:** [`README.md`](README.md) · [`governance_lock.md`](governance_lock.md) · [`kk_precision_ladder.md`](kk_precision_ladder.md) · [`grok_port_report.md`](grok_port_report.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md)  
**Authored:** 2026-12-21

---

## 1. AUTH tickets (Keldysh)

Current checkpoint `b6a6be91`: `authorized=0`, AUTH=NONE. The items below must not proceed on the Lindhard port alone; they require a **separate AUTH** on the Keldysh side. Do not attempt them until the ticket opens.

| ID | Item | Reason | Status |
|----|------|--------|--------|
| **AUTH-K1** | Every path that would set `lindhard_jellium_dual_used` to 1 | Locked. Dual-Res / jellium dual use. Two-fermion jellium is not Dual-Res | OPEN. Held value 0. `dualres_reads=0` |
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

### 1.1 Project separation and Dual-Res non-equivalence

`MosaiQ-Lindhard` and `MosaiQ-Keldysh` are strictly separate projects. Cross-project invocation is limited to explicit external calls and contracts.

In `MosaiQ-Keldysh`, Dual-Res refers to separate k-meshes for all-electron **core**, **core-valence**, and **valence** states. A two-fermion jellium model in `MosaiQ-Lindhard` must not be conflated with Dual-Res and must not be claimed as a substitute for that k-mesh separation.

Sealed Dual-Res artifacts remain read-only audit anchors: `lindhard_jellium_dual_used=0`, `dualres_reads=0`.

This lock is not an AUTH close. AUTH-K1 and AUTH-K2 stay OPEN.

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

### 2.2 Definitions recorded

Q-μ1–Q-μ7 are measured and recorded in [`q_mu_preblock_record.md`](q_mu_preblock_record.md). `Phase1KkPrecisionLadder` checks those rules in code. This closure is an engineering pre-block record. It is not a “full low-T ladder pass” and it is not a PHYSICS / SC claim.

| ID | Question | Measured rule |
|----|----------|---------------|
| **Q-μ1** | Treat `ω≈μ` as absolute Hartree, or as reduced `ω̄≈γ` | Per species. The predicate is reduced `|ξ_±² − γ|`. Absolute `ω` and `μ` are logged from that species `E_F`. One absolute window does not cover both electrons and ions |
| **Q-μ2** | Block half-width `δ_μ` | `δ_μ = 0.05` on `|ξ_±² − γ|`. Independent of `T`. Not a multiple of `k_B T` and not an absolute `E_F` width |
| **Q-μ3** | Priority of `ω≈μ` versus `q_floor` as `q→0` | Reject `q=0` first. Then apply `δ_μ`. Stage 0 `q̄=1e-4`, mesh `q̄=0.1`, and the export floor sit outside the measured window |
| **Q-μ4** | Two windows when majority/minority `μ_↑≠μ_↓` | Two absolute windows at `ζ=0.05`. One window at `ζ=0` |
| **Q-μ5** | When ion `μ_i` and electron `μ_e` overlap on the absolute axis | Keep per-species windows. The default electron `ω` mapped onto the ion reduced axis is unblocked. Overlap is logged |
| **Q-μ6** | Exclude blocked points from KK-sum nodes, or only from evaluation `ω` | Evaluation-point pre-block. KK nodes are retained |
| **Q-μ7** | Use the same window on `T=0` `pole_only` | Yes. Same `δ_μ=0.05` predicate |

### 2.3 What the pre-block does not do

- Does not repair the Stage 0 card edge NaN in order to pass.
- Does not adopt `sinc` of production Im as the real-part card.
- Does not widen the block half-width after the fact to fit `sign_hold` / `mono_hold`.
- Does not copy the electron `T0LimitTest` tolerance onto ion rows.

### 2.4 Close condition

This section closes when Q-μ1–Q-μ7 are recorded as numbers and per-species rules, and `Phase1KkPrecisionLadder` can check those rules in code. Those two conditions are met by [`q_mu_preblock_record.md`](q_mu_preblock_record.md). AUTH-K1–AUTH-K12 remain OPEN. A pre-block record is not a full low-T ladder physics pass.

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
| Q-DR1 | Whether a two-fermion jellium port can stand in for Dual-Res | Locked no. Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. See §1.1 |

---

## 4. What this file does not authorize

- Issuing AUTH tickets
- Declaring a full low-T ladder pass from the Q-μ pre-block record alone
- PHYSICS / SC / Dual-Res usage claims
- Conflating two-fermion jellium with Dual-Res, or claiming jellium as a Dual-Res substitute
- Cross-project invocation outside explicit external calls and contracts
- Writes to Keldysh
