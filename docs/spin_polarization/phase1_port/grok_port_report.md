# Grok Build implementation-plan report — original record

**Status:** Record of the 2026-12-21 investigation report. Design-Only. Not an implementation authorization.  
**Parents:** [`README.md`](README.md) · [`governance_lock.md`](governance_lock.md)  
**Role:** Preserve anchors, non-claims, and AUTH-K1–K12 as recorded.  
**Authored:** 2026-12-21

Later convention: KK storage is owned by [`kk_precision_ladder.md`](kk_precision_ladder.md) as `uint64_t limbs[4]`. The draft `double limb[4]` in original §3.3.1 below is superseded by that convention. The original sentences are retained for the record.

Later AUTH convention: AUTH-K1–AUTH-K12 are owned by [`open_questions.md`](open_questions.md). The original §5.4 table below is superseded by those external-contract / Keldysh-internal definitions. `lindhard_jellium_dual_used=1` is a permanent non-equivalence guard, not AUTH-K1. AUTH-K11 is artifact / schema manifest exchange and excludes direct CMake linking of Phase 1 headers into Keldysh.

---

# MosaiQ-Lindhard Phase 1 port — implementation-plan report

**Role:** Phase 1 port design and report  
**Working baseline:** `feat/lindhard-phase1-port` (absent from the current tree. Only `main` @ `ddcc132` exists)  
**Lindhard anchor:** `ddcc132c37b9970d01c8409964bb3873f8cb06cd`  
**Keldysh reference checkpoint:** `b6a6be91da0430a487e3dbe306dab7888469d7fe` (the `22_38_172` weekly freeze record after `5d13de2`)  
**What this report overturns:** 0. No implementation, commit, or push. No PHYSICS PASS / SC / Dual-Res usage claim.

---

## 0. Investigation scope and lock state

### 0.1 Checkpoint facts

| Item | Observation |
|------|-------------|
| Lindhard HEAD | `ddcc132` = `main` = `origin/main`. CTest registrations **25**. |
| Requested Keldysh checkpoint | `b6a6be91`, designated as `origin/main`. Stamps: `pending=1`, `authorized=0`, `gaps_closed=0`, `physics_pass_claimed=0`, `production_d_pi_closed_claimed=0/false`, `NOT_PHYSICS_PASS=1`. |
| Local Keldysh observation (read-only) | Local `origin/main` had later advanced to `ba90e76`. The `src/` diff `b6a6be91..origin/main` is on the analysis-consumer side. Hedin/DX=C/KK core contracts read as identical to the checkpoint. The local working tree is dirty (~47 entries) and is **not used as a reference**. |
| Dual-Res seal | `artifacts/22_38_qft_dualres_8x8x8_sealed.h5`, sha256 `a72071c7…8f3b6`, mode `0o444`, mtime `2026-11-18 23:03:58 KST`. Identical before and after the investigation. |
| `lindhard_jellium_dual_used` | Held at `false`/`0` in the Keldysh gates. |
| `src/quarkyon/` | Absent from Keldysh. Doc 30 is Design-Only. |
| Names `TriadSpan` / `HedinKernelView` / `KbeBoundary` / `UnpackedFP256` | **Absent from both source trees.** Keldysh `22_38_172` records the same. |

The `22_38_172` Proposal places the Arx Axiomatis Lindhard-port EO on a **separate track**. This report is the Lindhard-side design of that track and does not open Keldysh `src/`.

### 0.2 Absolute constraints (what the port must keep)

- No edits to Keldysh files, history, baselines, or the sealed Dual-Res.
- Keep `lindhard_jellium_dual_used=0`. Do not use Dual-Res tensors as Lindhard inputs.
- No 676 Device Outer loop port (`26²=676` AE super-index, Kokkos Device Schur).
- No creation of or dependence on `src/quarkyon/`.
- No Wigner–Moyal time axis.
- No `norb==8` lock. Continuum Fe jellium uses a scalar per channel / `norb=1` (spin blocks when needed).
- No widening of the `evaluate_lindhard` signature (`docs/spin_polarization/00_design_plan.md`).
- No leak of charge-path `W_ζ`, softening `0.01`, or `(3/(2π))·(7/40)` into spin/Hedin channels.
- Do not fill Keldysh `chi_spin_retarded` with jellium SCR.
- `DX=C` contract: no explicit inverse. Do not use `(I-K)^{-1}` · `log-det` · SDet as Phase 1 convergence or physics claims.

### 0.3 What Lindhard already has

Lindhard is a real-axis causal engine. The production response is the unpolarized electron–ion charge matrix `{χ_ee, χ_ii, χ_ei}`, and the ion mass ratio is the proton value `1836.15267343`. Spin exists only as Stages 0–5 **above the kernel**.

| Layer | Owner |
|-------|-------|
| Scalar bubble | `evaluate_lindhard` / `real_lindhard_kk` / `imaginary_lindhard` |
| Longitudinal spin | `LongitudinalSpin.hpp` (majority/minority `k_{Fσ}`) |
| Transverse | `TransverseSpin.hpp` |
| Stoner / SCR | `StonerSpin.hpp`, `ScrLambda.hpp` (`λ` default 0) |
| Charge RPA | `RPA.cpp` two-component dielectric |
| `DX=C` | `SuperMatrix.hpp`, `LinalgUtils.hpp`, `Berezinian.hpp` |
| Public bridge | `include/mosaiq_lindhard/CausalPrimitives.hpp` (`η≡0` difference, sinc Hilbert) |

Keldysh consumes this bridge only as the `η≡0` weight of Dual-Res `Π₄`. A continuum `(q,ω)` Hedin–Parquet loop is absent from Lindhard.

The reference physics baseline **Spin-Polarized Fe Jellium** is not yet in the code. Hodge MH-06 bcc Fe jellium is the **unpolarized 4s** density baseline, `Z=2`, `r_s≈2.117`, `T=298.15 K`. It is not the same object as spin-polarized Fe. The mass ratio

\[
\frac{M_{\mathrm{Fe}}}{m_e}
\approx 55.845\times 1836.15267343
\approx 1.025\times 10^5
\]

matches the user baseline `≈1.0×10^5`. The current Lindhard ion is the hydrogen mass.

---

## 1. Spin-Polarized Interaction Turn-On and channel mapping (Fe Jellium)

### 1.1 Target state

Turn the interaction on from `λ=0` (unperturbed) to `λ=1` (full coupling), or follow the same continuous path from a finite polarization seed `ζ_seed`. At each `λ`, majority/minority spins hold independent `TriadSpan{R,A,K}` objects, and Hedin kernels `P/W/Γ/Σ` are placed only as views on that triad. Electron–ion blocks couple only at `KbeBoundary`.

### 1.2 Fact — how existing channels are already split

**Lindhard spin layer**

