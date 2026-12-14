# Stage 0 specification card

**Status:** Locked. `Stage0CardTest` passed, and `ctest` on 2026-12-14 passed 17/17. Those runs close the numerical comparisons in §3.1. The 2026-07-21 compile identifies typeset equation 38 as the pole-coordinate pair, not label `imaginary-Lindhard`. Bookshelf photographs of Pines–Nozières Vol. I (pp.~124–127, 134–135, 154–155, 164–165) and Giuliani–Vignale (pp.~170–173) were checked against §3.2. Giuliani and Vignale remains reference-only and does not set the card. The reduced static value $-1$ is the §1 convention linked to Pines–Nozières by the reduction bridge in §3.2; it is not a printed page identity with $-\nu(0)/(1+F_0^s)$ or $-N/(m s^2)$. This file does not authorize a kernel edit. The Stage 0 exit rule and Stage 1’s single owner for $g_s$ stay in [`00_design_plan.md`](00_design_plan.md).  
**Owners elsewhere:** [`00_design_plan.md`](00_design_plan.md) keeps the Kim–Moriya verdict and the stage `0→5` exit rules, including Stage 1’s single owner for `g_s`. [`01_wigner_boundary.md`](01_wigner_boundary.md) keeps the Wigner stop-line and what stages `0–2` may call. This file does not restate those. It records the manuscript comparison, the Stage 0 card, the checks that must fail, the numbers `Stage0CardTest` printed, the typeset number 38, the bookshelf page readings, and the reduction bridge in §3.2.  
**Baseline:** `MosaiQ-Lindhard` HEAD `ae914d1`. Manuscript labels are in [`../../manuscript/two-fermi.tex`](../../manuscript/two-fermi.tex).  
**Standard:** Pines and Nozières, *The Theory of Quantum Liquids*, Vol. I (*Normal Fermi Liquids*), is the baseline named for the static value and the density-response sign. Giuliani and Vignale is a reference cited by a code comment and by the legacy extraction. It is not the standard for this card.

---

## 0. Where the factor of four comes from

The factor of four is not produced by the Hilbert kernel.

In `manuscript/two-fermi.tex`:

| Label | What it prints |
|-------|----------------|
| `reduced-Lindhard` | $\chi^L/(\hbar D)=J/(2\bar{q})$, with $\xi_\pm=(\bar{\omega}/\bar{q}\pm\bar{q})/2$, so $d\xi_\pm/d\bar{\omega}=1/(2\bar{q})$ |
| `dos-at-Fermi-energy` | $D(\epsilon_F)=3n/(2\epsilon_F)$. This $D$ is not the source of the four |
| `imaginary-Lindhard` | Reduced $\operatorname{Im}\chi^L=(\pi\tau)/(4\bar{q})\,(L_--L_+)$, where $L(\xi)=\ln(1+e^{(\gamma-\xi^2)/\tau})$ |
| `t0-imaginary-Lindhard` | $\tau\to 0$ limit of that label: $+\pi/(4\bar{q})$ times the compact-support cases |
| `real-Lindhard-Kramers-Kronig` | Same prefactor $(\pi\tau)/(4\bar{q})$ in front of $H[L](\xi_-)-H[L](\xi_+)$ |
| `Hilbert-transformation`, `Kramers-Kronig-relation` | $\operatorname{Re}=(1/\pi)\,\mathcal{P}\int \operatorname{Im}(\bar{\omega}')/(\bar{\omega}'-\bar{\omega})\,d\bar{\omega}'$ |
| `t0-real-Lindhard` | A different closed form. At $\bar{\omega}=0$ the log terms cancel and the value is $+1/2$ at every $\bar{q}$ |
| `sinc-quadrature-Cauchy-principal-value-integral` | Error bound with factors of $i$, $N=16384$, $d/\alpha=7$, $h=\sqrt{\pi d/(\alpha N)}$ |

The line immediately above `imaginary-Lindhard` is

