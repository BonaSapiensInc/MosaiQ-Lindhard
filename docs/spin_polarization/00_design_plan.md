# Spin-polarized extension — design plan (Kim–Moriya)

**Status:** Design only. Not authorized for implementation. Production default stays multi-component Zeta-RPA on the unpolarized electron–ion charge channel.  
**Baseline:** Working tree of `MosaiQ-Lindhard` at HEAD `ae914d1`, plus the uncommitted static-`S` ω-cut. This note does not retune that baseline.  
**Parents:** [`../theory.md`](../theory.md) · [`../zeta_rpa_integration.md`](../zeta_rpa_integration.md) · [`../simulator_architecture.md`](../simulator_architecture.md)  
**Sibling constraint:** `MosaiQ-Keldysh` EO `22_38_24` / `22_38_25` / `22_38_30`. `Sermo Levis` is the name `22_38_30` gives the Keldysh numerical core. There is no Sermo Levis header or magnetic-field API in this tree.  
**Companion:** [`01_wigner_boundary.md`](01_wigner_boundary.md) records the `MosaiQ-Wigner` external boundary and the stage `0–2` jellium prerequisites. [`02_stage0_spec_card.md`](02_stage0_spec_card.md) records the manuscript comparison, the locked Stage 0 card, and the checks that must fail. [`03_followup_roadmap.md`](03_followup_roadmap.md) collects post–Stage-5 sequencing (completion checklist, Release/Zenodo hold, external unchecked items) and points here for the transverse dynamical Im design. This file keeps the Kim–Moriya verdict and the stage `0→5` exit rules, including Stages 1–5 designs and the Stage 3 dynamical $\operatorname{Im}\chi_\perp$ extension design. Do not copy those rules into the companions.

---

## 0. Verdict

A Kim–Moriya spin-polarized layer **does not sit on the current production path**.

What can be reused is the single parabolic-band bubble `evaluate_lindhard(q̄, ω̄, τ, γ)`. Everything else in the live stack is a charge-channel object for one unpolarized Fermi surface plus a heavy ion fluid. Using it as a spin theory would lock in four errors:

1. **The bubble is one Fermi surface.** Longitudinal ↑/↓ can become two rescaled calls only after the reduced static limit is frozen. The transverse bubble (exchange splitting `Δ`, occupations `f↑ − f↓`) is not that function. `branch_xi` is `ξ = (ω̄/q̄ ± q̄)/2` for one surface.
2. **Static limit, sign, and the Re–Im Hilbert relation are not locked.** Stoner `IN(0) = 1` reads Re. Mode-coupling `λ` integrates Im. No test asserts that production Re is the Hilbert transform of production Im. The Appendix D gate (`|ΔRe| ≤ 2`, Im tolerance `4`) passes a factor-of-four Im mismatch and a low-frequency Re sign disagreement.
3. **Charge-model constants must not enter the spin channel.** `W_ζ` (`α = 0.05`, provisional), Coulomb softening `0.01`, and the static-`S` factor `(3/(2π))·(7/40)` each move a magnetic scale by `O(1)` if they are reused as exchange, transverse interaction, or `⟨m²⟩`.
4. **This extension does not fill Keldysh’s crystal `(k, q)` or magnetic slot.** Keldysh consumes `mosaiq::lindhard` only as an `η ≡ 0` divided difference. `chi_spin_retarded` on the inspected export paths is a zero matrix. A jellium SCR spectrum is not that object. Crystal momentum transfer stays in Keldysh.

Until item 2 is closed, a spin-polarized “validation” can pass with the wrong Stoner denominator and an inconsistent fluctuation integral.

---

## 1. Where the methodology fits, and where it breaks

### 1.1 Structures

**Moriya SCR** (self-consistent renormalization of spin fluctuations), in the usual weak-itinerant skeleton:

$$
\chi^{-1}(q,\omega)
=
\chi_0^{-1}(q,\omega)
-
I
+
\lambda,
\qquad
\langle m^2 \rangle
\sim
\int
\coth\!\left(\frac{\omega}{2T}\right)
\operatorname{Im}\chi(q,\omega).
$$

`λ` is fixed by mode–mode coupling so that the mean-square spin matches that integral. The controlled regime is three-dimensional, long-wavelength, low-frequency, small magnetization, and `1 − IN(0)` near zero.

**Kim (D.J. Kim) form.** Same-spin Lindhard bubbles `χ↑`, `χ↓` plus one transverse bubble are assembled into charge, longitudinal spin, and a lattice/ion displacement. The ion enters because an electron density fluctuation pulls the ions. That is a charge coupling, not a spin ladder on the ion.

**Live engine.** Homogeneous 3D electron–ion jellium. One density `n = 3/(4π r_s³)`, one `k_F = (9π/4)^{1/3}/r_s`, one `γ = μ/E_F`. Production response is the charge matrix `{χ_ee, χ_ii, χ_ei}` with

$$
\varepsilon
=
(1 - \chi_e v_{ee})(1 - \chi_i v_{ii})
-
\chi_e \chi_i v_{ei}^2,
$$

and Zeta-RPA replacing `v → W_ζ v` on that charge ladder. Ions use mass `1836.15267343 m_e` and the same `k_F` formula. `v_ee = v_ii = −v_ei = 4π/(q̄² + 0.01²)`.

### 1.2 Contact and gap

| Piece | What actually overlaps | What does not |
|-------|------------------------|---------------|
| Dynamical bubble | Real-axis Im and finite `τ` exist, so an SCR integrand is *possible* | Production dresses **charge** Coulomb with `W_ζ`. `I` and `λ` are not `W_ζ` |
| Plasma gate `Γ ≥ 10` or `r_s ≥ 5` | At `Γ = 0`, `W_ζ = 1` | Plasma `Γ` and Stoner `IN(0)` are different axes. Turning SCR on at the Zeta gate ties a charge local-field switch to magnetic criticality |
| Longitudinal, small magnetization | Two calls with `q` reduced by each `k_{Fσ}` are a *candidate* | Only if the reduced `q → 0, ω = 0` limit is known in DOS units. It is not. Present DOS is one factor `D = 3n/(2E_F)` |
| Transverse, finite magnetization | None | One-surface `ξ±` has no `Δ` and no `f↑ − f↓`. No path enforces a Goldstone mode (`q → 0`, `ω = 0`, transverse gap `0`). Longitudinal-only SCR breaks spin rotation |
| Grid | SCR wants `q̄ ≪ 1`, `ω̄ ≪ 1` | CLI default `q̄ ∈ [0.1, 50]`, dynamic export `ω̄ ≤ 6.5`, static integral `ω̄ ≤ 30`. The Kohn anomaly (`q̄ ∼ 2`) and the high-energy continuum dominate a fluctuation integral over that mesh |
| Ion | Kim’s ion is a charge displacement driven by electron density | `{ee, ii, ei}` matches that **charge** block only. Putting `I` or `λ` on `ii` or on `v_ei = −v` enhances the ion as if it were a spin species |