- Longitudinal: `n↑+n↓=n`, `k_{Fσ}=(6π² n_σ)^{1/3}`, one `evaluate_lindhard` call per spin, DOS `D_σ=3n_σ/(2E_{Fσ})` applied **once**.
- Transverse: a separate bubble. `Δ`, `f↑−f↓`. Goldstone static gate exists.
- Stoner longitudinal: `χ_L = χ_L⁰/(1+I χ_L⁰)`, `χ_L⁰<0`. Transverse: `χ_⊥=χ_⊥⁰/(1−I χ_⊥⁰)`.
- Charge `{ee,ii,ei}` is not spin. The design plan forbids relabeling the ion as a spin species.

**Keldysh triad**

- `KeldyshComponent<T>`: `R/A/K` each a `std::span` (`R_span/A_span/K_span`).
- `KeldyshField`: a triad on each `(q_x,q_y,q_z,ω)` cell. `norb` default 1.
- `HedinPentagram`: `G,P,W,Σ,Γ` plus per-mode `D,Π`.
- `TwoTimeComponent`: `R/A/K` on the `(t,t′)` plane. Consumed by `KbeStepper`.
- `KeldyshSuperMatrix`: blocks `A_ee, B_ep, C_pe, D_pp` are each a triad.
- If `spin_polarized=0`, then `n_spin=2`. Outer-export `chi_spin_retarded` is filled with `zero_square`.

**Name gap.** `TriadSpan`, `HedinKernelView`, and `KbeBoundary{SteadyQOmega,TwoTimeContour}` are unimplemented design names. The port introduces these names as **Lindhard Phase 1–only types** and does not copy or link Keldysh headers.

### 1.3 Inference — how channels split on continuum Fe

In homogeneous jellium the momentum is the scalar `|q|`. There is no crystal `(k,q)` folding. Therefore:

1. **Majority/minority longitudinal** are two Lindhard calls on distinct Fermi surfaces `k_{F↑}`, `k_{F↓}`. Collapsing them to one unpolarized `k_F` breaks Stage 2.
2. **Transverse** is not a `Δ` shift of the longitudinal bubble.
3. **Charge is the spin sum.** `P_charge = P↑+P↓` (plus the ion charge bubble). Longitudinal spin is the `P_long ~ P↑−P↓` family.
4. **Ion block `D_pp`** is not spin. At Fe mass `~10^5`, the ion Fermi energy `E_{F,i}=k_F²/(2M)` is `~10^5` times smaller than the electron value. At the same absolute temperature, `τ_i = k_B T / E_{F,i}` is `~10^5` times larger than electron `τ_e`. On the low-T ladder, electrons may sit on the excised path `τ≪0.02` while ions remain on the warm path at the same `T`.
5. Unpolarized Hodge `r_s≈2.12` is used only as a **density seed**. Polarization `ζ` and exchange splitting `Δ` are separate inputs. Phase 1 does not claim to reproduce the experimental bcc Fe magnetic moment.

### 1.4 Proposal — data structures and turn-on

#### 1.4.1 Channel axes

```text
SpinChannel  : Majority | Minority | TransversePlus | ChargeSum
KeldyshRail  : R | A | K
HedinSlot    : P | W | Gamma | Sigma | G | [D | Pi]
Species      : ElectronSpin | IonCharge
```

`norb` is 1 per channel. Majority/minority spin are **two fields**, not a forced `norb=2` matrix. Transverse is also a separate field. The `norb==8` lock is rejected by a compile-time static check.

#### 1.4.2 `TriadSpan<T>`

A `std::span` view onto owned `R/A/K` buffers, without copying `KeldyshComponent`.

```text
TriadSpan<T>
  rows, cols
  R, A, K : std::span<T>          // row-major
  rail(KeldyshRail) -> span<T>
```

Invariants:

- `R.size()==A.size()==K.size()==rows*cols`
- The view does not own. Lifetime is guaranteed by the parent field
- Complex `T=std::complex<Real>` is the production path. Real scaffolding is test-only

#### 1.4.3 `HedinKernelView<T>`

On one `(q,ω)` cell (or on the full continuum-mesh field):

```text
HedinKernelView
  P, W, Gamma, Sigma : TriadSpan
  channel            : SpinChannel
  lambda             : Real in [0,1]
```

Placement rules:

| Slot | Majority | Minority | Transverse | Charge assembly |
|------|----------|----------|------------|-----------------|
| `P` | `P↑(q,ω)` Lindhard longitudinal | `P↓` | `P^{+−}` transverse bubble | `P↑+P↓` (ion charge is a separate block) |
| `W` | Spin longitudinal interaction `W_L` (contact `I` family; Coulomb softening forbidden) | Same form, other surface | `W_⊥` | Charge `W_c` only, `v_ee` ladder |
| `Γ` | Longitudinal vertex | Longitudinal vertex | Transverse vertex | Charge vertex |
| `Σ` | `Σ↑` | `Σ↓` | Transverse self-energy slot (Phase 1 default inactive) | Charge Σ after the spin sum |

At `λ=0`: `W←0`, `Γ←1`, `Σ←0`, `G←G₀`. `P` is unperturbed Lindhard.  
For `λ∈(0,1]`: `V_eff(λ)=λ V_eff(1)`. Charge uses `v→λ v`; spin uses `I→λ I`. Do not bind the two axes to one constant.

Polarization seeds:

- Path S0: raise only `λ` from `ζ=0`. Phase 1 does not claim spontaneous polarization.
- Path S1: hold `n↑≠n↓` with a small `|ζ_seed|` (same cap as the SCR control window) while continuing `λ`.
- Path S2: hold `λ=1` and move `ζ` from 0 to the seed. Stoner `I=0` restoration comes first.

Each continuation step recomputes `P` before changing `G`. Mix applies only to `G` (and ion `D`); `P/W/Γ/Σ` are regenerated on the next iteration from the mixed `G`. This matches the Keldysh SC-loop `G_in` convention.

#### 1.4.4 `KbeBoundary`

```text
enum class KbeBoundaryKind { SteadyQOmega, TwoTimeContour };

struct KbeBoundary {
  SteadyQOmega  : continuum (q,ω) triad field. Phase 1 production boundary.
  TwoTimeContour: (t,t′) storage. Phase 1 keeps the type only; stepper forbidden.
};
```

Connection rules:

1. **The production boundary is `SteadyQOmega`.** Lindhard exists for real-axis `(q,ω)` KK. Hedin `P→…→Mix` runs only on this boundary.
2. **`TwoTimeContour` is an entry type.** Wigner–Moyal time axis, `KbeStepper` time advance, and laser pumps are outside Phase 1. If needed, fill only equilibrium-FDT `G^K(q,ω)`.
3. **Electron–ion coupling occurs only at the boundary.**

```text
        SteadyQOmega cell (q,ω)
        ┌─────────────────────────────────────┐
        │  A_ee : electron spin block         │
        │         (majority/minority/trans.)  │
        │  B_ep : electron→ion charge couple  │
        │  C_pe : ion→electron charge couple  │
        │  D_pp : ion charge block (no spin)  │
        └─────────────────────────────────────┘
```

