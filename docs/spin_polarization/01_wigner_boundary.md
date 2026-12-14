# Wigner external boundary and spin-polarized jellium prerequisites

**Status:** Design boundary only. Does not authorize a CMake link, a header change, or stages `0–5`.  
**Companion:** [`00_design_plan.md`](00_design_plan.md) is the Kim–Moriya verdict and the stage exit rules. This note does not restate that verdict. It records where `MosaiQ-Wigner` stops, and what stages `0–2` must close without it.  
**Baseline inspected:** `MosaiQ-Lindhard` HEAD `ae914d1`; sibling trees `MosaiQ-Wigner` and `MosaiQ-Keldysh` as present on disk. No numerical compare of Clebsch–Gordan tables was run.

---

## 0. What this file owns

| Question | Owner |
|----------|--------|
| Why a spin layer must not sit on production Zeta-RPA, and the stage `0→5` exit tests | [`00_design_plan.md`](00_design_plan.md) |
| Whether linking `MosaiQ-Wigner` fixes `L`, `S`, `J` inside Lindhard | This file |
| What a longitudinal jellium (`0–2`) is allowed to call | This file, §2 |
| Unchecked equalities and license / ODR items that block any later Wigner sentence in this directory | This file, §3 |
| Stage 0 locked card, manuscript factor of four, and the checks that must fail | [`02_stage0_spec_card.md`](02_stage0_spec_card.md) |
| Stage 1 `g_s` ownership table and `Stage1GsTest` | [`00_design_plan.md`](00_design_plan.md) (Stage 1) |
| Stage 2 longitudinal spin-layer design, unpolarized recovery gates, and Exit test name | [`00_design_plan.md`](00_design_plan.md) (Stage 2) |
| Stage 3 transverse bubble (static Goldstone + dynamical $\operatorname{Im}\chi_\perp$ design), Exit test name | [`00_design_plan.md`](00_design_plan.md) (Stage 3) |
| Stage 4 spin-channel Stoner denominator, sign dictionary, and Exit test name | [`00_design_plan.md`](00_design_plan.md) (Stage 4) |
| Stage 5 SCR `λ` design, $q_c$ / $\omega_c$, $\langle m^2\rangle$ integral upgrade, and Exit test name | [`00_design_plan.md`](00_design_plan.md) (Stage 5) |
| Post–Stage-5 follow-ups (transverse dynamical Im review, completion / Release·Zenodo, unchecked external items) | [`03_followup_roadmap.md`](03_followup_roadmap.md) |

This file states the fence around stages `3–5`; Stage 5 detail lives only in the companion. Follow-up sequencing lives only in `03`.

---

## 1. Linking Wigner does not lock angular momentum

`MosaiQ-Wigner` supplies coefficients and rotation matrices. It does not choose the `jj` / `LS` assembly order, and it does not define a jellium Fermi surface.

### 1.1 Three angular-momentum implementations already exist

| Location | Symbols | What they are |
|----------|---------|----------------|
| `MosaiQ-Wigner` `include/mosaiq/wigner/WignerSymbols.hpp` | `clebsch_gordan`, `wigner_3j`, `wigner_6j`, `real_gaunt` | Half-integer `HalfInteger` (`2j` stored as an integer). `clebsch_gordan` multiplies a `3j` by the phase `(j1 − j2 + M) / 2` (`src/WignerSymbols.cpp`) |
| Same repo `include/mosaiq/wigner/RotationMatrix.hpp`, `docs/01_WIGNER_SYMMETRY_ENGINE_ARCHITECTURE.md` §3.2 | `D_real`, `D_complex` | CS-free real harmonics. For `l = 1`: `m = +1 → x`, `m = 0 → z`, `m = −1 → y`. Local index inside an `l` block is `m + l` with `m` ordered `−l … +l` |
| `MosaiQ-Keldysh` `src/abinitio/SpinorBasisTransform.cpp` | `build_jj_to_ls_unitary_transform` | Hand-written `l = 1 ⊗ s = 1/2` table. Does not call `mosaiq::wigner::clebsch_gordan` |
| `MosaiQ-Keldysh` `src/abinitio/AngularMomentum.hpp` | `compute_wigner_3j`, `compute_gaunt_coefficient` | Integer `l` only. Gaunt of complex spherical harmonics. Not `real_gaunt` |