A fluctuation integral over the default mesh is not an SCR calculation. `λ` would be set by regions where the long-wavelength mode expansion does not hold.

---

## 2. Collisions with the current conventions

### 2.1 Three real/imaginary prefactors

Production code, not the Appendix test:

| Object | Factor in code | Role in a spin layer |
|--------|----------------|----------------------|
| `imaginary_lindhard` | `−(π/q)(soft_n − soft_p)` | Integrand of Moriya `λ` |
| `real_lindhard_kk` (production Re) | `(π τ)/(4q)` times the CPV sum. Cold path: analytic piece `/ (4q)` plus residual `π/(4q)` | Static value read by the Stoner denominator |
| `evaluate_gv_real_lindhard` | `(sum · h) / (−q)` | Third real part. `test_lindhard` does **not** require equality with KK; both must be finite, negative, and absolutely `< 10` at one reference point |

No test asserts `real_lindhard_kk = Hilbert(imaginary_lindhard)`.

Saved grid `simulator/output/output_t0_limit.dat` (`q̄ = 1`, `τ = 10^{-4}`, `γ = 1`, `ω̄ = 0.05…2.5`, 50 points):

| Comparison | Value on that grid | What the test allows |
|------------|--------------------|----------------------|
| Engine Im vs the engine’s own `τ → 0` formula (same `π/q` family) | max `2.18×10^{-4}` at `ω̄ = 1` | `5×10^{-4}` |
| Engine Im / Appendix D Im (`π/(4q)`) | `3.9997…4.0000` | absolute error `≤ 4` |
| Engine Re vs the test’s Appendix D Re | max finite error `1.411` at `ω̄ = 0.05` (engine `≈ −0.922`, Appendix expression `≈ +0.489`) | absolute error `≤ 2` |
| Appendix Re at `ω̄ = q̄ = 1` | NaN. `std::max` drops NaN, so the particle-hole edge is not in the max | gate stays open |

Consequences:

- A literature check written against the Appendix `π/(4q)` formula can pass while `λ` is integrating a spectrum four times larger.
- Stoner `IN(0) = 1` is fixed by static Re. A factor-of-four uncertainty in the reduced static limit moves the critical exchange by that factor.
- If Re and Im are not a Hilbert pair, `I` and `λ` are not two parts of one susceptibility.
- The Appendix gate is not a spin oracle. `std::max` also discards the NaN at `ω̄ = 1`.

### 2.2 Sign: screening versus Stoner enhancement

Low-frequency engine Re on that grid is negative, which is the density-response sign (`χ < 0`, charge dielectric `ε = 1 − vχ` screens when `v > 0`).

The magnetic-convention Stoner formula `χ / (1 − I χ)` with `I > 0` and `χ > 0` enhances as `Iχ → 1`. Inserting the engine bubble unchanged yields

$$
1 - I\chi_{\text{engine}} = 1 + |I\chi|,
$$

so the response **shrinks**. That is charge screening, not spin enhancement. Enhancement in the density-response convention requires the opposite sign on the spin-channel interaction. That sign dictionary is not in the code. Because the Appendix gate also accepts a positive Re, a comparison to Kim’s tables can pass on the wrong denominator.

### 2.3 `g_s` is applied in two layers

- The Lindhard kernel has no `g_s` argument.
- Unpolarized degeneracy is inside `D(E_F) = 3n / (2 E_F)`.
- Keldysh `BlochAeDualResAePi4Options::spin_degeneracy` defaults to `2` and is applied **outside** `lindhard_static_divided_difference`. The header forbids a second Baym factor of 2.
- `spin_polarized = 0` in the Keldysh checkpoint means `n_spin = 2` in the collision/coherent steppers. There is no matching switch in Lindhard.

A spin extension that calls the kernel per spin, multiplies by `D_σ`, and then inherits `Π₄`’s factor `2` doubles longitudinal and transverse blocks together. `⟨m²⟩` and any temperature scale tied to it move with that factor. Ownership has to be one line: whether the kernel is per spin, whether DOS is the sum, and whether `Π₄`’s `×2` applies only to charge assembly.

### 2.4 One `(n, k_F, γ)` and the `{ee, ii, ei}` matrix

`k_F = (9π/4)^{1/3}/r_s` is one unpolarized surface. A polarized state needs

$$
k_{F\sigma} = (6\pi^2 n_\sigma)^{1/3}, \qquad \gamma_\sigma = \mu_\sigma / E_{F\sigma},
$$

with `n↑ + n↓ = n`. Reusing `fermi_wavevector_from_rs` inside a spin block freezes the majority surface at the unpolarized `k_F`.

The production matrix is species `{ee, ii, ei}`, not spin. Relabeling it as ↑/↓ turns the ion into a spin species. Transverse spin must not see `coulomb_potentials_rational`. Longitudinal Kim coupling may see Coulomb, but only the charge block, and only after softening is treated as a charge regulator rather than an exchange.

### 2.5 Jellium constants, if leaked into spin

| Constant | Locked meaning | Distortion on a spin channel |
|----------|----------------|------------------------------|
| `W_ζ = f ζ(1+f)`, `f = 0.05 Γ / (1 + r_s^{-1} τ)`, marked provisional in `Constants.hpp` | Charge-ladder weight. `Γ → 0` gives `W_ζ = 1` | At `τ → 0`, `Γ = 10`: `f = 0.5`, `ζ(1.5) ≈ 2.612`, `W_ζ ≈ 1.31`. Multiplying `I` by this shifts the distance to criticality by about 30%. `α = 0.05` is not a magnetic fit |
| `v = 4π / (q̄² + 0.01²)`, `v_ei = −v` | Softened charge interaction | Transverse spin should see contact `I` only. Softening cuts the `q → 0` charge pole at `0.01 k_F` and, if routed into the transverse block, puts a long-range charge pole on a contact channel |
| Static `S` factor `(3/(2π)) · (7/40)` | Comment in `StructureFactor.cpp`: `3/(2π)` maps the ideal `∫ −Im χ̃ → 2π/3` to 1; `7/40` calibrates the present charge matrix | Using it on the SCR integral multiplies spectral weight by `7/40` relative to that ideal-gas map, i.e. lowers it by `40/7 ≈ 5.7`. The factor was set so charge `S(q → ∞) → 1`, not so that `⟨m²⟩` matches a local-moment sum rule |