- The `A_ee` spin response is Stoner/SCR or the Hedin spin kernel.
- `B_ep/C_pe` are the charge coupling `v_ei=−v`. Do not insert spin `I` or `λ_SCR` here.
- `D_pp` is ion Lindhard plus ion mass `M_Fe`. Do **not** change the current `ion_mass_ratio=1836` to Fe; a Phase 1–only context owns `ion_mass_ratio_fe`. Existing `build_plasma_context` production defaults stay.
- Schur: `D_pp X = C_pe`, `Ã = A_ee − B_ep X`. Reuse existing `computeSchurComplement`. Do not reinterpret `Ã` as a spin response.

4. **`SteadyQOmega` → `TwoTimeContour` conversion is not implemented in Phase 1.** The boundary object records only `kind` and an “unconnected” flag.

#### 1.4.5 What the turn-on smoke proves / does not prove

Proves: at `λ=0`, `W=0`, `Σ=0`, `G=G₀`; as `λ` increases, charge `W` and spin `I` grow **separately**; majority/minority `k_F` split; `D_pp` mass is Fe; `DX=C` residual.

Does not prove: spontaneous ferromagnetism, SCR completion, Keldysh `spin_polarized=1` switch, Dual-Res consumption.

---

## 2. CS-RG dressed Hedin–Parquet loop — implementation design

### 2.1 Fact — Keldysh stage machine

`HedinSelfConsistent.hpp` comments and body:

```text
G0 (+ optional D0)
each iter:
  P → W → Γ → [G_fft] → Σ → [Σ_ep → Π] → CS → WT → G → [D] → Mix
```

Core numbers:

| Item | Value |
|------|-------|
| SK Hedin default mix | `HedinSelfConsistentOptions::alpha = 0.35` |
| Mix formula | `F = (1−α) F_old + α F_new` |
| CS production default | `tree_level_stub=true` (β=γ=0, fields unchanged) |
| WT | `apply_ward_takahashi_projected_delta_sigma`: `Σ ← Σ + Γ ⊙ (Σ(Γ_q=0) − Σ(q))`, small-`q` samples |
| `W` | `(I − W₀ P) X = W₀` solved by `solve_langreth_DX_eq_C` |
| Coulomb ladder | `(I − K_C P) Γ = Γ₀` on the same DX=C. Comments mention `(I−KP)^{-1}`; the implementation does not form the inverse |
| Migdal | `K_ep=0` ⇒ `Γ_ep=g`. Production default is `enable_phonon_vertex_ladder_np=false` |
| `EP_W` | Static embedding `K_ep(q)=Re W^R(q,ω≈0)`. opt-in |
| `EP_D` | Mode-diagonal `Re D^R_λ(q,ω≈0)/𝒩`. opt-in |
| Outer mix | `outer_g/d_linear_mix_alpha` default 1.0. Step-3 preset also uses 0.25 |
| Parquet inner | `parquet_inner_mix_alpha=1.0` (undamped) |
| `r_schur` | Device Schur `A X = B` residual `residual_axb`. Gate `1e-8`. 22_29 record `r_schur≈2.44e-15` together with `r_G≈0.154` |
| 676 | AE `N_AO=26`, super `676×676`. Device Kokkos. Forbidden Lindhard-port target |
| Parquet `s/t/u` | `BlochAeParquetTMatrix.hpp` PQ-1b…PQ-4a. s=pp, t/u=ph. `NOT Parquet SC` |

Lindhard `DX=C`: `computeSchurComplement` applies `D+iηI`, then LDLT, then LU on failure. `k_pivot_epsilon=1e-14`. `BerezinianTest` covers the analytic `2×1` fixture and the `η` shield on singular `D`.

`computeBerezinian` **computes** `sdet=det(Ã)/det(D_reg)`. Per the user directive, Phase 1 does not use this value as a convergence label or physics-closure claim. Only the Schur residual is recorded.

### 2.2 Inference — what survives a continuum port, and what is discarded

Survives:

- Stage order and Mix `α=0.35` SK baseline
- Langreth `DX=C` (`W`, ladder, Dyson, Schur)
- CS stub default; WT-projection diagnostics that **record the limitation**
- Migdal `K_ep=0` default; `EP_W`/`EP_D` opt-in
- The Parquet **channel-decomposition idea**: charge t-channel aligned with the existing RPA/Lindhard ladder; s/u as corrections

Discarded / port-forbidden:

- 676 Device Outer, Dual-Res `Π₄`, MP mesh, `norb=26` AO
- Explicit formation of `(I−K)^{-1}`; SDet/log-det closure claims
- Cloning the Keldysh `norb==1` Coulomb-ladder hard requirement onto every Fe spin channel. Continuum uses per-channel scalar DX=C
- Reading `r_schur~1e-15` as SC convergence

On continuum `(q,ω)`, Parquet `s/t/u` are momentum channels of a four-point function. In jellium:

- **t-channel:** momentum transfer `q`. Charge screening and longitudinal spin. Lindhard `P(q,ω)` lives here.
- **s-channel:** pair momentum. Phase 1 is static/low-frequency scalar-bubble smoke only.
- **u-channel:** exchange channel. May connect to transverse spin; Phase 1 keeps a diagnostic tensor only.

Replace 676 GE with continuum quadrature, taking only the channel names and the spirit of antisymmetry / double-counting subtraction (`ΔF_corr=F−Λ−Φ_t⁰`).

### 2.3 Proposal — Lindhard Phase 1 loop

#### 2.3.1 Function flow

```text
seed FejelliumState (n, ζ, T, M_Fe, r_s)
build SteadyQOmega mesh (q_bar, ω_bar)   // record SCR window and charge window separately

for lambda in continuation_schedule:          // e.g. 0, 0.1, ..., 1
  for iter = 1 .. max_iter:
    stage P:
      P_up, P_dn  <- LongitudinalSpin + evaluate_lindhard
      P_tr        <- TransverseSpin (if needed)
      P_ion       <- ion Lindhard (M_Fe)
      P_charge    <- DOS-once assembly   // forbid double g_s

    stage W:
      charge: solve (I - λ v P_charge) W = λ v     // DX=C
      spin:   Stoner denominator or the same DX=C, I_eff=λ I
      if λ=0 then W=0

    stage Gamma:
      default ConstantIdentity
      opt-in ladder: solve (I - K P) Γ = Γ0     // inverse forbidden

    stage Sigma:
      Im Σ from G,W,Γ  (continuum form of the Langreth contraction)
      Re Σ <- KK(Im Σ)   // axis-3 precision fence
      A <- R†

    stage Sigma_ep / Pi:   // default Migdal, freeze allowed
      if K_ep = 0 then Γ_ep = g, Σ_ep Migdal
      EP_W / EP_D are explicit opt-in

    stage CS:
      default tree_level_stub. fields unchanged.
      one-loop / flow is a separate flag, default off

    stage WT:
      diagnostic residual_before/after
      projection default off. if enabled, limitation log required

    stage G:
      Dyson DX=C: (G0^{-1} - Σ) G = I

    stage D:   // ion/acoustic modes. default may be on; separate from spin
      (D0^{-1} - Π) D = I

    stage Mix:
      SK baseline track: alpha=0.35
      residual = max ||G_new-G_old||, ||D_new-D_old||
```