Keldysh already consumes Wigner for space-group and Bloch transport, not for that CG table. `cmake/MosaiqExternalModules.cmake` (`mosaiq_add_external_wigner`) links `mosaiq::wigner`. `src/physics/CrystalWignerBridge.cpp` calls `transport_one_body_hermitian` and `reduce_brillouin_zone`. No `clebsch_gordan` call sits on that bridge. Slater–Koster `H_JJ = U† H_LS U` stays outside it (`src/abinitio/SiliconModels.cpp`, `lift_orb_and_add_soc`).

### 1.2 The `jj` / `LS` order is not Wigner’s choice

`MosaiQ-Keldysh` `docs/22_callan_symanzik/22_10_DOUBLE_GROUP_JJ_LS_AND_WILSON_CS_DUAL_RG_DESIGN.md` is Design-Only and forbids `src/` edits from that file. It says `ξ_nl L·S` is evaluated in the `jj` basis and stored in the `LS` supermatrix through `U_{LS←jj}`.

The SK code does the opposite. `LS` and `JJ` both add `(λ/2) L·σ` in the spin-major product basis. Only `JJ` then applies `H_JJ = U† H_LS U` (`SiliconModels.cpp`). `docs/17_qed_phonon/17_4_LS_JJ_REHEARSAL.md` §2 records that map.

Wigner can be the later source of the numbers inside `U` only after an element-wise match exists (§3). It does not select which of the two orders is production. The caller still builds `H` in one basis and rotates, or the other way around.

The all-electron DKH path (`build_scalar_relativistic_dkh_spin_orbit_hamiltonian`, `build_spin_orbit_pauli_matrix`) is a third object: Pauli two-component blocks, no `build_jj_to_ls_unitary_transform`. `SiliconAeA5OuterLoop.cpp` does not call it. A5 dimension is `silicon_ae_orbital_count = 26`.

### 1.3 Units and `g_s` are different objects

| Convention | Where it is fixed |
|------------|-------------------|
| `k_cart = 2π A^{−T} k_frac` | `MosaiQ-Wigner` `README.md` |
| `q̄ = \|q\|/k_F`, `ω̄ = ω/E_F` | Lindhard bubble |
| `λ_so = 0.044` eV | Keldysh SK apps and `HedinOneShot.hpp` |
| Hartree, then `× 27.211386245988` to eV on print | `SiliconAllElectron.cpp` `hartree_to_ev` |

`HalfInteger` stores `2j`. Keldysh `BlochAeDualResAePi4Options::spin_degeneracy` defaults to `2` and is applied outside `lindhard_static_divided_difference`. Linking Wigner does not merge those. A spin block that also inherits `spin_degeneracy = 2` still double-counts `g_s`.

Lindhard’s `simulator/CMakeLists.txt` has `MOSAIQ_LINDHARD_AS_SUBPROJECT` and no Wigner loader. The public subproject surface is `namespace mosaiq::lindhard` only.

---

## 2. What longitudinal jellium (`0–2`) may use

Homogeneous jellium has no little group. `SpaceGroup`, IBZ reduction, and Bloch transport do not define `k_{Fσ}`. Stages `0–2` close without a Wigner link and without a Clebsch–Gordan coefficient.

### 2.1 Stage 0, then two scalar calls

Stage 0 is the unpolarized lock whose card and failure checks are in [`02_stage0_spec_card.md`](02_stage0_spec_card.md). The Appendix gates `|ΔRe| ≤ 2` and Im tolerance `4` are not that lock. This file does not repeat the card. Stage 1’s single `g_s` owner is the table in [`00_design_plan.md`](00_design_plan.md); this file does not repeat that table.

Stage 2, after that lock and after the single `g_s` owner (stage 1), is two calls of the existing scalar bubble. Each spin carries its own

$$
n_\sigma,\qquad
k_{F\sigma} = (6\pi^2 n_\sigma)^{1/3},\qquad
E_{F\sigma},\qquad
\tau_\sigma,\qquad
\gamma_\sigma,
$$