`select_response_pathway` may switch on `r_s ≥ 5` even when `W_ζ = 1`. Pathway selection and magnetic criticality must stay separate switches.

---

## 3. Module boundary

### 3.1 Do not widen `evaluate_lindhard`

Adding a spin index, `I`, or `λ` to `evaluate_lindhard` pulls the charge sum rules, the Zeta regression, and the Keldysh `η ≡ 0` bridge onto one signature. The transverse bubble still does not fit that signature, so the kernel grows while the transverse channel remains outside it.

**Rule.** The scalar bubble stays the audited one-surface kernel. Spin algebra and the fluctuation integral live in a layer above it. That layer does not call `evaluate_zeta_rpa_matrix`, `coulomb_potentials_rational`, or `reduced_lindhard_static_normalization`.

The public ODR bridge stays `mosaiq::lindhard`:

- `fermi_dirac_stratonovich`
- `lindhard_static_divided_difference` (`η ≡ 0`; returns `0` when `kT ≤ 0`, which is **not** the jellium kernel’s `τ = 0` step)
- `sinc_hilbert_transform` (standalone; Keldysh does not run it inside the static `Π₄` GEMM)

Keldysh `η > 0` uses its own Fermi–Dirac clip (`|x| > 40`) and a Lorentzian. It does not call the bridge. A spin design must not silently change the `η ≡ 0` divided difference.

### 3.2 Keldysh / Sermo Levis contract

There is nothing to link under the name Sermo Levis except the Keldysh numerical core named in `22_38_30`. The contract to write down, not to implement in this note:

| Keldysh object | Boundary |
|----------------|----------|
| `spin_polarized` (`0` ⇒ unpolarized, `n_spin = 2`) | Lindhard has no such flag. A future spin layer must not infer polarization from this integer until stage 1 names the owner of `g_s` |
| `spin_degeneracy = 2` on `Π₄` | Applied once, outside the bridge, for the charge/pair weight the assembler owns. Spin blocks do not inherit it |
| `η = 0` divided difference | Unpolarized pair weight in Hartree. Not a carrier of `I`, `λ`, or `q̄` |
| `chi_spin_retarded` | Zero matrix on the inspected HDF5 export paths. Do not fill it with jellium SCR. Units there are Hartree and fractional `(k, q)`, not `q̄ = \|q\|/k_F` |
| Crystal `(k, k−q)` and reciprocal `G` | Remain in Keldysh. `22_38_24` already forbids replacing `accumulate_channel_pi4` by `evaluate_lindhard` |

---

## 4. Stages `0 → 5`

Each stage is blocked on the previous one. None of them is the production default. Zeta-RPA, PolyLog-RPA, and the electron–ion charge matrix stay on their present pathway.

### Stage 0 — Lock the unpolarized charge bubble

**Do.** One statement, checked by a test that can fail, of:

- reduced `Re χ̃(q → 0, ω = 0)` and its sign,
- the Im prefactor (`π/q` versus `π/(4q)`),
- whether production `real_lindhard_kk` matches the Hilbert transform of `imaginary_lindhard` to a stated tolerance.

**Do not.** Treat Appendix tolerances `2.0` and `4.0` as that lock. Do not change the sign of `lindhard_static_divided_difference`. Do not add spin arguments to `evaluate_lindhard`.

**Exit.** A single convention card: density-response sign, DOS restoration, and Re–Im pair. Later stages cite that card and no other prefactor. The locked card, the manuscript factor of four, and the checks that must fail are in [`02_stage0_spec_card.md`](02_stage0_spec_card.md). They are not restated here. Giuliani and Vignale remains a cited reference and is not the standard for the card.

### Stage 1 — One owner for `g_s`

**Status.** Ownership is written here. The regression gate is `simulator/tests/test_stage1_gs.cpp` (`Stage1GsTest`). This is the only place that names who owns `g_s` for the Lindhard tree and for the Keldysh charge contract.

**Do.** Keep the table below as the single owner map. Kernel per spin or spin-summed is decided by the row, not by a new argument on `evaluate_lindhard`.

| Layer | Path in this tree (or contract) | Owner of `g_s` | Rule |
|-------|----------------------------------|----------------|------|
| Reduced bubble | `evaluate_lindhard`, `real_lindhard_kk`, `imaginary_lindhard` in `simulator/src/engine/Lindhard.{hpp,cpp}` | None | No `g_s` / spin argument. Return is reduced $\tilde{\chi}$ (Stage 0 card). |
| Unpolarized DOS | `density_of_states_at_fermi` / `susceptibility_in_natural_units` in `simulator/src/engine/RPA.hpp`; restore sites in `StructureFactor.cpp` `evaluate_rpa_response` | Lindhard assembly, once | $D=3n/(2E_F)$ already carries the unpolarized degeneracy. Natural $\chi=D\tilde{\chi}$. Do not multiply by another $2$. |
| Per-spin longitudinal (Stage 2) | `LongitudinalSpin.hpp` above the kernel; `Stage2LongitudinalTest` | Per-spin DOS $D_\sigma$ | Kernel called once per $\sigma$. DOS is $D_\sigma$. Do not also apply unpolarized $D$ or `spin_degeneracy`. |
| Keldysh `Π₄` | `BlochAeDualResAePi4Options::spin_degeneracy` (not a symbol in this repository) | Charge / pair assembly only | Default `2` is applied outside `lindhard_static_divided_difference`. Spin blocks do not inherit it. |

**Do not.** Add `g_s` to `evaluate_lindhard`. Apply $D$ both inside and outside the kernel. Let a new spin block default to `×2` or inherit `spin_degeneracy = 2`.

**Exit.** Unpolarized Lindhard path: reduced Stage 0 static $-1$, natural static $-D$, with $D$ applied once. `Stage1GsTest` fails a doubled-$D$ reconstruction. The Keldysh `Π₄` factor remains a charge-assembly contract outside this tree; it is not re-applied on a spin block from this repository.

### Stage 2 — Longitudinal calls only, above the kernel