Parquet is **not** a default path inside the Hedin loop.

```text
opt-in Parquet smoke (alpha_mix=1.0, label SMOKE_PARQUET):
  chi_s, chi_t, chi_u continuum bubbles
  per-channel DX=C for T / Γ_r
  ΔF_corr
  record r_schur, r_parquet_axb
  do not merge with Mix/SC residuals
```

#### 2.3.2 Keep the `DX=C` contract

Every “inverse” is allowed only as follows:

```text
solve_dx_eq_c(D, C) -> X
  1. D_reg = D;  if eta>0: D_reg += i η I   (R);  −iη on A (when the object is a Keldysh triad)
  2. Attempt LDLT. Fail if pivot |d_j| < pivot_eps
  3. On failure, LU with partial pivoting
  4. If both fail, throw. Pseudoinverse and truncated SVD forbidden
  5. Record residual r = || D_reg X - C || / max(1, ||C||)
  6. Do not store D^{-1}. Do not expose an (I-K)^{-1} symbol on the production API
```

`W` update, ladder, Dyson, and electron–ion Schur call only this function. Reuse existing Lindhard `linalg::solve_DX_eq_C` / `computeSchurComplement`. If a triad Langreth form is needed, place the same order inside Phase 1 (`D^R X^R=C^R`, `D^A X^A=C^A`, `D^R X^K=C^K−D^K X^A`). Do not include Keldysh `KeldyshBerezinian.hpp`.

`η` shield:

- Default `η=0` when that is possible. Record a raised value **as an input** only when the block is singular.
- Do not retune `η` after the fact to pass `r_schur`.
- At ion acoustic `ω→0`, `D_pp` becomes small on a different scale from the electron block because of the Fe mass. Do not force one `η` onto electrons and ions; log per-block `η_e`, `η_i`.

#### 2.3.3 Strict separation of convergence labels

Three **distinct CTest / log namespaces**.

| Label | mix | Residual | Pass meaning | Forbidden promotion |
|-------|-----|----------|--------------|---------------------|
| `HEDIN_SK_BASELINE` | `α=0.35` | Mix residual `r_G`, `r_D`, stage ledger | SK-damped Hedin iteration is finite and `λ=0` restoration holds | PHYSICS SC, Parquet SC |
| `SMOKE_OUTER_PARQUET` | `α=1.0` | **Algebraic** `r_schur`, `r_parquet_axb` | DX=C / channel GE machine residual | SC convergence, PHYSICS |
| `PHYSICS_SC` | — | — | **Always false in Phase 1** | No smoke may set this label true |

Guardrails (code):

```text
struct ConvergenceStamp {
  label                  // one of the three values above
  alpha
  r_mix_G, r_mix_D
  r_schur
  physics_sc_claimed     // always false. no setter
  parquet_sc_claimed     // always false
  a5_sc_complete         // always false
};

assert(!(label==SMOKE_OUTER_PARQUET && physics_sc_claimed));
assert(!(r_schur < 1e-12 && label==HEDIN_SK_BASELINE)); // forbid mixed labels
if (r_schur ~ 1e-15 && r_mix_G > tol)  // same pattern as 22_29
    record: algebraic_ok=1, sc_ok=0
```

Even if the `α=0.35` track reduces `r_mix`, do not raise `physics_sc_claimed`. The `α=1.0` smoke keeps `max_iter` small (for example 1–2) and inspects only `r_schur<1e-8`. A large Mix residual such as Outer `r_G≈0.15` is not a smoke failure. Conversely, a small Mix residual with a failed `r_schur` is a smoke failure.

Example log lines:

```text
track=HEDIN_SK_BASELINE alpha=0.35 r_mix_G=... r_schur=n/a physics_sc_claimed=0
track=SMOKE_OUTER_PARQUET alpha=1.0 r_schur=1.2e-15 r_mix_G=n/a physics_sc_claimed=0
```

#### 2.3.4 WT-projection limits and defaults

The code formula matches the user formula.

\[
\Sigma(q)\leftarrow \Sigma(q)+\Gamma(q)\odot\bigl(\Sigma(q{=}0)-\Sigma(q)\bigr)
\]

Limits (Fact+Inference):

- Samples only small `q` (`q_star_cutoff=0.1`) and the Γ point. This is not the Ward identity on the full default charge mesh `q̄~50`.
- The weight is an elementwise product with `Γ^R`. If `Γ=1`, this is an algebraic projection that pulls Σ toward the Γ-point value, not a discretization of the continuity equation `q·J=ωρ`.
- A decrease of residual `residual_after` does not prove current conservation.
- The continuum-jellium “Γ point” is the `q=0` limit. The kernel divides by `q`, so `q_floor` is required. As on the Stage 0 card, do not store the `q=0` value as the static limit.
- Applying charge WT unchanged onto spin channels can break Goldstone/Stoner signs.

Strategy:

- Phase 1 default: WT **diagnostic only** (record `residual_before/after`; Σ unchanged).
- Projection opt-in: flag `enable_wt_projection=false` by default.
- A run that enables projection must log `wt_projection=algebraic_partial`. PHYSICS/SC wording is forbidden.
- Majority/minority/transverse spin keep **per-channel** WT residuals. Do not correct spin Σ with charge WT.

#### 2.3.5 `EP_W` / `EP_D` opt-in

Default: Migdal, `K_ep=0`, `Γ_ep=g`.

Activation order (independent flags, default false):

1. Charge `W` is finite at `λ>0` and `r_schur` is recorded.
2. Ion `D`, or at least the `D_pp` Schur, is finite.
3. `EP_W`: embed `K_ep(q)=Re W^R(q,ω≈0)` onto ω. **XOR** with the Coulomb-ladder function. Do not use the same builder as the charge `nx=1` ladder (Keldysh contract).
4. `EP_D`: mode-diagonal static `Re D`. Default `𝒩` is 1. Do not silently zero `K_ep` with an acoustic mask.
5. A run with both enabled logs `K_ep_policy`. Promotion to the default production path is forbidden.

In Fe jellium the ion plasmon/acoustic scale is a factor `√(m_e/M_Fe)~3×10^{-3}`. Static `EP_D` projection must not mix the electron ω window with the ion ω window. dual-ω is **recorded only** in Phase 1; the default remains Migdal on the electron window.

---

## 3. FP-precision extension and fences for the KK integral

### 3.1 Fact — current precision terrain

**Lindhard**