$$
\operatorname{Im}(\partial J/\partial\bar{\omega}')
=
-(\pi/(2\bar{q}))\bigl[\xi_-\,n(\xi_-)-\xi_+\,n(\xi_+)\bigr].
$$

With $dL/d\xi=-(2\xi/\tau)\,n(\xi)$, integrating that line in $\bar{\omega}'$ and dividing by the outer $2\bar{q}$ produces $(\pi\tau)/(4\bar{q})$. The four is the product of those two factors of two. It is not written as $g_s$.

Production `imaginary_lindhard` returns $-( \pi/\bar{q} )(\mathrm{soft}_n-\mathrm{soft}_p)$. `softplus_scaled` is $\tau L$, so the return is $-(\pi\tau/\bar{q})(L_n-L_p)$: $-4$ times label `imaginary-Lindhard` on the same difference of $L$. For $\bar{\omega}>0$, $\xi_+^2-\xi_-^2=\bar{\omega}$, so $L(\xi_-)>L(\xi_+)$: the manuscript imaginary part is positive and the production imaginary part is negative.

The legacy real path keeps $(\pi\tau)/(4\bar{q})$ on the $\xi$-sum of $L$. The imaginary path does not. Therefore, on the manuscript kernel,

$$
H[\text{production Im}]=4\times\text{cold Re}.
$$

`Stage0CardTest` prints that relation at $\bar{q}=1$, $\bar{\omega}=0$: cold Re is $-9.119796\times 10^{-1}$, and $H[\text{production Im}](0)$ is $-3.647918\times 10^{0}$, which equals $4\times$ cold Re to $1.745870\times 10^{-10}$. Production Im is $-4$ times label `imaginary-Lindhard` at the sample $\bar{q}=1$, $\bar{\omega}=0.5$, $\tau=0$ (ratio $-4.000000$). On that factor, $H$ of the manuscript’s positive imaginary part is $-\,$cold Re, which is $+9.119796\times 10^{-1}$ at this point. The cold closed form at $\gamma=1$, $\bar{q}=10^{-4}$ satisfies $|\operatorname{Re}+1|<10^{-6}$, so the same factor tends to $+1$ as $\bar{q}\to 0$. Label `t0-real-Lindhard` is $+1/2$ at $\bar{\omega}=0$ for every $\bar{q}$. Those three real values are not the same number. The card uses the cold closed form.

`Lindhard.hpp` comments that `imaginary_lindhard` is “Giuliani & Vignale Eq. (4.45) / manuscript Eq. (38)”. The tex source contains no string `Eq. (38)`. In `manuscript/two-fermi.aux`, written with `manuscript/two-fermi.pdf` and `manuscript/two-fermi.log` at 2026-07-21 11:23:33, `\ref{cartesian-form-series-poles}` is 38 (page 15) and `\ref{imaginary-Lindhard}` is 41 (page 17). The PDF text on the page numbered 15 shows (38a) and (38b) as the real and imaginary parts of the Fermi-log poles $\kappa_j$. The PDF text on the page numbered 17 shows (41) as $\operatorname{Im}\chi^L/(\hbar D)=(\pi\tau)/(4\bar{q})$ times the logarithm of the ratio of $(1+e^{-(\xi_-^2-\gamma)/\tau})$ over $(1+e^{-(\xi_+^2-\gamma)/\tau})$, which is label `imaginary-Lindhard`. The comment’s number 38 is not that label. `test_t0_limit.cpp` names `\ref{imaginary-Lindhard}` and implements $-(\pi/\bar{q})$. That citation does not select the card prefactor. Bookshelf photographs place Giuliani–Vignale Eq.~(4.45) on p.~173 with a $-\pi$ factor; that page does not replace label 41 or the card partner (§3.2).

Pines and Nozières remains the named baseline for the static value and the sign. Bookshelf photographs of Vol. I record the negative static $\chi(q,0)$ and the dielectric form that uses $\chi^n$ (§3.2). Giuliani and Vignale does not override the labels above.

---

## 1. Stage 0 card

The reduced function is the return value of `evaluate_lindhard` before DOS restoration.

| Item | Card |
|------|------|
| State | $\tau\to 0$, $\gamma=1$, $\omega=0$, then $\bar{q}\to 0$. A value computed at $q=0$ is not the card: the kernel divides by $q$ |
| Static value | Cold closed form at $\gamma=1$, limit $-1$. The same cold path at $\bar{\omega}=0$, $\bar{q}=10^{-4}$ returns $-\sqrt{\gamma}$ for $\gamma=0.25,0.5,1.5,2$, sign negative. The card state remains $\gamma=1$ |
| Sign | $\tilde{\chi}<0$. In `RPA.cpp`, the charge block is $1-\chi v$. With $v_{ee}>0$ that block is greater than $1$ |
| Real part | $\tau=0$ value of `analytic_stratonovich_re_contribution`. At $\bar{q}=1$, $\omega=0$: $-9.119796\times 10^{-1}$. The coefficient is the $\tau\to 0$ reduction of manuscript $(\pi\tau)/(4\bar{q})$: $\pi$ from $H$ and $\tau$ from $L\sim g/\tau$ cancel, leaving $/(4q)$ on the bare integral. Do not multiply that return by $\pi$ again |
| Imaginary part | $-(\pi\tau)/(4\bar{q})\,(L_--L_+)$. This is production $-(\pi\tau/\bar{q})$ divided by four, and it is the opposite sign from label `imaginary-Lindhard` |
| Hilbert | Manuscript kernel $\operatorname{Re}=(1/\pi)\,\mathcal{P}\int \operatorname{Im}(\bar{\omega}')/(\bar{\omega}'-\bar{\omega})\,d\bar{\omega}'$. On that kernel $H[\text{production Im}]=4\times$ cold Re. The card imaginary part reproduces cold Re |
| `sinc` | `real_lindhard_kk` does not call `sinc_hilbert_transform`. The return of that function is not the card real part. Production $N=$ `default_kk_sinc_nodes` $=128$. The manuscript choice is $N=16384$ |
| DOS | Outside the kernel, $D=3n/(2E_F)$, once. Natural-unit static value $-D$ |
| $g_s$ | Not a kernel argument. The unpolarized degeneracy inside $D$ and a second factor of $2$ are not both applied |

`sinc_hilbert_transform` is $\sum g(kh)\,(1-\cos\pi u)/(\pi u)$, $u=(\omega-kh)/h$, with no odd or even extension and no factor $(\pi\tau)/(4\bar{q})$. The manuscript error formula also carries factors of $i$. The code sum does not.

The cold comment on `analytic_stratonovich_re_contribution` says $(\pi/(4q))[\tilde{H}(\xi_-)-\tilde{H}(\xi_+)]$. The return is $(I_--I_+)/(4q)$, and the kernel comment defines $I(\xi)=\mathcal{P}\int (\gamma-s^2)/(\xi-s)\,ds$. With $H[g]=(1/\pi)\,\mathcal{P}\int g(s)/(s-\xi)\,ds$, that integral is $-\pi H[g]$, so the return is $-(\pi/(4q))(H_--H_+)$. The comment’s extra $\pi$ and its sign do not match the return. The missing $\pi$ matches the cancellation above. The sign matches $\tilde{\chi}<0$ and the limit $-1$, which is the opposite of $H$ applied to the positive manuscript imaginary part.

---

## 2. Checks that must fail

If any of the following is treated as a pass, Stage 0 has not locked.

### 2.1 Static value and sign

- Storing a result evaluated at $q=0$ as $-1$.
- Adopting the Appendix D $\omega=0$ formula, which is $+1/2$ at every $\bar{q}$ (label `t0-real-Lindhard`).
- Dropping the Appendix Re `NaN` at $\bar{\omega}=\bar{q}=1$ through `std::max`, then passing the remaining finite error $1.411$ under $|\Delta\operatorname{Re}|\le 2$. The cold closed form at that point is $-0.50000$.
- Adopting the Appendix Re $+0.489$ at $\bar{\omega}=0.05$ as the density-response sign.
- Equating `lindhard_static_divided_difference` at $kT\le 0$, which returns $0$, with the kernel’s $\tau=0$ step.
- Putting `coulomb_softening` $=0.01$ into the bubble’s $\bar{q}\to 0$ limit. That constant is only in `coulomb_potentials_rational`.

The closed form is positive at $\bar{\omega}=2$. The static gate is the sign at $\omega=0$. A sign change on the high-frequency side of the continuum is not, by itself, a failure of $\tilde{\chi}(q\to 0,\omega=0)<0$.

### 2.2 Factor of four and `sinc`

- Passing production $-(\pi\tau/\bar{q})$ as the Hilbert partner of the real part whose limit is $-1$.
- Covering the saved-grid ratio (engine Im) / (Appendix Im) $=3.99972\ldots 4.00000$ with $|\Delta\operatorname{Im}|\le 4$. The maximum absolute Im error on that grid is $2.356$.
- Taking `sinc_hilbert_transform` of production Im, at $\bar{q}=1$, $\bar{\omega}=0$, as the real part. `Stage0CardTest` prints $N=128$ as $+3.596431\times 10^{0}$ (difference from $-4\times$ cold Re: $-5.148783\times 10^{-2}$) and $N=1024$ as $+3.655671\times 10^{0}$ (difference $+7.752715\times 10^{-3}$). $-4\times$ cold Re is $+3.647918\times 10^{0}$.
- Passing a `sinc` sum of $0$ as $-1$ where the continuum is narrower than the step. At $\bar{q}=0.05$, $\omega=0$, `Stage0CardTest` prints step $4.144947\times 10^{-1}$ at $N=128$ and $1.465460\times 10^{-1}$ at $N=1024$, against $\bar{q}(\bar{q}+2)=1.025000\times 10^{-1}$. Both sums are $0$. Cold Re is $-9.997916\times 10^{-1}$.
- Leaving the positive $(\pi\tau)/(4\bar{q})$ of label `imaginary-Lindhard` in place. Its Hilbert limit is $+1$, which breaks $\tilde{\chi}<0$.
- Choosing $\pi/\bar{q}$ because of Giuliani–Vignale (4.45) or the comment’s Eq. (38). The compiled number 38 is label `cartesian-form-series-poles`. Label `imaginary-Lindhard` is number 41. The bookshelf photograph of p.~173 confirms the location of Eq.~(4.45) and does not make that page the card partner.

### 2.3 Paths, the saved grid, and the tests that do not lock Stage 0

- Treating the legacy $\xi$-sum ($\tau\ge 0.02$) and the cold closed form ($\tau<0.02$) as the same real part. The switch is `singularity_excision_tau_threshold` $=0.02$.
- Reading the legacy sum at $\tau=0.05$, $\omega=0$, $\bar{q}=0.02$, which `Stage0CardTest` prints as $-9.783255\times 10^{-1}$, as $-1$. Cold Re at that $\bar{q}$ is $-9.999667\times 10^{-1}$. The difference is $2.164117\times 10^{-2}$.
- Ignoring the gap between `simulator/output/output_t0_limit.dat` and the current cold path. That file (mtime 2026-07-13 11:39:14, sha256 `ebff4981cabb650b42a5c0a667b0404ef280a538bbff04be96a13cd9530c4f7b`) was not rewritten by the 2026-12-14 `ctest`. Its real column matches the legacy $\xi$-sum at $\tau=10^{-4}$ to at most $3\times 10^{-16}$. The current dispatcher sends $\tau<0.02$ to the cold path. At $\tau=10^{-4}$ no node satisfies $|\gamma-s^2|\le 40\tau$, so the residual sum is zero and the current real part is the closed form. The maximum gap is $0.0583$ at $\bar{\omega}=0.8$. `T0LimitTest` writes `output/output_t0_limit.dat` from the repository root. The 2026-12-14 run reproduced sha256 `1e99058cfaba41559131e363fcf89afcbfc3cc64e53271a8b82f7f4d4ecfa0af`, the 2026-11-23 file, whose first engine real part is the cold value $-9.112193163098169\times 10^{-1}$. Using the July file’s real column as the current cold real part fails this card.
- Implementing the cold comment’s $\pi/(4q)$ as the return. The return is $I/(4q)$ with $I=-\pi H[g]$.
- Locking Stage 0 by only these existing gates: `test_lindhard`’s $|\mathrm{KK}-\text{legacy loop}|<10^{-6}$ at $\tau=0.05$ (above $0.02$, so the legacy sum against itself); `test_t0_limit`’s $|\Delta\operatorname{Re}|\le 2$ and Im tolerance $4$; $|\operatorname{Re}(\tau=10^{-2})-\operatorname{Re}(\tau=10^{-4})|\le 10^{-4}$ (both temperatures are below $0.02$, so cold against cold); and the GV guard $|\operatorname{Re}|<10$ with a negative sign at one point.

`docs/simulator_architecture.md` states an engine Cauchy error class $O(10^{-259})$. That figure is the manuscript bound at $N=16384$. The same bound formula at the code’s $N=128$ is $1.0\times 10^{-22}$. The Fermi-log poles lie inside the strip the bound assumes, so the bound’s hypothesis is not met by this integrand.

### 2.4 DOS, $g_s$, and stages 1–2

- Adding $g_s$ to `evaluate_lindhard`, multiplying by $D$ both inside and outside the kernel, or applying Keldysh `spin_degeneracy` $=2$ again on a spin block.
- Marking Stage 1 or Stage 2 passed before the failures in §2.1–§2.3 are tests that can fail.
- Treating the identity $k_{F\sigma}=(6\pi^2 n_\sigma)^{1/3}=\,$`fermi_wavevector_from_rs` at $n_\uparrow=n_\downarrow=n/2$ as recovery of this card. At that point three different numbers exist: the closed form $-1$, the $\tau=0.05$ legacy sum $-9.783255\times 10^{-1}$, and `sinc` of production Im equal to $0$ at $\bar{q}=0.05$. Recovery means $-1$ and the partner $-(\pi\tau)/(4\bar{q})\,(L_--L_+)$.

Stage 1–2 call rules stay in [`00_design_plan.md`](00_design_plan.md) and [`01_wigner_boundary.md`](01_wigner_boundary.md). This section only states what must already have failed. `Stage0CardTest` is that test for the numerical mis-acceptances in §2.2 and for the legacy-versus-cold comparison in §2.3. It does not own $g_s$.

---

## 3. What the test closed, the reduction bridge, and Stage 1

### 3.1 Closed by `Stage0CardTest`

`simulator/tests/test_stage0_card.cpp` calls `sinc_hilbert_transform`, `real_lindhard_kk`, and `evaluate_gv_real_lindhard`. `ctest` at HEAD `ae914d1` on 2026-12-14 passed 17/17, including `Stage0CardTest`. The numbers below are that test’s printed values. Passing `ctest` does not retire the older gates in §2.3: `test_lindhard`, `test_t0_limit`, and the $|\operatorname{Re}|<10$ GV guard still pass without locking this card.

- $\bar{q}=1$, $\bar{\omega}=0$, $\gamma=1$: cold Re $-9.119796\times 10^{-1}$. `sinc` of production Im is $+3.596431\times 10^{0}$ at $N=128$ and $+3.655671\times 10^{0}$ at $N=1024$. $H[\text{production Im}](0)=-3.647918\times 10^{0}$, equal to $4\times$ cold Re within $1.745870\times 10^{-10}$.
- $\bar{q}=0.05$, $\bar{\omega}=0$: both `sinc` returns are $0$. Cold Re is $-9.997916\times 10^{-1}$.
- Production Im / manuscript $(\pi\tau)/(4\bar{q})\,(L_--L_+)$ at $\bar{q}=1$, $\bar{\omega}=0.5$, $\tau=0$ is $-4.000000$.
- $\tau=0.05$, $\bar{q}=1$, $\bar{\omega}=0$: $H[\text{production Im}]=-3.642340\times 10^{0}$, legacy Re $=-9.234630\times 10^{-1}$, and $H/4$ differs from that legacy sum by $1.287809\times 10^{-2}$.
- $\tau=0.05$, $\bar{\omega}=0$, $\bar{q}=0.02$: legacy Re $=-9.783255\times 10^{-1}$, equal to the $N=128$ `sinc_hilbert(L)` rebuild. The corrected principal-value integral $(\pi\tau)/(4\bar{q})\,(H[L]_--H[L]_+)$ is $+9.989269\times 10^{-1}$. Their difference is $-1.977252\times 10^{0}$. The rebuild at step $h=0.002$ equals the negative of that integral within $1.712186\times 10^{-12}$. Cold Re is $-9.999667\times 10^{-1}$.
- Cold Re at $\bar{\omega}=0$, $\bar{q}=10^{-4}$ equals $-\sqrt{\gamma}$ within $10^{-6}$ for $\gamma=0.25,0.5,1.5,2$, and $|\operatorname{Re}+1|<10^{-6}$ at $\gamma=1$. Every printed sample is negative.
- At $\bar{q}=1$, $\bar{\omega}=0.5$, $\gamma=1$, GV Re minus the KK real part is $-7.429474\times 10^{-1}$ at $\tau=0.05$ (GV $-1.545520\times 10^{0}$, legacy KK $-8.025730\times 10^{-1}$) and $-7.122898\times 10^{-1}$ at $\tau=10^{-4}$ (GV $-1.544848\times 10^{0}$, cold KK $-8.325587\times 10^{-1}$).
- Grid files, both written by `write_trajectory` in `simulator/tests/test_t0_limit.cpp`: `simulator/output/output_t0_limit.dat` is the 2026-07-13 11:39:14 legacy column (sha256 `ebff4981cabb650b42a5c0a667b0404ef280a538bbff04be96a13cd9530c4f7b`), thirteen minutes before excision commit `d17ffdc` (2026-07-13 11:52:33). `output/output_t0_limit.dat` is the cold column, sha256 `1e99058cfaba41559131e363fcf89afcbfc3cc64e53271a8b82f7f4d4ecfa0af`, first engine real part $-9.112193163098169\times 10^{-1}$, timestamp restored to 2026-11-23 19:58:02 after the run that reproduced those bytes.

### 3.2 Typeset number 38, and bookshelf page readings

`manuscript/two-fermi.log` records pdfTeX writing `two-fermi.pdf` (105 pages) on 21 July 2026. The `.aux`, `.log`, and `.pdf` share the timestamp 2026-07-21 11:23:33.

- Confirmed from the compile. Typeset number 38 is `\label{cartesian-form-series-poles}`: $\kappa_j'=\pm(1/\sqrt{2})\sqrt{\gamma+\sqrt{\gamma^2+(\pi\tau_j)^2}}$ and $\kappa_j''=\pm(1/\sqrt{2})\sqrt{-\gamma+\sqrt{\gamma^2+(\pi\tau_j)^2}}$, with $\tau_j=(2j+1)\tau$. The `.aux` stores that parent label as 38 and the two lines as 38a (`real-kappa`) and 38b (`imaginary-kappa`), printed page 15. The PDF text of that page shows (38a) and (38b) on those square roots. This equation does not contain $\chi^L$, $(\pi\tau)/(4\bar{q})$, or a sign for $\tilde{\chi}$.
- Confirmed from the compile. Label `imaginary-Lindhard` is 41 on printed page 17. The PDF shows the prefactor $(\pi\tau)/(4\bar{q})$ and the logarithm of that ratio, the same positive reduced imaginary part as the label in §0. `reduced-Lindhard` is 33, `real-Lindhard-Kramers-Kronig` is 44, `Hilbert-transformation` is 45, `t0-imaginary-Lindhard` is E1, and `t0-real-Lindhard` is E3. The `Lindhard.hpp` comment “manuscript Eq. (38)” does not name label `imaginary-Lindhard`.

The following page readings were checked against bookshelf photographs. Pines–Nozières: pp.~124–127, 134–135, 154–155, 164–165. Giuliani–Vignale: pp.~170–173. Those image files live under the Cursor assets path for this chat; they are not copied into `docs/spin_polarizaiton/`. Only page numbers, equation numbers, symbols, signs, and prefactors visible as printed text are recorded here. Handwritten ink on the photographs is not treated as the printed formula.

#### Pines and Nozières, Vol. I (absolute standard)

- Pages 124–125. Page 124 continues Ch.~2 *Response and Correlation in Neutral Systems*. Page 125 opens §2.5 *Density Response Function by the Landau Theory*. Printed equation numbers on this spread include (2.120), (2.121), and (2.122). The heading *Exact form of the macroscopic response function in some limiting cases* appears on p.~125, and the subsection *The static and quasistatic limits* ($\omega\ll q v_F$) begins at the bottom of p.~125 and continues onto p.~126. Blue handwritten marks beside (2.121) are annotations, not the printed formula.
- Pages 126–127, continuation of §2.5. Static response printed at the top of p.~126:
  $$
  \chi(q,0)
  =
  -\frac{m^* p_F}{\pi^2\hbar^3}\frac{1}{1+F_0^s}
  =
  -\frac{\nu(0)}{1+F_0^s},
  $$
  with $\nu(0)$ the density of quasiparticle states at the Fermi surface. The printed sign is negative. Eq.~(2.123) on the same page is $\chi(q,0)=-N/(m s^2)$, again with a printed minus sign. For $\omega\ll q v_F$, Eq.~(2.126) is
  $$
  \chi^{(1)}(q,\omega)
  =
  -\frac{i\pi}{2}\frac{\omega}{q v_F}\frac{\nu(0)}{(1+F_0^s)^2}.
  $$
  Page 127, limit (ii) (quasihomogeneous, $q v_F\ll\omega\ll\mu$): Eq.~(2.132) is the $\omega^{-2}$ sum, and Eq.~(2.133) for a translationally invariant system is
  $$
  \chi(q,\omega)=\frac{N q^2}{m\omega^2}
  $$
  (positive). The text states that this recovers the $f$-sum rule. The static minus sign and the high-frequency plus sign are both on these two pages. The sentence that opens p.~126 completes the static/quasistatic discussion begun at the bottom of p.~125.
- Pages 134–135, §2.6 *Response and Correlation at Finite Temperatures*. $\chi(q,\omega)=\chi'(q,\omega)+i\chi''(q,\omega)$, with $\chi'$ even and $\chi''$ odd in $\omega$. Eq.~(2.165) is $\chi''(q,\omega)$ (leading $-\pi$). Eq.~(2.166) is the Kramers–Kronig integral of $\chi''$. Eq.~(2.167) is $\chi''(q,\omega)=-\pi\bigl[S(q,\omega)-S(q,-\omega)\bigr]$. Eq.~(2.168) is the fluctuation–dissipation form $\chi''(q,\omega)=-\pi(1-e^{-\beta\omega})S(q,\omega)$. Eq.~(2.171) is $\tilde{S}(q,\omega)=-\frac{1}{2\pi}\chi''(q,\omega)\coth\frac{\beta\omega}{2}$.
- Pages 154–155, §3.2 *Dielectric Response Function*. Eq.~(3.21) is $\epsilon(\mathbf{q},\omega)=\mathbf{D}(\mathbf{q},\omega)/\mathbf{\mathcal{E}}(\mathbf{q},\omega)$. Eq.~(3.22) is $\epsilon=1+\frac{4\pi i e\langle\rho\rangle}{\mathbf{q}\cdot\mathbf{\mathcal{E}}}$. Eq.~(3.23) is $\frac{1}{\epsilon}-1=-\frac{4\pi i e\langle\rho\rangle}{\mathbf{q}\cdot\mathbf{D}}$. Eq.~(3.24) gives the screened potential $\varphi(\mathbf{q})=4\pi z/\bigl(q^2\epsilon(\mathbf{q},0)\bigr)$.
- Pages 164–165, §3.4 *Macroscopic Dielectric Response of a Quantum Plasma*. The Landau–Silin transport equation is cited as (3.45). The neutral correlation function is written $\chi^n(q,\omega)$. Eq.~(3.56) is
  $$
  \epsilon(q,\omega)=1-\frac{4\pi e^2}{q^2}\chi^n(q,\omega).
  $$

Against this card: the printed static $\chi(q,0)$ is negative, so the card’s $\tilde{\chi}<0$ and the RPA block $1-\chi v$ with $v_{ee}>0$ sit on the same sign. Eq.~(3.56) is the dielectric form that uses that proper response; screening requires $\chi^n$ negative when $\epsilon>1$. Eq.~(2.126) is not the card partner $-(\pi\tau)/(4\bar{q})\,(L_--L_+)$. Eq.~(2.133) is the high-frequency plus sign and is not the static gate. Eqs.~(2.166)–(2.171) match the manuscript’s use of a Kramers–Kronig / structure-factor link; they do not select the reduced imaginary prefactor. The link from the printed physical static value to the reduced card value $-1$ is the reduction bridge below, not a page identity.

#### Giuliani and Vignale (reference only)

These pages were checked against bookshelf photographs. They do not set the card.

- Pages 170–171, §4.4 / §4.4.3. Fig.~4.8 plots $-\chi_{0\sigma}(q,\omega)/N_\sigma(0)$. The text states that the static limit ($v=\omega/(q v_{F\sigma})=0$) of the Lindhard function tends to the negative of the density of states at the Fermi surface. Eq.~(4.38), dynamical long-wavelength limit $q\to 0$, $v\to\infty$, is printed as
  $$
  \chi_{0\sigma}(q,\omega)\longrightarrow\frac{n_\sigma q^2}{m\omega^2}
  $$
  (no printed minus sign; same high-frequency sign pattern as Pines–Nozières Eq.~(2.133)). Eq.~(4.39) is
  $$
  \lim_{q\to 0}\chi_{0\sigma}(q,q v_{F\sigma}\nu)=-N_\sigma(0)\,\Psi_d'(\nu+i\eta).
  $$
  Table 4.4 prints $\Psi_3'$, $\Psi_2'$, $\Psi_1'$. An earlier Arx transcription of Eq.~(4.38) with a leading minus does not match this photograph.
- Pages 172–173, §4.4.4. The printed locations match the legacy comments: Eq.~(4.44) on p.~172 and Eq.~(4.45) on p.~173. Eq.~(4.44) is $\operatorname{Re}\chi_{0\sigma}(q,\omega)/N_\sigma(0)$ as a leading-minus integral of $F_\sigma(x,T)$ against $3\mathrm{D}/2\mathrm{D}/1\mathrm{D}$ kernels. Eq.~(4.45) is $\operatorname{Im}\chi_{0\sigma}(q,\omega)/N_\sigma(0)$ with a global factor $-\pi$ times $3\mathrm{D}/2\mathrm{D}/1\mathrm{D}$ branches; the $3\mathrm{D}$ branch is a logarithm of a Fermi-factor ratio. Blue handwritten marks on these two equations are annotations on the photograph, not the printed text, and are not recorded as the formula. `docs/legacy_extraction/getLindhard.cpp` cites “Eq. (4.45) p. 173” and “Eq. (4.44) p. 172”; the page locations match. That citation is not the card’s imaginary partner.

Against this card: the static DOS limit on p.~170 is negative, consistent with $\tilde{\chi}<0$. Eq.~(4.38) is the high-frequency plus sign and is not the static gate. Eq.~(4.45)’s $-\pi$ and $3\mathrm{D}$ log ratio are not label `imaginary-Lindhard` (typeset 41, prefactor $+(\pi\tau)/(4\bar{q})$) and are not the card partner $-(\pi\tau)/(4\bar{q})\,(L_--L_+)$. Giuliani and Vignale does not override typeset 38/41, the card’s $\gamma=1$ static $-1$, or that partner. The measured GV-minus-KK gaps in §3.1 remain code values.

#### Reduction bridge (not a page identity)

Pines–Nozières p.~126 prints, in physical units,
$$
\chi(q,0)
=
-\frac{m^* p_F}{\pi^2\hbar^3}\frac{1}{1+F_0^s}
=
-\frac{\nu(0)}{1+F_0^s},
$$
and Eq.~(2.123) $\chi(q,0)=-N/(m s^2)$. Those lines do not print the reduced numeral $-1$. The card’s $-1$ is therefore not a character-for-character page identity with either formula.

The bridge that closes this item is:

1. **Sign.** The printed static response is negative. That is the absolute baseline for the card’s $\tilde{\chi}<0$ and for the RPA block $1-\chi v$ with $v_{ee}>0$.
2. **Reduction.** Label `reduced-Lindhard` and §1 take the kernel return as $\chi/(\hbar D)$ before DOS restoration. $D=3n/(2E_F)$ is applied once outside the kernel. Natural-unit static value is then $-D$.
3. **State.** Free-gas Landau parameter $F_0^s=0$ and the card state $\tau\to 0$, $\gamma=1$, $\omega=0$, $\bar{q}\to 0$ make the reduced static limit $-1$. That limit is the §1 convention, not a reprint of $-\nu(0)/(1+F_0^s)$.
4. **Test.** `Stage0CardTest` (and `ctest` 17/17 on 2026-12-14) asserts $|\operatorname{Re}+1|<10^{-6}$ at $\bar{q}=10^{-4}$, $\gamma=1$, and prints the cold closed form at $\bar{q}=1$, $\bar{\omega}=0$ as $-9.119796\times 10^{-1}$.

This bridge completes the former “page identity” open item. It does not claim that Pines–Nozières prints $-1$.

### 3.3 Before Stage 1

Stage 1’s exit, one owner for `g_s`, stays in [`00_design_plan.md`](00_design_plan.md). This file does not restate it and does not edit that file.

The numerical gates in §2.2 and the legacy-versus-cold check in §2.3 are assertions in `Stage0CardTest`. The older gates listed in §2.3 still pass and still do not lock this card by themselves. The reduction bridge above closes the literature-size gap for $-1$; it is not a $g_s$ test.

Later stages cite §1: $\gamma=1$ static value $-1$, sign $\tilde{\chi}<0$, and partner $-(\pi\tau)/(4\bar{q})\,(L_--L_+)$. `Stage0CardTest` does not add $g_s$ to `evaluate_lindhard` and does not fail a second factor of $2$. That regression is Stage 1’s exit in `00_design_plan.md`.

