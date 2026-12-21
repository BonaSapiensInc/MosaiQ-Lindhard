# Phase 1 port — open questions

**Status:** AUTH tickets remain Open. Q-μ1–Q-μ7 are recorded in [`q_mu_preblock_record.md`](q_mu_preblock_record.md). Until an AUTH item in this file closes, the corresponding claim is not made.  
**Parents:** [`README.md`](README.md) · [`governance_lock.md`](governance_lock.md) · [`kk_precision_ladder.md`](kk_precision_ladder.md) · [`grok_port_report.md`](grok_port_report.md) · [`q_mu_preblock_record.md`](q_mu_preblock_record.md)  
**Authored:** 2026-12-21

---

## 1. AUTH tickets (Keldysh)

Current checkpoint `b6a6be91`: `authorized=0`, AUTH=NONE. The items below are **external-contract** or **Keldysh-internal** tickets. They must not proceed on the Lindhard port alone; they require a **separate AUTH**. Do not attempt them until the ticket opens.

`lindhard_jellium_dual_used=1` is **not** an AUTH ticket. It remains a permanent non-equivalence guard: two-fermion jellium is not Dual-Res. Held values stay `lindhard_jellium_dual_used=0` and `dualres_reads=0`.

| ID | Item | Reason | Status |
|----|------|--------|--------|
| **AUTH-K1** | External contract and artifact boundary changes | Separate from `lindhard_jellium_dual_used=1`, which remains a permanent non-equivalence guard | OPEN |
| **AUTH-K2** | Lifecycle changes beyond read-only inspection for the sealed Dual-Res artifact | Seal `a72071c7…8f3b6`, mode `0o444`, all-electron core / core-valence / valence k-mesh provenance | OPEN |
| **AUTH-K3** | Explicit external ingest of Lindhard outputs or smokes into Keldysh | No direct source injection into Keldysh `src/` | OPEN |
| **AUTH-K4** | Spin-channel ownership changes for Keldysh `chi_spin_retarded` | Currently owned by Keldysh / Stage design. Jellium fill remains forbidden | OPEN |
| **AUTH-K5** | Opening Keldysh `spin_polarized=1` and KBE `n_spin=1` | Currently 0. Owned by Keldysh | OPEN |
| **AUTH-K6** | Explicit external comparison or benchmark contracts between `Π₄` / 676 and Lindhard smokes | Separate from the 676 / Dual-Res `Π₄` porting prohibition | OPEN |
| **AUTH-K7** | Spin-block `spin_degeneracy=2` reapplication policy changes | Stage 1 `g_s` ownership | OPEN |
| **AUTH-K8** | Top-level PHYSICS PASS / `gaps_closed` / `production_d_pi_closed_claimed` promotion | Checkpoint stamps | OPEN |
| **AUTH-K9** | Initiating `src/quarkyon/` or Doc 30 modules | Design-Only | OPEN |
| **AUTH-K10** | Initiating Doc 31 propagator transfer or Hodge embed | Design-Only | OPEN |
| **AUTH-K11** | Artifact / schema manifest exchange for external contract verification | Explicitly excludes direct CMake linking of Lindhard Phase 1 headers into Keldysh | OPEN |
| **AUTH-K12** | New AUTH-gated live runs beyond the sealed `0o444` artifact | After the deadline, AUTH=NONE. The sealed artifact stays read-only | OPEN |

Intra-Lindhard smoke records are design-possible without Keldysh AUTH. The tickets above become required the moment those results enter an external contract, a Keldysh ingest, or a Keldysh physics slot.

Close condition: the corresponding AUTH is stated explicitly by the user, the scope matches the ticket ID, and an approval record is filled from the template in §1.2. A memo, report, smoke pass, or blank template does not close a ticket.

### 1.1 Project separation and Dual-Res non-equivalence

`MosaiQ-Lindhard` and `MosaiQ-Keldysh` are strictly separate projects. Cross-project invocation is limited to explicit external calls and contracts.

In `MosaiQ-Keldysh`, Dual-Res refers to separate k-meshes for all-electron **core**, **core-valence**, and **valence** states. A two-fermion jellium model in `MosaiQ-Lindhard` must not be conflated with Dual-Res and must not be claimed as a substitute for that k-mesh separation.

Sealed Dual-Res artifacts remain read-only audit anchors: `lindhard_jellium_dual_used=0`, `dualres_reads=0`.

This lock is not an AUTH close. AUTH-K1 and AUTH-K2 stay OPEN. `lindhard_jellium_dual_used=1` is outside the AUTH table: it remains a permanent non-equivalence guard.

### 1.2 AUTH Approval Record Template

A filled record is evidence of a stated AUTH. It does not by itself authorize PHYSICS / SC, Dual-Res consumption, or `lindhard_jellium_dual_used=1`. `physics_sc_claimed` on the record stays `false`.

```text
ticket_id:
track:                 # T1 | T2 | T3 | T4
scope:
checkpoint_sha:        # Keldysh reference b6a6be91da0430a487e3dbe306dab7888469d7fe
artifact_sha256:       # Dual-Res a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6 when the ticket touches the seal
run_id_or_expiry:
approved_by:
date_kst:
physics_sc_claimed: false
notes:
```

| Field | Content |
|-------|---------|
| `ticket_id` | One of `AUTH-K1` … `AUTH-K12` |
| `track` | One of `T1`, `T2`, `T3`, `T4` |
| `scope` | Exact authorized action. Must not silently widen the ticket |
| `checkpoint_sha` | Keldysh checkpoint used as the reference |
| `artifact_sha256` | Sealed Dual-Res hash when the ticket inspects or cites the artifact; otherwise `n/a` |
| `run_id_or_expiry` | Run identifier or expiry. AUTH-K12 requires a live-run id distinct from the sealed artifact |
| `approved_by` | Explicit approver. A smoke pass is not an approver |
| `date_kst` | Approval date in KST |
| `physics_sc_claimed` | Always `false` on this template |
| `notes` | Residuals, non-claims, and remaining OPEN tickets |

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

- Issuing AUTH tickets, or treating a filled approval template as an issued AUTH
- Setting `lindhard_jellium_dual_used=1`
- Declaring a full low-T ladder pass from the Q-μ pre-block record alone
- PHYSICS / SC / Dual-Res usage claims
- Conflating two-fermion jellium with Dual-Res, or claiming jellium as a Dual-Res substitute
- Cross-project invocation outside explicit external calls and contracts
- Direct source injection into Keldysh, or direct CMake linking of Lindhard Phase 1 headers into Keldysh
- Writes to Keldysh