- Production real type is `double`. Explicit instantiation in `Lindhard.cpp` is `double` only.
- `ScalarPhysical = std::floating_point<T>`. `float`/`double`/`long double` pass. `__float128` is usually not `std::floating_point`.
- `real_lindhard_kk`: if `τ < 0.02`, excised path (analytic Stratonovich + residual sinc); otherwise legacy softplus CPV. If `τ=0`, analytic piece only.
- Production KK nodes `N=128`. Manuscript option `N=16384`.
- `sinc_hilbert_transform` exists on the bridge, but the Stage 0 card states that production `real_lindhard_kk` does not call this function.
- `softplus_scaled`: residual cut when `|x|>40τ`. FP64 underflow comment.
- `T0LimitTest`: `τ=10^{-4}` vs `10^{-2}`, tolerance `1e-4`, and related checks. The name `t0_delta` is absent.
- `fd_only` / `pole_only` / `mixed` / `fallback_flag` / `UnpackedFP256`: **absent**.

**Keldysh KK**

- `SpectralKramersKronig.hpp`: FP64 accumulation. `double sum_R/A/K`.
- Grok Protocol: KK only on `Im Π^R`, `A=(R)†`, `K` kept from the bubble.
- `T` in `causalize_im_then_kk` is effectively the `complex<double>` branch.
- Outer residual sums use `long double`. No FP128/FP256 pipeline.
- `22_38_172`: `FP256→FP64` fence unimplemented.

### 3.2 Inference — where Fe mass and low T break FP64

1. **Ion reduced frequency.** At the same absolute `ω`, `ω̄_i = ω / E_{F,i}` is `~M_Fe/m_e~10^5` times larger than the electron value. If the sinc step `h=√(7π/N)` exceeds the ion continuum width, the CPV sum can collapse to 0, the same failure class as the Stage 0 `q̄=0.05` failure, now on the ion axis.
2. **Low-T electrons.** At `T=1 K`, `k_B T~3×10^{-6}` Ha. With Hodge Fe `E_F≈0.41` Ha, `τ~10^{-5}`. Excised path. The softplus argument `(γ−ξ²)/τ` is `O(10^5)`. FP64 `exp` is already guarded by `softplus`, but the KK-sum condition number grows.
3. **Crossover temperature `τ=0.02`.** Where the legacy and excised paths meet. Stage 0 locked that the two paths are not the same real part. The low-T ladder `80 K→…→1 K` is likely entirely `τ<0.02` for Fe electrons. Ions may be the opposite. The ladder must record **per-species `τ` and path tag** together.
4. **Auto-promote risk.** Hiding an FP64 failure and rerunning in FP128 breaks production bit reproducibility. The user requirement is monitoring and a **block on auto-promote**.

### 3.3 Proposal — precision pipeline

#### 3.3.1 Types

```text
enum class PrecisionRung { Fp64, Fp128, Fp256 };

Fp64   = double                          // production default; keep existing-path bits
Fp128  = software binary128 or long double
         (if platform long double is 80-bit, do not label it Fp128.
          in that case only software Fp128 is Fp128.)
Fp256  = UnpackedFP256
```

`UnpackedFP256` (new; minimal design that can proceed without external MPFR):

```text
struct UnpackedFP256 {
  double limb[4];     // non-overlapping expansion; the sum is the value
  int    exp_bias;    // optional. splits ion 1e-5 / electron 1e5 scales
  uint32_t flags;     // overflow, underflow, inexact, fallback
};
```

Boundary fences:

- Only in-kernel accumulation uses Fp128/Fp256.
- Public `evaluate_lindhard` and existing CTest expected values **remain Fp64**.
- The Phase 1 high-precision kernel is a new symbol `evaluate_lindhard_kk_rung(..., PrecisionRung)`.
- Do not force `__float128` into `std::floating_point`. High precision uses a separate concept `ExtendedReal`.

#### 3.3.2 Promotion pipeline (explicit request only)

```text
input: (q, ω, τ, γ, rung_request, allow_promote=false)

1. rung_request default Fp64.
2. Compute Im and KK Re in Fp64. Collect diagnostics:
     finite, ulp_budget, residual_cut_hits, path_tag
3. On failure, do not auto-rerun in Fp128.
     fallback_flag=1; the result is the Fp64 value plus the failure reason.
4. Use Fp128 or Fp256 only when the caller **explicitly** sets rung_request=Fp128 or Fp256.
5. Comparison run (audit): execute the same input on Fp64/Fp128/Fp256 **separately** and
     t0_delta_128 = |Re_128 - Re_64|
     t0_delta_256 = |Re_256 - Re_128|
     slope = log(t0_delta_256 / t0_delta_128)   // convergence slope
6. Downcast UnpackedFP256 → FP64:
     for each output
       ulp_error, overflow, underflow, sign_flip, fallback_flag
     if any hazard is present, do not write the downcast value into the production buffer
     audit_only=1.
```

Auto-promote block rules:

- `allow_promote` default false. Even if true, Phase 1 CTest allows only false.
- Do not insert a value with `fallback_flag=1` into `G` of the next Hedin iteration. Stop the iteration; label `PRECISION_HOLD`.
- On the Fe ion path, if `|χ_i|` is smaller than FP64 min, raise the underflow flag. Do not flush to 0.

#### 3.3.3 Path tags — `fd_only` / `pole_only` / `mixed`

These names label the existing implementation. They are not new physics.

| Tag | Condition | Implementation |
|-----|-----------|----------------|
| `pole_only` | `τ==0` (or the caller explicitly requests the T=0 limit) | Excised path, residual sum 0, analytic Stratonovich only |
| `mixed` | `0<τ<0.02` | Analytic piece + residual sinc |
| `fd_only` | `τ≥0.02` | Legacy softplus CPV |

Crossover fence: on the ladder, electron `τ_e` and ion `τ_i` may carry different tags. Do not cover both species with one tag.

Monotonicity and sign flags:

- Stage 0: static `Re χ̃<0` (density response).
- `sign_hold`: whether the static sign is retained as the ladder descends.
- `mono_hold`: whether `|Re χ(q→0,ω=0)+1|` or a designated sample moves in the recorded direction as `T` decreases. Failure is classified as a **path-mix/precision** candidate, not as a physics failure.
- Im oddness: `Im(−ω)=−Im(ω)`, `Im(0)=0`.

#### 3.3.4 Low-T ladder log schema

One JSONL line, or fixed-column CSV. Required keys:

```text
schema            = lindhard.phase1.kk_ladder.v1
git_lindhard      = ddcc132   (HEAD at run time)
branch            = feat/lindhard-phase1-port
species           = electron_majority | electron_minority | ion_fe
mass_ratio        = M/m_e
T_kelvin          = 80 | 40 | 20 | 10 | 4 | 1 | 0
tau               = k_B T / E_F_species
path_tag          = fd_only | pole_only | mixed
q_bar, omega_bar, gamma
rung              = Fp64 | Fp128 | Fp256
re, im
sign_hold         = 0|1
mono_hold         = 0|1
t0_delta          = |Re(T) - Re(T_prev)|     or versus T=0
t0_delta_128      = |Re_128 - Re_64|
t0_delta_256      = |Re_256 - Re_128|
fp_slope_128_256  = slope above
ulp_downcast      = FP256→FP64 ULP
overflow, underflow
fallback_flag
allow_promote     = 0
sinc_nodes        = 128 (production) or audit N
eta_shield
lindhard_jellium_dual_used = 0
physics_sc_claimed = 0
```

