# Spin polarization — follow-up roadmap

**Status:** Planning only. Does not authorize Stage 0–5 reopens, kernel edits, Release, or Zenodo by itself.  
**Role:** Collects work that remains **after** Stages `0→5` Exit gates are green on `origin/main`. Does not restate the Kim–Moriya verdict, Stage exit rules, Wigner fence, or Stage 0 card.  
**Owners elsewhere:**

| Topic | Owner |
|-------|--------|
| Kim–Moriya verdict and stage `0→5` Exit rules | [`00_design_plan.md`](00_design_plan.md) |
| `MosaiQ-Wigner` stop-line and stages `0–2` call fence | [`01_wigner_boundary.md`](01_wigner_boundary.md) |
| Locked Stage 0 card and §1 conventions | [`02_stage0_spec_card.md`](02_stage0_spec_card.md) (§1 must not be edited for follow-ups) |

**Baseline at follow-up drafting:** `origin/main` includes Stage 5 SCR `λ` (`a33a678`) and the $\langle m^2\rangle$ $\coth\cdot\operatorname{Im}$ integral upgrade (`141979f`); `ctest` 24/24 was green at that sync.

---

## 0. What is already closed (do not re-open without cause)

| Stage | Artifact | Exit owner |
|-------|----------|------------|
| 0 | Locked card / `Stage0CardTest` | `02` + `00` Stage 0 |
| 1 | `g_s` once / `Stage1GsTest` | `00` Stage 1 |
| 2 | Longitudinal Path A/B / polarized tests | `00` Stage 2 |
| 3 | Transverse **static** bubble + Goldstone / `Stage3GoldstoneTest` | `00` Stage 3 |
| 4 | Production Stoner / `Stage4StonerTest` | `00` Stage 4 |
| 5 | SCR `λ` off by default; $q_c$, $\omega_c$; $\langle m^2\rangle=(1/\pi)\int q^2 dq\int d\omega\,\coth\operatorname{Im}\chi_{\mathrm{SCR}}$ (longitudinal 1st Im path); `outside SCR control`; `Stage5ScrTest` | `00` Stage 5 |

Hard boundaries remain: no widening of `evaluate_lindhard` / Stage 0–4 header signatures for convenience; no `7/40` on SCR; no SCR inside `evaluate_rpa_response`; no jellium SCR into `chi_spin_retarded`; no crystal `(k, q)` in this tree; `λ` stays off by default.

---

## 1. Optional technical follow-up — transverse dynamical $\operatorname{Im}\chi_\perp(q,\omega)$

**Why it appears.** Stage 5’s first Im supply path is **longitudinal** dynamical Im → DOS sum → Stoner longitudinal → SCR `λ`. `TransverseSpin.hpp` remains **static** ($\omega=0$ form factor). Full Moriya mode-coupling for weak itinerant magnetism usually weights **transverse** soft modes; longitudinal-only $\langle m^2\rangle$ is an interim spectral source, not spin-rotational completeness (`00` Stage 5).

**Review items (design before code):**

1. **API ownership.** New dynamical transverse evaluator lives in `TransverseSpin.hpp` (or a dedicated header) without absorbing Stage 4 Stoner or Stage 5 `λ`. Stage 3 Exit (Goldstone at $\omega=0$) must stay green.
2. **Kinematics.** Absolute $(q,\omega)$ with $\Delta$ and $f_\uparrow-f_\downarrow$; reduced variables per surface if needed; no reuse of one-surface `ξ±` as a substitute for $\Delta$.
3. **Im convention.** Document sign so that magnetic $\operatorname{Im}\chi_\perp>0$ for $\omega>0$ feeds the same $C=1/\pi$ SCR integral without `(3/(2π))·(7/40)`.
4. **Stoner + SCR.** Dress with existing `evaluate_stoner_transverse` / `evaluate_scr_transverse_from_stage4` only; do not fold `λ` into the bare bubble.
5. **Control window.** Same $(q_c,\omega_c)$, small magnetization, `outside SCR control`; never claim Moriya on charge default meshes ($\bar{q}\sim50$, $\bar{\omega}\sim30$).
6. **Tests.** Extend `Stage3GoldstoneTest` and/or add a dynamical transverse gate; keep `Stage5ScrTest` regression; optional dual-channel $\langle m^2\rangle$ comparison (L vs T) under the same window.
7. **Authorization.** Requires an explicit design pass in `00` Stage 3/5 (pointer only in this file). Do not edit `02` §1.

**Out of scope until separately authorized:** crystal CG from Wigner as a substitute bubble; wiring Keldysh `chi_spin_retarded`; CLI default `λ` on.

---

## 2. Checklist before declaring `spin-polarization` complete

Use this list when deciding the extension is **done for this repository’s jellium scope**. A “complete” declaration is a product decision; this note only lists gates.