**Status.** Unpolarized layer and Exit: `LongitudinalSpin.hpp`; `test_stage2_longitudinal.cpp` (`Stage2LongitudinalTest`). Path A: `make_polarized_longitudinal_pair*`; `test_stage2_polarized.cpp` (`Stage2PolarizedTest`). Path B: `density_prefactor_spin` / `find_chemical_potential_spin` in `ChemicalPotential.hpp`; `resolve_gamma_spin*` / `make_polarized_longitudinal_pair_path_b_from_zeta*` in `LongitudinalSpin.hpp`; `test_stage2_path_b.cpp` (`Stage2PathBTest`). Stage 0 ([`02_stage0_spec_card.md`](02_stage0_spec_card.md) §1) and Stage 1 (`g_s` table above, `Stage1GsTest`) stay as locked prerequisites. Do not widen `evaluate_lindhard` with a spin or polarization argument.

**Do.** A type above the kernel for $\sigma \in \{\uparrow, \downarrow\}$ with

$$
n_\uparrow + n_\downarrow = n,
\qquad
k_{F\sigma} = (6\pi^2 n_\sigma)^{1/3},
\qquad
E_{F\sigma} = k_{F\sigma}^2 / (2m),
\qquad
\tau_\sigma = k_B T / E_{F\sigma},
\qquad
\gamma_\sigma = \mu_\sigma / E_{F\sigma}.
$$

**Inputs.** Total density $n$ with polarization

$$
\zeta = (n_\uparrow - n_\downarrow)/n, \qquad |\zeta| < 1,
$$

so $n_\uparrow = (1+\zeta)n/2$, $n_\downarrow = (1-\zeta)n/2$; or supply $(n_\uparrow, n_\downarrow)$ directly and assert $n_\uparrow + n_\downarrow = n$. Shared absolute temperature $T$ maps to $\tau_\sigma = k_B T / E_{F\sigma}$: when $E_{F\uparrow} \neq E_{F\downarrow}$, necessarily $\tau_\uparrow \neq \tau_\downarrow$. Absolute momentum maps as $\bar{q}_\sigma = |q|/k_{F\sigma}$ (and $\bar{\omega}_\sigma$ with $E_{F\sigma}$). Same-spin longitudinal response is two calls to the existing scalar:

$$
\tilde{\chi}_\sigma = \texttt{evaluate\_lindhard}(\bar{q}_\sigma, \bar{\omega}_\sigma, \tau_\sigma, \gamma_\sigma).
$$

Natural units restore with the per-spin DOS once: $D_\sigma = 3 n_\sigma / (2 E_{F\sigma})$ (same form as Stage 1’s unpolarized $D$, with $(n_\sigma, E_{F\sigma})$). Do not also apply unpolarized $D$ or Keldysh `spin_degeneracy`. Reuse single-surface helpers (`fermi_energy_from_kf` / `density_of_states_at_fermi`) where they already match; do not put that state type inside `PlasmaSpecies` / `{ee, ii, ei}`.

**$\gamma_\sigma$ paths (keep separate).**

| Path | Role | Boundary |
|------|------|----------|
| **A. Caller-supplied** | Factory stores the given $\gamma_\sigma$ (and $\tau_\sigma$). | Card / cold gates use $\gamma_\sigma = 1$ per surface. Does not call `find_chemical_potential`. `make_longitudinal_spin_species`, `make_polarized_longitudinal_pair`, and `make_polarized_longitudinal_pair_from_zeta*` are Path A. |
| **B. Single-spin solve** | `find_chemical_potential_spin` / `density_prefactor_spin` $= \tau^{3/2} k_F^3/(4\pi^2)$; layer helpers `resolve_gamma_spin*` and `make_polarized_longitudinal_pair_path_b_from_zeta*`. | Existing `find_chemical_potential` / `density_prefactor` $= \tau^{3/2} k_F^3/(2\pi^2)$ stay on the **unpolarized** $(n, k_F)$ contract used by `StructureFactor`. Do **not** pass $(n_\sigma, k_{F\sigma})$ into that unpolarized API unchanged. Path B requires $\tau_\sigma > 0$. Unpolarized FD regressions stay in `test_fermi_dirac`. |

**Unpolarized recovery** ($\zeta = 0$, i.e. $n_\uparrow = n_\downarrow = n/2$). Required numerical gates; `Stage2LongitudinalTest` must keep passing after any polarized extension:

1. **Identity.** $k_{F\sigma}(n/2) = (3\pi^2 n)^{1/3}$. That is the unpolarized Fermi surface from total $n$ with $n_\sigma = n/2$. `fermi_wavevector_from_rs` remains the charge-path helper only and is not the definition of $k_{F\sigma}$ (its locked `nine_pi_over_four_cbrt` is not retuned here and need not match $(3\pi^2 n)^{1/3}$).
2. **Reduced.** Each spin call at Stage 0 card state ($\tau_\sigma \to 0$, $\gamma_\sigma = 1$, $\omega = 0$, then $\bar{q}_\sigma \to 0$) returns static $\operatorname{Re}\tilde{\chi}_\sigma \to -1$.
3. **Natural charge sum.** $D_\uparrow \tilde{\chi}_\uparrow + D_\downarrow \tilde{\chi}_\downarrow \to -D$ with $D = 3n/(2E_F)$. A doubled-$D$ or an extra $\times 2$ on top of $D_\sigma$ must fail (same ownership rule as Stage 1).

**Finite polarization** ($|\zeta| > 0$, $n_\uparrow \neq n_\downarrow$). Same dual-call and $D_\sigma$-once rules. Natural charge sum expectation is $-(D_\uparrow + D_\downarrow)$, not the single-$E_F$ unpolarized $-D$. At Path A with $\gamma_\sigma = 1$ and $\tau_\sigma \to 0$, each reduced static $\operatorname{Re}\tilde{\chi}_\sigma \to -1$ independently. $\zeta \to 0$ must recover the unpolarized gates above.

**Do not.** Call `evaluate_zeta_rpa_matrix`. Do not use `coulomb_potentials_rational`. Do not multiply by `(3/(2π))·(7/40)` / `reduced_lindhard_static_normalization`. Do not reuse `fermi_wavevector_from_rs` as $k_{F\sigma}$. Do not mix Stage 3 transverse objects (`Δ`, $f_\uparrow - f_\downarrow$, Goldstone gap) into this layer’s type or signature.

**Exit.**