Ladder order: `80, 40, 20, 10, 4, 1, T→0`. At each step, majority/minority/ion are **separate** rows. `T→0` is `τ=0` `pole_only`.

Baseline `t0_delta`: keep the existing `T0LimitTest` unpolarized-electron regression `|Re(τ=10^{-2})−Re(τ=10^{-4})|≤10^{-4}`. Do not copy that number onto ions for the Fe-ladder `t0_delta`; record the **measured value as the baseline** on the first audit run, then later regressions inspect only relative change against that record. Do not plant a fake expected value before measurement.

#### 3.3.5 sinc / KK implementation notes

- High-precision accumulation uses Kahan or rung-native addition. Do not reduce an Fp256 path with FP64 `transform_reduce`.
- The CPV-kernel resonance tolerance `1e-13` is an FP64 value. On Fp128/256, redefine it with that rung’s epsilon and leave a log.
- Keep production `N=128`. Sweep `N` only in audits.
- Do not reopen Stage 0 card §1. The high-precision path must reproduce the card’s `−1` limit under the **same convention** and must not introduce a new prefactor.

---

## 4. File, header, and test layout, plus build/verification plan

### 4.1 Directories (at implementation time, branch `feat/lindhard-phase1-port`)

Fit the requested paths to the Lindhard convention (`simulator/` is the CMake root).

```text
simulator/include/mosaiq/lindhard/phase1/
  Phase1Guards.hpp          // lock constants, norb!=8, dual_used=0, physics_sc=0
  PrecisionRung.hpp         // Fp64/128/256, UnpackedFP256, DowncastAudit
  TriadSpan.hpp
  HedinKernelView.hpp
  KbeBoundary.hpp
  FeJelliumState.hpp        // n, ζ, T, M_Fe, r_s, k_Fσ
  SpinChannelMap.hpp
  DxEqC.hpp                 // LDLT→LU + η, residual. no inverse API
  HedinLoop.hpp             // stage-machine declaration
  ParquetContinuum.hpp      // s/t/u smoke, no 676
  KkLadderLog.hpp           // schema v1
  ConvergenceStamp.hpp

simulator/src/lindhard/phase1/
  FeJelliumState.cpp
  SpinChannelMap.cpp
  DxEqC.cpp
  HedinLoop.cpp
  ParquetContinuum.cpp
  KkPrecision.cpp
  KkLadderAudit.cpp
  CMakeLists.txt            // or list sources in the parent CMake

simulator/tests/phase1/
  test_phase1_interaction_on.cpp
  test_phase1_dx_eq_c_fallback.cpp
  test_phase1_kk_precision_ladder.cpp
  test_phase1_label_firewall.cpp
  test_phase1_channel_isolation.cpp
  CMakeLists.txt
```

Existing files are **called only** by Phase 1.

- `engine/Lindhard.hpp` — signature unchanged
- `engine/LongitudinalSpin.hpp`, `TransverseSpin.hpp`, `StonerSpin.hpp`, `ScrLambda.hpp`
- `core/LinalgUtils.hpp`, `core/SuperMatrix.hpp`, `engine/Berezinian.hpp`
- `engine/RPA.hpp` — charge regression only. Do not insert spin `I`

The public bridge `include/mosaiq_lindhard/` is a Keldysh consumption contract, so Phase 1 headers are not placed there. When `MOSAIQ_LINDHARD_AS_SUBPROJECT=ON`, do not expose Phase 1 to the parent.

No `src/quarkyon/`. Do not add a Keldysh include path to the Phase 1 target.

### 4.2 Module responsibilities

| Module | Responsibility | May call | Must not call |
|--------|----------------|----------|---------------|
| `FeJelliumState` | `M_Fe`, `ζ`, `k_Fσ`, `τ_σ`, `τ_i` | `ChemicalPotential` Path B spin | `fermi_wavevector_from_rs` used as `k_Fσ` |
| `SpinChannelMap` | Majority/minority/transverse/charge assembly, `g_s` once | Stage 2–4 API | Zeta-RPA, `7/40` |
| `TriadSpan` / `HedinKernelView` | RAK views, P/W/Γ/Σ placement | — | Releasing owned buffers |
| `KbeBoundary` | Steady vs TwoTime tag | Steady field | KBE time advance, Wigner–Moyal |
| `DxEqC` | LDLT→LU, η, residual | `LinalgUtils` | `inv()`, SDet claims |
| `HedinLoop` | `P→…→Mix`, default α=0.35 | Modules above | Outer 676, Dual-Res |
| `ParquetContinuum` | s/t/u smoke α=1.0 | `DxEqC` | Device 676, SC labels |
| `KkPrecision` | Rungs, downcast audit | High-precision reimplementation of Lindhard KK internals | Auto-promote |
| `KkLadderAudit` | 80 K…T→0 logs | `KkPrecision` | Changing the production default path |
| `ConvergenceStamp` | Label firewall | — | `physics_sc_claimed=true` |

### 4.3 CMake / CTest

```text
option MOSAIQ_LINDHARD_BUILD_PHASE1  default OFF
  OFF: existing 25 tests and production CLI unchanged
  ON : mosaiq_lindhard_phase1 static library
       link: mosaiq::lindhard (existing)
       CTest:
         Phase1InteractionOnSmoke
         Phase1DxEqCFallback
         Phase1KkPrecisionLadder
         Phase1LabelFirewall
         Phase1ChannelIsolation
```

Compile: same as existing, `-Wall -Wextra -Wpedantic -Werror`, C++20. Phase 1 tests use `-UNDEBUG`.

Place `compile_flags.txt` in `src/lindhard/phase1/` and `tests/phase1/`. Follow the README clangd rule.

Existing `ctest` 25 must pass with Phase 1 OFF and ON. If ON changes existing expected values, fail.

### 4.4 Test contracts

#### A. Interaction-ON smoke — `Phase1InteractionOnSmoke`

**Inputs**

- Fe density seed: Hodge unpolarized `r_s≈2.1169` used as **density only**. Two runs: `ζ_seed=0` and small `ζ_seed=0.05`.
- `M_Fe/m_e = 55.845 * 1836.15267343` (or the same documented constant).
- `λ ∈ {0, 0.25, 1}`.
- Mesh: small `(q,ω)` smoke. Do not claim SCR on the charge `q̄=50` mesh.
- `α=0.35`, small `max_iter` (for example 3). CS stub, WT projection off, Migdal, Parquet off.

**Expect**

- `λ=0`: `||W||=0`, `||Σ||=0`, `G=G₀` (tolerance recorded).
- `λ>0`: charge `||W||` increases. When spin `I_eff=λ I`, Stoner `I=0` restoration (`λ=0`) matches Stage 4.
- Majority/minority `k_F` split; if `ζ=0`, the two surfaces coincide.
- `D_pp` mass is Fe. Fail if hydrogen `1836` is used.
- `physics_sc_claimed=0`, `lindhard_jellium_dual_used=0`.
- Stage ledger contains `P,W,Gamma,Sigma,CS,WT,G,Mix` (`D` if ions).