### 2.1 In-tree Exit (must stay green)

- [ ] `ctest` full suite green (including `Stage0CardTest` … `Stage5ScrTest`).
- [ ] Stage 5 integral path: $\lambda=0$ restores Stage 4; $\lambda\uparrow\Rightarrow\langle m^2\rangle\downarrow$ in control window; $q_c$ and $\omega_c$ recorded; no `7/40`; outside label on window breach / charge-mesh scale.
- [ ] Production charge path unchanged: Zeta-RPA / `SumRulesTest` / static-`S` still own `(3/(2π))·(7/40)`.
- [ ] `scr_lambda_default() = 0.0`; CLI / default pathway does not turn SCR on.
- [ ] No unintended edits to `02_stage0_spec_card.md` §1 or Stage 0–4 public signatures.

### 2.2 Documentation consistency

- [ ] `00` Status lines for Stages 0–5 match `origin/main` artifacts.
- [ ] `01` pointers name Stages 0–5 without copying Exit math.
- [ ] This roadmap (`03`) does not contradict `00` §5 / `01` §3.

### 2.3 Explicit non-claims at completion

Declaring spin-polarization complete **does not** mean:

- PHYSICS PASS, magnetic-field API, or Sermo Levis as a second module in this tree.
- Filling Keldysh `chi_spin_retarded` or transferring arbitrary crystal `(k, q)`.
- Transverse dynamical Im (unless §1 was separately closed and recorded in `00`).
- Retuning `α`, Coulomb softening, or `7/40` for a spin sum rule.

---

## 3. After completion — GitHub Release and Zenodo

**Hold until** an explicit completion declaration (and any required maintainer sign-off). Do not cut a Release solely because Stage 5 Exit is green.

### 3.1 Suggested Release sequence (when authorized)

1. Confirm `main` is clean of `__pycache__` / `simulator/output/` and CI/`ctest` green at the release commit.
2. Choose a tag (e.g. `vX.Y.Z`) whose notes name: Stages `0→5` jellium spin layer, SCR `λ` off by default, $\langle m^2\rangle$ control-window integral, and the non-claims in §2.3.
3. Create a **GitHub Release** from that tag; attach or link `docs/spin_polarization/` as the design trail (do not paste locked `02` §1 into release fluff).
4. Only then trigger **Zenodo** archiving from the GitHub Release (Zenodo–GitHub integration or manual upload of the release tarball). Record DOI in a short note under `docs/` or the Release body when available.

### 3.2 What Release notes should not claim

- Equivalence to full Moriya SCR with transverse dynamics if §1 is still open.
- Keldysh magnetic export or Wigner angular-momentum lock inside Lindhard.
- Closure of unchecked items in [`01_wigner_boundary.md`](01_wigner_boundary.md) §3.

---

## 4. External boundaries and still-unchecked items

Pointers only — full text stays in the named owners.

### 4.1 `MosaiQ-Wigner` ([`01`](01_wigner_boundary.md))

- Linking Wigner does **not** lock $L$, $S$, $J$ inside Lindhard.
- Stages `0–2` must close without a Wigner CMake link.
- Unchecked (see `01` §3): element-wise CG equality for `l=1`, `s=1/2`; `3j` / Gaunt retirement; production `jj`/`LS` order; subproject ODR/`MOSAIQ_LINDHARD_AS_SUBPROJECT`; combined-license AGPL vs Lindhard terms.

### 4.2 `MosaiQ-Keldysh` ([`00`](00_design_plan.md) §1 / §3 / §5)

- Consumes `mosaiq::lindhard` as an $\eta\equiv 0$ divided difference on inspected paths.
- `chi_spin_retarded` is a zero matrix on inspected HDF5 exports — **do not** fill with jellium SCR.
- Crystal momentum transfer and magnetic-field coupling stay in Keldysh; Sermo Levis is the Keldysh numerical core name, not a header in this tree.

### 4.3 Charge-channel constants (collision table in `00` §2)

- Do not reuse `W_ζ`, ion `{ii,ei}` ladders, or `(3/(2π))·(7/40)` as spin exchange, transverse $I$, or $\langle m^2\rangle$ weight.
- Plasma gate `Γ` is not Stoner `IN(0)`.

---

## 5. Recommended order of work

1. **Decide** whether transverse dynamical Im (§1) is required before completion, or deferred after declaration.
2. **Run** §2 checklist; fix only Exit regressions if any.
3. **Declare** spin-polarization complete (maintainer / product decision).
4. **Release + Zenodo** (§3) only after that declaration.
5. **Leave** Wigner/Keldysh unchecked items (§4) open unless a separate sibling project schedule owns them.

---

## 6. Document maintenance

- Update this file when a follow-up is closed or explicitly deferred.
- Do not move Stage Exit math from `00` into this roadmap.
- Do not edit `02` §1 from follow-up work.