with `n↑ + n↓ = n`. The unpolarized point `n↑ = n↓ = n/2` must recover the stage-0 convention. `fermi_wavevector_from_rs` is the unpolarized surface `k_F = (9π/4)^{1/3}/r_s`. It is not `k_{Fσ}`. The dual-call / $D_\sigma$ rule, the three unpolarized recovery gates (identity, reduced $-1$, natural $-D$), the ban on Zeta / Coulomb / `(3/(2π))·(7/40)`, the fence against Stage 3 transverse (`Δ`, $f↑ − f↓$), and the Exit name `test_stage2_longitudinal.cpp` are written only in [`00_design_plan.md`](00_design_plan.md) Stage 2; this file does not restate them.

### 2.2 What stays out of that layer

| Object | Rule |
|--------|------|
| `g_s` | Kernel is per spin. DOS is `D_σ`. Keldysh `spin_degeneracy = 2` stays on the existing 26-orbital charge assembly |
| `{ee, ii, ei}` | Charge species. Not ↑/↓. Ion mass `1836.15267343 m_e` and `v_ei = −v` stay on the charge block |
| `W_ζ = f ζ(1+f)`, `α = 0.05` | Not a model of `I`. At `τ → 0`, `Γ = 10`: `f = 0.5`, `ζ(1.5) ≈ 2.612`, `W_ζ ≈ 1.31` |
| Coulomb softening `0.01` | Not the transverse interaction |
| Static `S` factor `(3/(2π))·(7/40)` | Not the SCR integrand |

`evaluate_zeta_rpa_matrix`, `coulomb_potentials_rational`, and `reduced_lindhard_static_normalization` are not called from this layer. `evaluate_lindhard` does not grow a spin index.

### 2.3 Fence in front of stages `3–5`

Defined as exit rules in the companion. Repeated here only as a boundary:

| Stage | Starts only after | Does not |
|-------|-------------------|----------|
| `3` Transverse bubble | `0–2` match | Reuse `ξ±` shifted by `Δ`. Needs `Δ` and `f↑ − f↓` in absolute energy; separate header `TransverseSpin.hpp` (`Stage3GoldstoneTest`). Static Goldstone, dynamical $\operatorname{Im}\chi_\perp$ design, and Stage 4 denominator boundary are only in [`00_design_plan.md`](00_design_plan.md) Stage 3. Crystal CG is not a substitute |
| `4` Stoner | `2` and `3` | Feed the engine’s `χ < 0` into `χ/(1 − Iχ)` unchanged (that suppresses). Sign dictionary, production vs Stage 3 test-local wrap, `StonerSpin.hpp` / `Stage4StonerTest`, and full Exit gates are only in [`00_design_plan.md`](00_design_plan.md) Stage 4. `W_ζ` is not `I`. `ii` / `ei` do not carry `I` |
| `5` SCR `λ` | `0–4` | Use the `7/40` factor. Integrate the default mesh out to `q̄ = 50` or `ω̄ = 30` and call it Moriya. `ScrLambda.hpp` / `Stage5ScrTest`, $q_c$ / $\omega_c$, $\langle m^2\rangle$ $\coth\cdot\operatorname{Im}$ upgrade, `outside SCR control`, and full Exit gates are only in [`00_design_plan.md`](00_design_plan.md) Stage 5. Not the CLI default. Not `chi_spin_retarded` |

---

## 3. Still unchecked — do not write these as settled

- Element-wise equality of `SpinorBasisTransform.cpp` and `mosaiq::wigner::clebsch_gordan` for `l = 1`, `s = 1/2`. Not run.
- Whether `compute_wigner_3j` / `compute_gaunt_coefficient` and `real_gaunt` are retired or kept. No call relates them.
- Which `jj` / `LS` order is production. Wigner does not decide (§1.2).
- A Wigner loader inside Lindhard CMake. There is none. Stages `0–2` do not need one. If a later note adds one, it is a subproject link to `mosaiq::wigner`, and `mosaiq::lindhard` does not expose Wigner types. That is the existing ODR split (`MOSAIQ_LINDHARD_AS_SUBPROJECT` exports only `<mosaiq_lindhard/...>`).
- Combined-license terms. Wigner `README.md` states AGPLv3 plus commercial terms. Lindhard uses its own source license. The combination was not checked.
- Companion §5, unchanged: no PHYSICS PASS stamp; `chi_spin_retarded` is a zero matrix on the inspected export paths and is not wired to SOC; crystal `(k, q)` stays in Keldysh; A5 multiplies `spin_degeneracy = 2` on 26 spatial orbitals and does not call DKH-52 or SK `λ_so`.