**Fail**

- A spin argument was added to `evaluate_lindhard`.
- Stoner `I` was applied to the ion block.
- Double `g_s` makes the `ζ=0` static charge sum disagree with the Stage 1/2 gates.
- `W≠0` at `λ=0`.
- Label recorded as `PHYSICS_SC`.

#### B. `DX=C` fallback — `Phase1DxEqCFallback`

**Inputs**

1. Existing Berezinian analytic fixture `N_e=2,N_p=1`, `D=[2]`, `η=0`.
2. Symmetric `D` whose LDLT pivot is below `1e-14`.
3. Fully singular `D=0`, `η=10^{-3}`.
4. Triad Langreth: a small cell with `D^K≠0`.

**Expect**

- (1) `X=C/D`; Schur `Ã` matches hand calculation to `1e-13`. Same numbers as existing `BerezinianTest`.
- (2) LDLT fails → LU succeeds. Log `solver=LU`, `ldlt_fallback=1`. Residual `||DX−C||<1e-10` (smoke) and, if possible, `<1e-12`.
- (3) Finite after `η`. If `η=0`, throw. Residual recorded.
- (4) `X^K` satisfies `C^K−D^K X^A`.
- No explicit `D^{-1}`. Do not use SDet as a pass condition of this test. (Existing Berezinian values may be compared only as **regression numbers**; Phase 1 claim wording is forbidden.)

**Fail**

- LU not attempted after LDLT failure.
- Singular `D` passed without `η`.
- Residual merged with Mix/`r_G` into one number.
- `r_schur~1e-15` printed as SC success.

#### C. KK precision ladder — `Phase1KkPrecisionLadder`

**Inputs**

- Species: majority, minority, ion_fe.
- `T = 80,40,20,10,4,1,0` K.
- Sample `(q,ω)`: near static + one point inside the continuum. Fe `E_F` computed at run time.
- Rung: default Fp64. Explicit reruns of Fp128, Fp256 under an audit flag.
- `allow_promote=0`.

**Expect**

- Schema v1 required keys on each row.
- Low-T electrons are `mixed` or `pole_only`. If `τ≥0.02`, `fd_only`.
- At `T→0`, `pole_only`, static sign negative (density response, Stage 0).
- `sign_hold=1` (static samples).
- Fp64 production path matches existing `evaluate_lindhard` bitwise or within documented tolerance.
- Explicit audit records `t0_delta_128`, `t0_delta_256`, and the slope. First run **measures** the baseline.
- FP256→FP64 downcast audit: overflow/underflow/ulp/`fallback_flag`.
- An auto-promote attempt fails the test (block confirmed).

**Fail**

- After an Fp64 failure, an Fp128 result is silently returned as the production value.
- Ion and electron share the same `τ` tag.
- `sinc` of production Im adopted as the Stage 0 real part.
- Ion mass 1836.
- Dual-Res file read.

#### D. Label firewall — `Phase1LabelFirewall`

- In the `α=1.0` Parquet smoke, even if `r_schur<1e-8`, `physics_sc_claimed==0`.
- Same if the `α=0.35` Hedin smoke reduces the Mix residual.
- No `PHYSICS PASS` string in smoke logs.

#### E. Channel isolation — `Phase1ChannelIsolation`

- Fail if the transverse path calls `coulomb_potentials_rational` / `evaluate_zeta_rpa_matrix`.
- Throw if a `norb==8` field is constructed.
- Throw if a stepper is called on `TwoTimeContour`.

### 4.5 Verification order (after implementation)

1. Phase 1 OFF: existing `ctest` 25/25.
2. Phase 1 ON: 25 + Phase 1 tests.
3. Dual-Res sha/mode/mtime unchanged (Keldysh read only).
4. Confirm `git -C MosaiQ-Keldysh status` was not dirtied by this work.
5. Confirm logs show `physics_sc_claimed=0`.

At the time of this report there is no implementation, so the checks above are not yet an execution target.

---

## 5. Fact / Inference / Proposal split and open risks

### 5.1 Fact (confirmed from code, seal, and checkpoint)

1. Lindhard `ddcc132`; spin Stages 0–5 and Berezinian `DX=C` are in the tree. CTest 25.
2. Production ion mass ratio is `1836.15267343`. Fe mass is absent from Lindhard constants.
3. `evaluate_lindhard` has no spin argument. Production KK does not call `sinc_hilbert_transform` directly.
4. KK path split is `τ<0.02` excised vs legacy. Instantiation is `double`.
5. Keldysh `KeldyshComponent` is the R/A/K triad. `HedinPentagram` and SC stages `P→W→Γ→Σ→CS→WT→G→[D]→Mix` exist.
6. SK mix default `α=0.35`. Mix is `(1−α)old+α new`.
7. `W` and the Coulomb ladder solve `(I−KP)X=RHS` with `solve_langreth_DX_eq_C`.
8. WT projection is the elementwise product `Σ += Γ ⊙ (Σ(Γ)−Σ(q))`, small q.
9. Migdal `K_ep=0` is the default. `EP_W`/`EP_D` are opt-in.
10. CS default is tree-level stub.
11. `r_schur` is the Schur GE `AX=B` residual. Gate `1e-8`. In 22_29, `~1e-15` and `r_G~0.15` coexist.
12. 676 is the AE Device super dimension. The Parquet 676 module is `NOT Parquet SC`.
13. `chi_spin_retarded` export is the zero matrix. `spin_polarized` default 0.
14. Keldysh consumes Lindhard only through the `mosaiq::lindhard` `η≡0` bridge.
15. `TriadSpan`/`HedinKernelView`/`KbeBoundary`/`UnpackedFP256`/`fd_only` log schema are unimplemented.
16. Dual-Res seal sha/mode/mtime held. `src/quarkyon/` absent.
17. Branch `feat/lindhard-phase1-port` absent.
18. After requested checkpoint `b6a6be91`, local `origin/main` is `ba90e76`. Stamp-freeze wording is in `22_38_172`.
19. Hodge bcc Fe is the unpolarized 4s density baseline and was used for Lindhard static-screening checks.
20. Doc 30/31 are Design-Only. Doc 31 does not authorize Transfer land.

### 5.2 Inference (follows from structure; not yet measured)

1. The user type names are port vocabulary that **newly** plants unimplemented Keldysh contracts onto Lindhard continuum. Importing Keldysh headers pulls in 676 / crystal meshes.
2. Fe `M/m_e~10^5` pushes ion `τ_i` and `ω̄_i` onto different orders of magnitude from electrons. FP64 KK and `N=128` sinc may break first on the ion axis.
3. On the low-T ladder, electrons are almost always on the excised path; ions may be `fd_only`. Binding both to one path tag makes the audit false.
4. `r_schur~1e-15` is backward stability of a small dense GE, not a Hedin fixed point. 22_29 already shows that split numerically.
5. WT projection remains a partial algebraic correction on continuum jellium. “Fixing” a Goldstone transverse mode with this projection can collide with the Stage 3 gate.
6. Using Hodge `r_s` as a density seed is possible, but the 4s `Z=2` unpolarized model does not give majority/minority occupancy of spin-polarized Fe.
7. Existing `computeBerezinian` SDet values remain in Phase 2 regression, but using them as a Phase 1 Hedin-closure metric collides with the user prohibition.
8. The local Keldysh dirty tree and documents after `ba90e76` do not replace the reference checkpoint.