- **Unpolarized (present).** `simulator/tests/test_stage2_longitudinal.cpp` (`Stage2LongitudinalTest`) asserts $n_\uparrow + n_\downarrow = n$, the $k_{F\sigma}(n/2)$ identity, reduced static $-1$ per spin call, natural charge sum $-D$, and that doubled $D_\sigma$ or an extra $\times 2$ is not that path.
- **Polarized (present, Path A).** `simulator/tests/test_stage2_polarized.cpp` (`Stage2PolarizedTest`) asserts $n_\uparrow + n_\downarrow = n$, $k_{F\sigma} = (6\pi^2 n_\sigma)^{1/3}$ for $\zeta \neq 0$, reduced static $-1$ per spin at $\gamma_\sigma = 1$, natural sum $-(D_\uparrow+D_\downarrow)$, failure of doubled $D_\sigma$ / $\times 2$, and that $\zeta = 0$ matches the unpolarized Path A surfaces.
- **Path B (present).** `simulator/tests/test_stage2_path_b.cpp` (`Stage2PathBTest`) asserts `density_prefactor_spin` $= \tfrac12$ unpolarized prefactor at equal $(\tau,k_F)$, round-trip $\eta=\gamma/\tau$, that unpolarized `find_chemical_potential` on $(n_\sigma,k_{F\sigma})$ disagrees, low-$\tau$ $\gamma_\sigma\to 1$ for consistent $(n_\sigma,k_{F\sigma})$, Path B polarized factory ($\zeta\neq 0$ and $\zeta=0$), and rejection of $k_BT=0$.

Failure of either Exit stops the design. Transverse physics is Stage 3 (`TransverseSpin.hpp`); this longitudinal stage alone is not a polarized magnet.

### Stage 3 — Transverse bubble as a new function

**Status.** Bare transverse layer: `simulator/src/engine/TransverseSpin.hpp`. Static Exit: `simulator/tests/test_stage3_goldstone.cpp` (`Stage3GoldstoneTest`) — $\chi_\perp^0(q,\omega=0)=(m/\Delta)L(q)$, $L(0)=1$. Dynamical bare API: `evaluate_transverse_bare_dynamic` with Exit `simulator/tests/test_stage3_transverse_dynamic.cpp` (`Stage3TransverseDynamicTest`). Prerequisites: Stage 0 card, Stage 1 `g_s` table, Stage 2 longitudinal layer (including finite $\zeta$). Do not widen `evaluate_lindhard` or `LongitudinalSpin.hpp` with transverse arguments. Static Goldstone Exit stays locked; ScrLambda **2nd** Im integral path remains optional/deferred.

**Do.** A **separate** transverse kernel (`simulator/src/engine/TransverseSpin.hpp`), not a wrapper around `evaluate_lindhard` and not an extension of `LongitudinalSpin.hpp`. Absolute energy / momentum units (or an explicit absolute reference energy), with:

$$
\Delta
\quad\text{(exchange splitting)},
\qquad
f_\uparrow - f_\downarrow
\quad\text{(occupation difference)},
\qquad
k_{F\uparrow},\; k_{F\downarrow}
\quad\text{from Stage 2 densities},
$$

and common temperature $T$ (`TransverseSpinState::kT`). The bare transverse bubble $\chi_\perp^0(q,\omega)$ (or $\chi^{+-}$) is the spin-flip channel with those occupations and **two** Fermi surfaces. Finite magnetization for Exit gates uses Stage 2 $\zeta \neq 0$ (and a consistent $\Delta$ tied to that magnetization). Homogeneous $T\to 0$ gate: $m = n_\uparrow - n_\downarrow = \int(f_\uparrow-f_\downarrow)$ as already used by `occupation_difference_density`.