### 5.3 Proposal (design to adopt at implementation time)

1. Work only on branch `feat/lindhard-phase1-port`. Default CMake `MOSAIQ_LINDHARD_BUILD_PHASE1=OFF`.
2. Introduce the types, loop, labels, and log schema of §1–4 inside Lindhard. No Keldysh link.
3. Fe mass and polarization state are owned only by the Phase 1 context. Keep production `PlasmaContext` defaults.
4. Production uses `SteadyQOmega` only. `TwoTimeContour` is a rejecting stub.
5. DX=C + η + LDLT→LU. Residuals recorded separately. No SDet/inverse claims.
6. `α=0.35` Hedin baseline and `α=1.0` Schur smoke are different tests and different labels.
7. WT projection, EP_W, EP_D, Parquet, and CS one-loop default off.
8. KK high precision uses an explicit rung. Auto-promote blocked. Ladder log schema v1.
9. Public ODR bridge and Stage 0 card §1 are unchanged.
10. This report alone does not start implementation. Implementation waits for a separate directive.

### 5.4 Items that require a Keldysh `AUTH` ticket

The items below must not proceed on the Lindhard port alone; they require a **separate AUTH**. The current checkpoint is `authorized=0`, AUTH=NONE. Live definitions are in [`open_questions.md`](open_questions.md).

`lindhard_jellium_dual_used=1` is **not** an AUTH ticket. It remains a permanent non-equivalence guard. Held values stay `lindhard_jellium_dual_used=0` and `dualres_reads=0`.

| ID | Item | Reason |
|----|------|--------|
| AUTH-K1 | External contract and artifact boundary changes | Separate from `lindhard_jellium_dual_used=1` |
| AUTH-K2 | Lifecycle changes beyond read-only inspection for the sealed Dual-Res artifact | Seal `a72071c7…8f3b6`, mode `0o444`, all-electron core / core-valence / valence k-mesh provenance |
| AUTH-K3 | Explicit external ingest of Lindhard outputs or smokes into Keldysh | No direct source injection into Keldysh `src/` |
| AUTH-K4 | Spin-channel ownership changes for Keldysh `chi_spin_retarded` | Currently owned by Keldysh / Stage design |
| AUTH-K5 | Opening Keldysh `spin_polarized=1` and KBE `n_spin=1` | Currently 0. Owned by Keldysh |
| AUTH-K6 | Explicit external comparison or benchmark contracts between `Π₄` / 676 and Lindhard smokes | Separate from the 676 / Dual-Res `Π₄` porting prohibition |
| AUTH-K7 | Spin-block `spin_degeneracy=2` reapplication policy changes | Stage 1 `g_s` ownership |
| AUTH-K8 | Top-level PHYSICS PASS / `gaps_closed` / `production_d_pi_closed_claimed` promotion | Checkpoint stamps |
| AUTH-K9 | Initiating `src/quarkyon/` or Doc 30 modules | Design-Only |
| AUTH-K10 | Initiating Doc 31 propagator transfer or Hodge embed | Design-Only |
| AUTH-K11 | Artifact / schema manifest exchange for external contract verification | Excludes direct CMake linking of Lindhard Phase 1 headers into Keldysh |
| AUTH-K12 | New AUTH-gated live runs beyond the sealed `0o444` artifact | After the deadline, AUTH=NONE. The sealed artifact stays read-only |

Implementation inside the Lindhard repository is **design-possible** without Keldysh AUTH; the tickets above become required the moment those results enter an external contract, a Keldysh ingest, or a Keldysh physics slot.

### 5.5 Open risks

| Risk | Content | Mitigation |
|------|---------|------------|
| Polarized Fe state unset | Code does not know `ζ`, `Δ`, majority/minority occupancy | Keep as input parameters; do not plant literature numbers before measurement |
| Ion KK collapse | `N=128`, FP64, `M~10^5` | Ladder audit, auto-promote forbidden, do not hide failure |
| Path mix | Electron/ion `τ` carry different tags | Per-species `path_tag` |
| Label contamination | Reading `r_schur` as SC | `ConvergenceStamp` firewall |
| Stage 0 reopening | High-precision KK introduces a new prefactor | Card §1 unchanged; regression is the existing card |
| Double `g_s` | `D_σ` and unpolarized `D` and Keldysh `×2` | Keep the Stage 1 table |
| Charge-constant leak | `W_ζ`, `0.01`, `7/40` | Channel-isolation test |
| Existing 25-test regression | Phase 1 touches the kernel | Kernel unchanged; Phase 1 default OFF |
| Checkpoint drift | Local Keldysh `origin/main` ≠ `b6a6be91` | Reference is `b6a6be91` source + seal. Ignore dirty tree |
| Bridge ABI | Phase 1 placed in `mosaiq_lindhard` public headers | Public bridge unchanged |
| Apple `long double` | 80-bit mistaken for Fp128 | Only software Fp128 is Fp128 |
| `__float128` vs `ScalarPhysical` | Concept rejection | Separate `ExtendedReal` |
| WT vs Goldstone | Projection creates a transverse gap | WT default diagnostic only |
| EP_D window mix | Ion static D on electron ω | dual-ω recorded; default Migdal |
| Name collision | Lindhard docs “Phase 1” is the existing two-component plasma | Name the new track as the `lindhard/phase1` port |
| Implementation authority | This request is a report | Code not written |

### 5.6 Explicit non-claims

- Not PHYSICS PASS. Not SC closure. Not Parquet SC. Not Transfer land.
- Dual-Res unused. `lindhard_jellium_dual_used=0`.
- No 676 Outer port. No `quarkyon`. No Wigner–Moyal. No `norb==8`.
- No Keldysh modification. Sealed-file access is read · stat · sha only.
- `feat/lindhard-phase1-port` has not yet been created.

---

## 6. One-line order before implementation (only if directed)

1. Branch `feat/lindhard-phase1-port` from `ddcc132`.  
2. Guard headers and label firewall.  
3. `TriadSpan` / `HedinKernelView` / `KbeBoundary` / Fe state.  
4. `DxEqC` fallback test.  
5. `λ=0` restoration smoke.  
6. KK rungs + ladder log (first run measures the baseline).  
7. Short `α=0.35` Hedin iteration.  
8. `α=1.0` continuum Parquet smoke.  
9. Re-pass the existing 25 tests.  
10. Reconfirm Keldysh/Dual-Res invariance.

Until then, this document is an implementation plan, not an authorization to start.