**Stage 4 boundary (denominator).** Stage 3 owns the **bare** transverse bubble (static today; dynamical when implemented). Goldstone Exit may use a **test-local** interaction wrap whose $I$ (or equivalent) is consistent with $\Delta$ and $m \propto n_\uparrow - n_\downarrow`. That wrap is **not** the production Stoner API. Stage 4 owns the production spin-channel denominator whose $I = 0$ limit returns Stage 2 (longitudinal) and Stage 3 (transverse bubble). Stage 5 `λ` stays out of Stage 3.

**Do not.**

- Shift one-surface `ξ±` by `Δ` and call the result transverse (`branch_xi` stays longitudinal-only).
- Route the transverse block through `{ee, ii, ei}`, `evaluate_zeta_rpa_matrix`, `coulomb_potentials_rational`, or `(3/(2π))·(7/40)` / `reduced_lindhard_static_normalization`.
- Use `fermi_wavevector_from_rs` as $k_{F\sigma}$.
- Add `Δ`, $f_\uparrow-f_\downarrow$, or a transverse index to `evaluate_lindhard` or to `LongitudinalSpin.hpp` types / signatures.
- Absorb Stage 4’s production Stoner factor or Stage 5’s mode-coupling `λ` into this kernel.
- Fill Keldysh `chi_spin_retarded`, move crystal `(k,q)` here, or substitute Wigner CG for the jellium bubble.

**Goldstone gates** (independent of charge sum-rule / Zeta / static-`S` tests). Define a static transverse gap probe on a small-$q$ window, e.g.

$$
G(q) = \bigl[\operatorname{Re}\chi_\perp(q,\omega=0)\bigr]^{-1}
$$

(or an equivalent inverse transverse response after the test-local consistent wrap).

1. **Intact.** At $\zeta \neq 0$ with magnetization-consistent interaction: $|G(q)| < \varepsilon$ as $q \to 0$ inside a stated $q$ window (gapless Goldstone).
2. **Broken.** Same bubble with deliberately broken consistency (wrong $I$, mismatched $\Delta$, or interaction off): $|G(q)| > \varepsilon_{\mathrm{break}} > 0$ in that window.
3. **Isolation.** No shared asserts or pathways with `SumRulesTest`, Zeta-RPA, or charge `S`. Stage 2 longitudinal Exits remain regression-only.

**Exit (static, locked).** `simulator/tests/test_stage3_goldstone.cpp` (`Stage3GoldstoneTest`) asserts bare $\chi_\perp^0\to m/\Delta$ as $q\to 0$, intact Goldstone $|G(q)|<\varepsilon$ with test-local $I=\Delta/m$, broken finite $|G|$ when $I$ is detuned, $I=0$ returning the bare bubble, and Stage 2 density inputs unchanged. Failure here stops the design. Longitudinal Stage 2 remains unchanged. The present bare kernel uses the Stoner identity $\chi_\perp^0(q)=(m/\Delta)L(q)$ with $L(0)=1$.

#### Dynamical $\operatorname{Im}\chi_\perp(q,\omega)$ — authorized extension

**Status.** Bare dynamical API shipped: `evaluate_transverse_bare_dynamic` / `transverse_dynamic_form_factor` / `transverse_spin_flip_energy_scale` in `TransverseSpin.hpp`. Exit: `Stage3TransverseDynamicTest` (+ ω=0 checks in `Stage3GoldstoneTest`). Optional ScrLambda transverse $\langle m^2\rangle$ integral (2nd Im path) not yet wired.

**Placement.** Bare dynamical evaluation lives in `TransverseSpin.hpp`. Name: `evaluate_transverse_bare_dynamic(state, q_absolute, omega_absolute) → std::complex<double>`. **Do not** change existing static signatures (`evaluate_transverse_bare_static`, test-local wrap, gap probe). **Do not** modify `StonerSpin.hpp`, `ScrLambda.hpp`, `LongitudinalSpin.hpp`, `evaluate_lindhard`, or `02` §1.

**Kinematics (absolute units).**

| Ingredient | Role |
|------------|------|
| $q$ | Absolute momentum transfer |
| $\omega$ | Absolute frequency (Hartree) |
| $\Delta$ | Exchange splitting (`state.Delta > 0`) |
| $m$ / $f_\uparrow-f_\downarrow$ | Magnetization / occupation difference (`occupation_difference_density`; finite-$T$ occupations may refine later using `state.kT`) |
| $k_{F\uparrow},\,k_{F\downarrow}$ | Two surfaces from $n_\sigma$ (already on `TransverseSpinState`) |
| $T$ | Shared absolute $k_B T$ (`state.kT`); not charge `τ/γ` pathways |

Forbidden substitute: one-surface `ξ±` shifted by $\Delta$ inside `evaluate_lindhard`.

**Bare dynamical skeleton (implemented).** Factor the bubble as

$$
\chi_\perp^0(q,\omega)
=
\frac{m}{\Delta}\,
\mathcal{L}(q,\omega;\,k_{F\uparrow},k_{F\downarrow},\Delta,T),
$$

with $\Omega=\Delta+\bar{v}|q|+k_B T$, $\bar{v}=(k_{F\uparrow}+k_{F\downarrow})/2$, $x=\omega/\Omega$, and the relaxational pair $\operatorname{Re}\mathcal{L}=L(q)/(1+x^2)$, $\operatorname{Im}\mathcal{L}=L(q)\,x/(1+x^2)$ (spectral weight for $\chi$ uses $|m|/\Delta$ so $\operatorname{Im}\chi_\perp^0\ge 0$ for $\omega>0$). Constraints:

1. **Static recovery.** $\mathcal{L}(q,\omega=0)=L(q)$ so $\chi_\perp^0(q,0)$ equals `evaluate_transverse_bare_static`.
2. **Odd Im.** $\operatorname{Im}\mathcal{L}(q,-\omega)=-\operatorname{Im}\mathcal{L}(q,\omega)$; in particular $\operatorname{Im}\chi_\perp^0(q,0)=0$.
3. **Magnetic sign (this tree).** For $\omega>0$, $\operatorname{Im}\chi_\perp^0(q,\omega)\ge 0$.
4. **Continuum support.** Scale $\Omega(\Delta,k_{F\sigma},q,T)$ as above — soft long-wavelength weight for control-window SCR ($\bar{q}\le O(1)$, low $\omega$), not charge meshes $\bar{q}\sim 50$, $\bar{\omega}\sim 30$.
5. **Re.** Dispersive factor with $\operatorname{Re}\mathcal{L}(q,\omega\to 0)\to L(q)$; Stage 0 card Hilbert ownership is **not** reopened (`02` §1 untouched).

**Dressing chain (outside Stage 3).** Bare dynamical $\chi_\perp^0$ is passed **unchanged in type** into existing APIs only:

$$
\chi_\perp^{\mathrm{Stoner}}
=
\texttt{evaluate\_stoner\_transverse}(\chi_\perp^0,I),
\qquad
\chi_\perp^{\mathrm{SCR}}
=
\texttt{evaluate\_scr\_transverse\_from\_stage4}(\chi_\perp^{\mathrm{Stoner}},\lambda).
$$

Those headers already scale $\operatorname{Im}$ by the same real denominator as $\operatorname{Re}$. Stage 3 must not embed $I$ or $\lambda$ in the bare dynamical kernel. Test-local Goldstone wrap remains $\omega=0$ Exit-only.

**SCR connection (Stage 5 consumer).** Optional **2nd Im supply path** (after bare dynamical lands):

$$
\langle m^2\rangle_\perp
=
C\int_0^{q_c} q^2\,dq\int_0^{\omega_c}d\omega\;
\coth\!\left(\frac{\omega}{2T}\right)
\operatorname{Im}\chi_\perp^{\mathrm{SCR}}(q,\omega),
\quad C=1/\pi,
$$

using $\operatorname{Im}\chi_\perp^{\mathrm{SCR}}\ge 0$ for $\omega>0$, **without** `(3/(2π))·(7/40)`. Same `ScrControlWindow` ($q_c$, $\omega_c$, small $|\zeta|$), `outside SCR control` on window breach / charge-mesh scale, `scr_lambda_default()=0`. Longitudinal 1st path stays; do not break `Stage5ScrTest` regression. Dual-channel L vs T $\langle m^2\rangle$ under one window is optional.

**Dynamical Exit.** Keep all static Goldstone asserts. `Stage3GoldstoneTest` checks ω=0 recovery; `Stage3TransverseDynamicTest` asserts:

1. $\omega=0$: dynamical Re matches static bare; Im $=0$.
2. $\omega>0$: $\operatorname{Im}\chi_\perp^0\ge 0$ (and odd Im) on control-window samples.
3. Dressing via existing Stage 4/5 APIs only: $I=0$ / $\lambda=0$ restores bare / Stage 4; $\lambda\uparrow$ reduces $\operatorname{Im}$; `outside SCR control` on window breach / charge-mesh scale.
4. Regression: `Stage0CardTest` … `Stage5ScrTest` green; no Zeta / `SumRulesTest` pathway sharing.

**Completion / Release.** This extension does **not** by itself authorize `spin-polarization` complete, GitHub Release, or Zenodo (`03` §2–§3 remain on hold).

### Stage 4 — Stoner denominator on the spin channel only

**Status.** Production wrap and Exit: `simulator/src/engine/StonerSpin.hpp`; `simulator/tests/test_stage4_stoner.cpp` (`Stage4StonerTest`). Must not live inside `evaluate_lindhard` or `LongitudinalSpin.hpp`, and must not replace Stage 3’s test-local wrap as the production default. Prerequisites: Stage 0 density-response card, Stage 2 longitudinal layer, Stage 3 bare transverse bubble. Stage 5 `λ` stays out.

**Do.** A **production** spin-channel Stoner wrap that calls Stage 2 / Stage 3 bare responses and returns an enhanced (or bare) susceptibility. With $I \ge 0$:

| Channel | Bare (Stage 2 / 3) | Production denominator | Enhancement as $I \to I_c^-$ |
|---------|---------------------|------------------------|------------------------------|
| Longitudinal | $\chi_L^0 < 0$ (Stage 0 / Stage 2 density-response sign) | $\chi_L = \chi_L^0 / (1 + I \chi_L^0)$ so $1 - I\|\chi_L^0\|$ | $\|\chi_L\|$ **increases** (more negative) |
| Transverse | $\chi_\perp^0 > 0$ (`evaluate_transverse_bare_static`) | $\chi_\perp = \chi_\perp^0 / (1 - I \chi_\perp^0)$ | $\|\chi_\perp\|$ **increases** (more positive) |

Equivalent option: map $\chi_{\mathrm{mag}} = -\chi_L^0$ and use a single magnetic-form factor $\chi/(1-I\chi)$ on that map; Exit must still forbid feeding raw $\chi_L^0<0$ into $\chi/(1-I\chi)$ unchanged (§2.2).

**$I = 0$ restoration.**

- Longitudinal: identity through the wrap equals Stage 2 dual-call / $D_\sigma$ assembly (same numbers as without Stoner).
- Transverse: identity equals **bare** `evaluate_transverse_bare_static`, not Stage 3 `evaluate_transverse_test_local_static`. The test-local wrap ($I=\Delta/m$ for Goldstone Exit) remains Stage 3 Exit-only; Stage 4 owns the production API and its $I$ parameter.

**Ownership vs Stage 3 test-local.** Stage 3 may keep `transverse_test_local_consistent_I` / `evaluate_transverse_test_local_static` for Goldstone gates. Stage 4 must not silently alias those symbols as the CLI/production Stoner path. Document and name the production entry points separately (e.g. `evaluate_stoner_longitudinal` / `evaluate_stoner_transverse`).

**Do not.**

- Dress `v_ii` or `v_ei` with $I$; use `W_\zeta` as a model for $I$; multiply by `(3/(2π))·(7/40)` / `reduced_lindhard_static_normalization`.
- Use `fermi_wavevector_from_rs` as $k_{F\sigma}$.
- Enable this denominator from `is_strong_coupling` or `--pathway zeta-rpa` / `select_response_pathway`.
- Absorb Stage 5 mode-coupling `λ` into the Stoner factor.
- Add $I$ (or a Stoner flag) to `evaluate_lindhard`.
- Feed engine $\chi_L^0 < 0$ into $\chi/(1 - I\chi)$ unchanged (that yields $1 + \|I\chi\|$ and **suppresses** — §2.2).

**Exit.** `simulator/tests/test_stage4_stoner.cpp` (`Stage4StonerTest`) asserts:

1. **$I = 0$ restoration.** Longitudinal matches Stage 2; transverse matches Stage 3 bare.
2. **Subcritical enhancement.** For a documented $0 < I < I_c$, $|\chi_L|$ and $|\chi_\perp|$ increase relative to $I=0$ (signs per the table above).
3. **Wrong-sign failure.** Reconstructing longitudinal response with $\chi_L^0/(1 - I\chi_L^0)$ (density-response $\chi_L^0 < 0$) must **not** pass as enhancement (suppression / wrong denominator detected).
4. **Isolation.** No shared pathway with charge Zeta-RPA, `coulomb_potentials_rational`, or `SumRulesTest`. Stage 0–3 regression gates stay green.

Failure here stops the design.

### Stage 5 — SCR `λ`, off by default, after the rest

**Status.** SCR layer and Exit gates: `simulator/src/engine/ScrLambda.hpp`; `simulator/tests/test_stage5_scr.cpp` (`Stage5ScrTest`). Prerequisites: Stages 0–4. Does not widen `evaluate_lindhard`, `LongitudinalSpin.hpp`, `TransverseSpin.hpp`, or `StonerSpin.hpp`. Default `λ` remains off (`scr_lambda_default() = 0.0`). $\langle m^2\rangle$ uses the $\coth\cdot\operatorname{Im}$ integral (`scr_mean_square_moment_integral`, $C=1/\pi$, **longitudinal 1st Im path**); the static `scr_mean_square_moment_proxy` remains only as a deprecated aid. A **transverse 2nd Im path** is designed under Stage 3 dynamical $\operatorname{Im}\chi_\perp$ (above); wiring it into `ScrLambda` is deferred until that bare dynamical API exists and must not change Stage 4/5 public signatures beyond additive ScrLambda helpers.

**Do.** Moriya SCR mode-coupling only after Stages 0–4. Response skeleton (see §1.1):

$$
\chi^{-1}(q,\omega)
=
\chi_0^{-1}(q,\omega)
-
I
+
\lambda.
$$

**$\langle m^2\rangle$ integral (control window only).** Replace the static proxy with

$$
\langle m^2\rangle
=
C
\int_{0}^{q_c}
q^{2}\,dq
\int_{0}^{\omega_c}
d\omega\;
\coth\!\left(\frac{\omega}{2T}\right)
\operatorname{Im}\chi_{\mathrm{SCR}}(q,\omega).
$$

- **Channel / unit constant $C$.** Fixed in this note as $C = 1/\pi$ for the longitudinal spin-fluctuation channel in the engine’s natural response units. Do not retune $C$ to close a charge sum rule. Do **not** multiply by `(3/(2π))·(7/40)` / `reduced_lindhard_static_normalization`.
- **$\chi_{\mathrm{SCR}}$.** Stage 4 production spin response dressed only by existing `ScrLambda` maps (`evaluate_scr_*_from_stage4`); $\lambda = 0$ leaves Stage 4 unchanged.
- **1st Im supply path (shipped).** Longitudinal dynamical $\operatorname{Im}$: `evaluate_longitudinal_spin_lindhard` $\to$ DOS-once natural sum $\to$ `evaluate_stoner_longitudinal` $\to$ `evaluate_scr_longitudinal_from_stage4`. Uses existing Stage 2/4 APIs without widening their signatures.
- **2nd Im supply path (bare ready; ScrLambda integral not yet wired).** Stage 3 `evaluate_transverse_bare_dynamic` exists and dresses via `evaluate_stoner_transverse` / `evaluate_scr_transverse_from_stage4` in tests. Feeding that spectral weight into a ScrLambda-owned $C=1/\pi$ $\langle m^2\rangle_\perp$ integral remains deferred. Longitudinal $\langle m^2\rangle$ stays the shipped SCR integral path.
- **Mesh.** Trapezoidal (or equivalent) $(q,\omega)$ grid **owned by `ScrLambda`**, capped by $(q_c,\omega_c)$. Never route through `evaluate_rpa_response` or the charge default mesh ($\bar{q}$ to $50$, $\bar{\omega}$ to $30$).

`λ` is fixed so that the mean-square spin matches that integral in the controlled window. $q_c$ and $\omega_c$ are explicit arguments and are recorded in results / diagnostics.

**$\lambda = 0$ restoration.** With `λ` off / zero (`scr_lambda_default() = 0.0`), the spin response equals the Stage 4 production Stoner output (same numbers as without the SCR layer).

**Control domain, $q_c$, and $\omega_c$.**

- Momentum: $\bar{q} \le O(1)$ with explicit $\bar{q}_{\max}$ in the API; default mesh $\bar{q}$ out to $50$ is not this bound. Cutoff $q_c$ is **required**; omitting it forbids labeling the run as SCR.
- Frequency: low-$\omega$ window with required upper cutoff $\omega_c$ (API field such as `omega_bar_max` / `ω_c` must participate in control checks). Not the static charge integral out to $\bar{\omega}=30$ or dynamic export $\bar{\omega}\le 6.5$ as an SCR claim.
- Magnetization: **small** ($|\zeta|$ or $|m|/n$ below a documented ceiling).
- **Outside SCR control** (set `outside_scr_control` and label **`outside SCR control`**): $\bar{q} > q_c$, $\omega > \omega_c$, $|\zeta|$ above ceiling, missing/invalid $q_c$ or $\omega_c$, or mesh scaled like the charge defaults ($\bar{q}\sim 50$, $\bar{\omega}\sim 30$) / $q_c > \bar{q}_{\max}$. Values computed outside the window must **not** be presented as a Moriya SCR result.

**Numerical stability ($\omega\to 0$, $T\to 0$).**

- Let $x = \omega/(2T)$. For small $x$, use $\coth x = 1/x + x/3 + O(x^3)$ and combine the $1/x$ piece with $\operatorname{Im}\chi\sim\omega$ so the integrand stays finite (dedicated `scr_coth_stable` or equivalent inside `ScrLambda`).
- At $T=0$, take $\coth\to\mathrm{sgn}(\omega)$ and integrate $\omega>0$ as $\int\operatorname{Im}\chi_{\mathrm{SCR}}$; for tiny $T>0$ keep the small-$x$ expansion rather than raw `coth`.
- Do **not** reuse charge `bose_einstein_factor` / FDT structure-factor weights from `StructureFactor.cpp` as the SCR spectral weight.

**Mode-coupling direction.** In the control window, $\lambda\uparrow$ suppresses the soft spectral weight $\Rightarrow\langle m^2\rangle\downarrow$. Solvers that target $\langle m^2\rangle$ (e.g. `scr_solve_lambda_for_m2_target`) must use the integral, not the static proxy, once the upgrade lands. The proxy may remain as a deprecated regression aid until tests switch.

**Im integrand.** Integrate $\operatorname{Im}\chi_{\mathrm{SCR}}$ with weight $C\cdot\coth$ only — **without** `(3/(2π))·(7/40)` / `reduced_lindhard_static_normalization` (charge static-`S` calibration in `StructureFactor.cpp` only). SCR Im weight factor remains $1$ relative to that charge path.

**Do not.**

- Make `λ` the CLI / production default path (default remains charge Zeta-RPA / Stage 4 with `λ` off; `scr_lambda_default() = 0.0`).
- Place the SCR integrator inside `evaluate_rpa_response`.
- Write jellium SCR into Keldysh `chi_spin_retarded`.
- Move crystal `(k, q)` into this repository.
- Tie `λ` on/off to `W_ζ`, ion `{ii, ei}` ladders, `--pathway zeta-rpa`, or `is_strong_coupling`.
- Integrate the default mesh out to $\bar{q}=50$ or $\bar{\omega}=30$ and call the result Moriya / SCR-controlled.
- Widen Stage 0–4 header signatures or edit `02_stage0_spec_card.md` §1 for this upgrade.

**Exit.** `simulator/tests/test_stage5_scr.cpp` (`Stage5ScrTest`) asserts:

1. **$\lambda = 0$ restoration.** Matches Stage 4 production response.
2. **Controlled window.** With documented small-$q$, small magnetization, and explicit $q_c$ and $\omega_c$, $\langle m^2\rangle$ from the $\coth\cdot\operatorname{Im}$ integral moves in the direction required by the SCR equation ($\lambda\uparrow\Rightarrow\langle m^2\rangle\downarrow$); $q_c$ and $\omega_c$ appear in the test output / API.
3. **No `7/40`.** The SCR Im path does not multiply by `reduced_lindhard_static_normalization`; a charge-`S` normalization path must not be aliased as the SCR integrand.
4. **Outside label.** A deliberately oversized $(q,\omega)$ mesh, $\bar{q}>q_c$, or $\omega>\omega_c$ run is marked `outside SCR control` and is not asserted as Moriya-controlled.
5. **Regression.** Stage 0–4 gates remain green; no charge Zeta / `SumRulesTest` pathway sharing.

Failure here stops the design.

---

## 5. What this note does not authorize

- Editing `evaluate_lindhard`, `RPA.cpp`, `ZetaRPA.cpp`, or `CausalPrimitives.cpp` in the name of spin.
- Retuning `α = 0.05`, Coulomb softening `0.01`, or `7/40` so that a spin sum rule looks closed.
- Claiming PHYSICS PASS, a Keldysh transfer of arbitrary `(k, q)`, or a magnetic-field coupling. Those are outside this design even after stage 5.
- Treating Sermo Levis as a second code module. The boundary is the Keldysh numerical core listed in §3.2.
