# PolyLog Hurwitz / Lerch G1–G6 review

**Status:** `Q_MU_POLYLOG_HURWITZ_LERCH_G1_G6_REVIEW_NOTE`. **Documentation only.** Records the already-completed off-repository Hurwitz zeta / Lerch Phi G1–G6 review. No code, test, data, figure, quadrature, out-of-repository harness, or tolerance draft is changed. Prior notes stay unedited. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe`. FP256 stays NO-GO. This note does **not** lift HOLD, does **not** set `T_min`, does **not** authorize FP256, and does **not** add a Hurwitz or Lerch evaluator to the repository. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`polylog_joint_uh_gate_review_note.md`](polylog_joint_uh_gate_review_note.md) · [`polylog_sample1_unmeasured_3item_ro_note.md`](polylog_sample1_unmeasured_3item_ro_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-26<br>
**Baseline HEAD (parent / pre-commit):** `1be1f7a66e294ce745d1c5760c25f2bfa3e48c28`

---

## 1. Result

- **Off-repo origin.** The G1–G6 candidate was evaluated outside this repository. The declared parameter set used `U=64`. `h` is unused, because this candidate is not a Mellin mesh.
- **Software FP128 and diagnostic FP256 are not native hardware results.** Native IEEE binary128 and binary256 were unavailable. The FP128 rows are software 113-bit diagnostics. The FP256 rows are off-repo 237-bit diagnostics. Neither row is a native hardware result, and neither row authorizes FP256 in the product.
- **No Hurwitz/Lerch evaluator exists in the repository.** Read-only checks at this HEAD found Riemann zeta and a series/Mellin polylogarithm. They found no Hurwitz `ζ(s,a)` or Lerch `Φ` evaluator. This documentation commit does not add one.
- **G3 has the largest s=0.058 FP64 residual, `1.8346260e-13`.**
- **G6 cancellation is about `790.46`.** The G6 FP64 residual is `1.6239678e-11`. The residual argument is near `-π` and describes the error vector. The value phase stays within `3.2505e-12` rad of `Li_hp`.
- **G5 Lerch cancellation is `0.813`.** The two-term Hurwitz `ln(-z)` diagnostic cancellation is `21.74`. That diagnostic is not the candidate path.
- **G2 candidate residual arg is `+0.064088` rad.** The prior reference phase is `+0.042387` rad. The prior figure is the compiled-reference phase, not a required candidate phase.
- **Zero `±π` value-branch jumps.** None of the 18 rows shows a value-phase jump onto the opposite sheet.
- **Decision.** Keep Q-μ on HOLD. Keep FP256 NO-GO. Do not add a repository Hurwitz/Lerch implementation from this audit.
- **This documentation commit did not rerun the prototype.** Figures below are the already-measured figures from the completed off-repository G1–G6 review. No recorded residual was remeasured in this commit.
- **This note does not lift HOLD, does not set `T_min`, does not set `allow_promote=1`, and does not authorize FP256.**

---

## 2. Off-repo origin and in-repo search

The already-completed review used one declared parameter set for all six points. `(U, h)` was not tuned per point.

| Parameter | Value | Role |
|-----------|------:|------|
| `U` | 64 | Euler–Maclaurin cutoff after the Hurwitz real-part shift |
| `h` | unused | This candidate is not a Mellin mesh; recorded so the set is explicit |
| `shift_min_re` | 8 | Hurwitz real-part shift target |
| `M_bernoulli` | 18 | Maximum Bernoulli pairs `B2…B36`, with declared early stop if a correction grows |
| `lerch_series_radius` | 1 | Series used only for `|z|<1` |
| `unit_circle_tol` | `1e-12` | `| |z|−1 |` threshold for the two-term Hurwitz path |

No Mellin `(U, h)` from `simulator/src/core/ComplexPolylogarithm.hpp` was reused or retuned.

Public identities used off-repository, recorded here as already declared: Lerch series `Φ(z,s,1)` and `Li_s(z) = z Φ(z,s,1)` for `|z|<1` (DLMF 25.14.1 and 25.14.3); DLMF 25.12.13 for `|z|>1`; Hurwitz `ζ(s,a)` Euler–Maclaurin after a real-part shift (DLMF 25.11.1, 25.11.3, and 25.11.7); and the public two-term Hurwitz form for `|z|=1` and non-integer `s`. Path rule, identical for every point: `|z|<1` uses the Lerch series; `|z|=1` uses the two-term Hurwitz form; `|z|>1` uses DLMF 25.12.13 plus the Lerch series of `1/z`.

Repository search at this documentation baseline found no Hurwitz or Lerch evaluator. `simulator/src/core/RiemannZetaBorwein.cpp` evaluates Riemann `ζ(s)`. `simulator/src/core/ComplexPolylogarithm.cpp` evaluates `Li_s(z)` by the power series for `|z|<1` and by a Mellin trapezoid otherwise. `evaluate_polylog_reference` uses the public expansion about `z=1` with Riemann zeta. Neither path evaluates Lerch `Φ` or Hurwitz `ζ(s,a)`. Spelling-list text and a legacy Lindhard helper named `approxPhi` are not Lerch evaluators.

Because no in-repo evaluator exists, the candidate remained an off-repository diagnostic. Nothing from that candidate is written into `simulator/src/` or `simulator/tests/` by this note.

---

## 3. Precision labels and independent `Li_hp`

| Requested precision | Machine status | How the row was filled |
|---------------------|----------------|------------------------|
| FP64 | Available: native IEEE binary64 | Native `complex` / `float` candidate |
| FP128 | Native IEEE binary128 / `_Float128` / libquadmath unavailable. Apple `long double` is 80-bit extended, not binary128 | Software diagnostic: mpmath working precision 113 bits. Row is labeled software, not native FP128 |
| FP256 | Native IEEE binary256 unavailable | Off-repo diagnostic only: mpmath working precision 237 bits. Does not authorize FP256 in the product |

No native FP128 or FP256 row was recorded. Cancellation ratio is `max|T_i| / |eval|`. Ladder delta is `|eval−Li_hp|_now − |eval−Li_hp|_previous`. FP64 has no previous precision.

Independent 50-dps `Li_hp` references already measured with mpmath 1.3.0 `polylog`. `s=0.058` is the decimal value. G4 uses `z = exp(i π/3)` at 50 dps.

| Point | Label | s | z | `Li_hp` (50 dps) |
|-------|-------|---|---|------------------|
| G1 | Sample 7 | 0.058 | 2+0.01i | `−2.0600257406253304001306510934205153626870878692333 + 0.27470014168566241418484666451217251795560635268046 i` |
| G2 | Sample 1 | 0.058 | −3+0.5i | `−0.79097983623816669747245607785790066073330061053765 + 0.035216468923048366556644854331756187196811886248185 i` |
| G3 | Cut-Edge | 0.058 | 1.01+1e-4i | `−78.859917669504466905877077574133111245594855902261 + 15.187806428884684647961906914224251275057170817748 i` |
| G4 | Unit-Arc | 0.058 | exp(i π/3) | `−0.46549053104092766993540076260381029539076910278718 + 0.88933054021087218054417770423101321232748419962985 i` |
| G5 | Small-z | 0.058 | 0.2+0.1i | `0.22956675741129173328197685754010757850153698730014 + 0.1513654799896735105015496435372042981884431176463 i` |
| G6 | Order-Shift | 2.0 | 2+0.01i | `2.4517182668604989032751561407463913343526632706088 + 2.1776251930609060223633588401015574778457244734182 i` |

These G1 and G2 values match the previously recorded 50-digit sample-7 and sample-1 `Li_hp` figures.

---

## 4. G1–G6 18-row precision, residual, cancellation, and ladder-delta table

All figures in this section are already measured in the completed off-repository G1–G6 review. This documentation commit did not remeasure them.

| point | precision | \|eval-Li_hp\| | arg(eval-Li_hp) rad | cancellation ratio | ladder delta vs previous precision |
|-------|-----------|---------------:|--------------------:|-------------------:|-----------------------------------:|
| G1 | FP64 | 1.3661140e-15 | −0.19687741 | 10.631576 | — |
| G1 | FP128 software | 1.0373337e-33 | −0.48223952 | 10.631576 | −1.3661140e-15 |
| G1 | FP256 diagnostic | 1.3385354e-51 | −3.0527301 | 10.631576 | −1.0373337e-33 |
| G2 | FP64 | 7.7593081e-16 | +0.064088388 | 27.916896 | — |
| G2 | FP128 software | 4.5370569e-34 | +0.061004377 | 27.916896 | −7.7593081e-16 |
| G2 | FP256 diagnostic | 5.5171113e-52 | +0.049490012 | 27.916896 | −4.5370569e-34 |
| G3 | FP64 | 1.8346260e-13 | +0.095349863 | 5.4092509 | — |
| G3 | FP128 software | 8.5806122e-31 | +0.12663109 | 5.4092509 | −1.8346260e-13 |
| G3 | FP256 diagnostic | 8.7369896e-48 | +2.9401199 | 5.4092509 | −8.5806122e-31 |
| G4 | FP64 | 1.0383758e-15 | +1.6981941 | 22.026484 | — |
| G4 | FP128 software | 1.0195965e-34 | +0.62200485 | 22.026484 | −1.0383758e-15 |
| G4 | FP256 diagnostic | 3.9516208e-52 | −0.84409580 | 22.026484 | −1.0195965e-34 |
| G5 | FP64 | 3.7040473e-17 | +2.4264969 | 0.81318335 | — |
| G5 | FP128 software | 3.3897191e-35 | +1.1888470 | 0.81318335 | −3.7040473e-17 |
| G5 | FP256 diagnostic | 3.2584530e-52 | −1.8905894 | 0.81318335 | −3.3897191e-35 |
| G6 | FP64 | 1.6239678e-11 | −3.1312998 | 790.46259 | — |
| G6 | FP128 software | 4.2074009e-30 | −3.0883328 | 790.46259 | −1.6239678e-11 |
| G6 | FP256 diagnostic | 3.4126772e-51 | −2.3169820 | 790.46259 | −4.2074009e-30 |

Path by point, same at every precision: G1/G2/G3/G6 `inversion+Lerch`; G4 `two-Hurwitz`; G5 `Lerch-series`.

FP256 `|eval−Li_hp|` for G1, G2, G4, G5, and G6 equals the gap between the recorded 50-dps `Li_hp` and an 80-dps `polylog` of the same arguments, to the printed digits. G3 FP256 `|eval−Li_hp|=8.7369896e-48` is likewise that 50-dps floor, because `|Li_hp|≈80.3`. Versus 80-dps `polylog`, the FP256 residuals are G1 `2.2425422e-59`, G2 `1.7493365e-59`, G3 `2.2435636e-59`, G4 `1.8813173e-59`, G5 `7.4668995e-72`, G6 `3.6880378e-67`.

G3 FP64 residual `1.8346260e-13` is the largest s=0.058 FP64 residual in this table. G6 FP64 cancellation ratio is `790.46259` (about `790.46`), and the G6 FP64 residual is `1.6239678e-11`. G6 FP64 residual argument is `−3.1312998` rad, near `-π`. G2 FP64 residual argument is `+0.064088388` rad (`+0.064088` rad at the figures named in this note). G5 FP64 cancellation ratio is `0.81318335` (`0.813`).

---

## 5. G1–G6 6-row summary table

| point | s | z | best precision | best \|eval-Li_hp\| | branch-jump | notes |
|-------|---|---|----------------|--------------------:|-------------|-------|
| G1 | 0.058 | 2+0.01i | FP256 diagnostic | 1.3385354e-51 | none | Inversion path. Residual falls FP64 → FP128 → FP256. FP256 figure is the 50-dps `Li_hp` floor. Cancellation ratio ≈ 10.63 |
| G2 | 0.058 | −3+0.5i | FP256 diagnostic | 5.5171113e-52 | none | Candidate `arg(eval−Li_hp)` at FP64 is `+0.064088388` rad. Prior compiled context `arg(ref−Li_hp)=+0.042387` rad is the reference phase, not a required candidate phase. Value phase `arg(eval)−arg(Li_hp)` stays `O(10^{−16})`. Cancellation ratio ≈ 27.92 |
| G3 | 0.058 | 1.01+1e-4i | FP256 diagnostic | 8.7369896e-48 | none | Cut-edge. FP64 residual `1.8346260e-13` is the largest s=0.058 FP64 residual. `|1/z|≈0.9901`, so the Lerch series of `1/z` is long. FP256 figure is the 50-dps floor for `|Li|≈80.3` |
| G4 | 0.058 | exp(i π/3) | FP256 diagnostic | 3.9516208e-52 | none | Unit circle. Two-term Hurwitz path. Cancellation ratio ≈ 22.03. Residual falls monotonically |
| G5 | 0.058 | 0.2+0.1i | FP256 diagnostic | 3.2584530e-52 | none | Lerch series. Candidate cancellation ratio `0.81318335`, so the series itself does not cancel. Diagnostic two-term Hurwitz evaluation of the same point has `ln(−z)≈−1.497866−2.677945 i` and cancellation ratio `21.73931`. That diagnostic is not the candidate path |
| G6 | 2.0 | 2+0.01i | FP256 diagnostic | 3.4126772e-51 | none | Order shift. Cancellation ratio ≈ 790.46. FP64 residual `1.6239678e-11`. Residual argument `≈−3.1313` rad is the error direction; `arg(eval)−arg(Li_hp)=3.2505e-12` rad, not a `±π` value jump. Two-term Hurwitz form is unused because `Γ(1−s)` poles at integer `s` |

---

## 6. Branch, G2 phase, G5 cancellation, and FP256 monotonicity

**`±π` branch jumps.** None observed. For every one of the 18 rows, `|arg(eval)−arg(Li_hp)|` is far from `π`. The largest value-phase gap is G6 FP64 `3.2505e-12` rad. G6 residual arguments near `-π` describe the error vector. They are not a jump of `Li_s(z)` onto the opposite sheet. Zero `±π` value-branch jumps were recorded.

**G2 phase.** Prior compiled context is `arg(ref−Li_hp)=+0.042387` rad. That figure is the compiled-reference phase, not a required candidate phase. Already-measured candidate phases of `eval−Li_hp` are `+0.064088388` rad at FP64, `+0.061004377` rad at software FP128, and `+0.049490012` rad at diagnostic FP256 versus the 50-dps record. The candidate value remains on the same sheet as `Li_hp`. This note records the G2 candidate residual arg `+0.064088` rad against the prior reference phase `+0.042387` rad.

**G5 `log(−z)` cancellation.** The candidate evaluates G5 by the Lerch series and does not form `ln(−z)`. Candidate cancellation ratio is `0.81318335` (`0.813`). A diagnostic two-term Hurwitz evaluation, which does use `ln(−z)`, recovers `Li_hp` at high precision and shows cancellation ratio `21.73931` (`21.74`) from summands of size about `2.93` and `3.05` leaving `|Li|≈0.275`. So G5 `log(−z)` cancellation is present on the Hurwitz two-term form and absent from the declared Lerch-series candidate path.

**FP256 monotonicity.** For every point, diagnostic FP256 `|eval−Li_hp|` is smaller than both the FP64 residual and the software FP128 residual. The decrease is strict at every step of the ladder. This is an off-repo diagnostic of working precision. It does not authorize FP256 in the product. FP256 remains NO-GO as governance. Diagnostic FP256 rows are not native hardware results.

---

## 7. Decision

Keep Q-μ on HOLD. Keep all three species `T_min="not_established"`. Keep `allow_promote=0`. Keep FP256 NO-GO. Do not add a Hurwitz or Lerch evaluator to the repository from this audit. Do not treat software FP128 or diagnostic FP256 rows as native hardware results. Do not adopt ZetaRPA Option C as a method, Q2, Q4, Option B, or the ion `fd_only` draft.

---

## 8. Governance

| Item | Value |
|------|-------|
| Prior notes | Unedited, including [`polylog_joint_uh_gate_review_note.md`](polylog_joint_uh_gate_review_note.md), [`polylog_sample1_unmeasured_3item_ro_note.md`](polylog_sample1_unmeasured_3item_ro_note.md), [`polylog_sample1_cancellation_review_note.md`](polylog_sample1_cancellation_review_note.md), [`polylog_mellin_left_tail_restoration_note.md`](polylog_mellin_left_tail_restoration_note.md), [`polylog_4step_quadrature_comparison_note.md`](polylog_4step_quadrature_comparison_note.md), [`polylog_9sample_error_decomposition_note.md`](polylog_9sample_error_decomposition_note.md), and [`q_mu_scoping_audit_note.md`](q_mu_scoping_audit_note.md) |
| Keldysh | Keldysh RO tracking is excluded/deferred per governance. No live SHA recorded here. MosaiQ-Keldysh was not opened |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for `electron_majority`, `electron_minority`, and `ion_fe` |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Spin-RG integration | NO-GO |
| Ion `fd_only` draft | Not adopted |
| Q2, Q4, Option B | Not adopted |
| Option C | Flag only |
| FP256 | NO-GO |
| Hurwitz / Lerch in repo | None. This note adds none |
| Locked ZetaRPA weights | Unchanged by this note |
| `evaluate_lindhard` | Four-argument. Unchanged |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Ladder log | Locked sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. Re-hashed on this machine at the already-known out-of-repository path. Match. Size 168874, mode `0644`, mtime `2026-12-25 06:22:40 KST`. Not rewritten. No absolute machine path is recorded here |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Seal reference only. Not re-checked. Contents not read |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| Push | none |

---

## 9. Fact / Inference / Proposal

**Fact.** At HEAD `1be1f7a66e294ce745d1c5760c25f2bfa3e48c28` with parent `f0b20af728c8d18894d575b4110944c8388c1fe8`, the repository has Riemann zeta and a series/Mellin polylogarithm, and no Hurwitz zeta or Lerch Phi evaluator. An off-repository candidate using DLMF 25.14.3, DLMF 25.12.13, DLMF 25.11 Euler–Maclaurin, and the public two-term Hurwitz form was evaluated at native FP64, software 113-bit FP128, and diagnostic 237-bit FP256, with one parameter set `U=64`, `h` unused. Independent 50-dps `Li_hp` values are recorded in §3. The 18 residuals, phases, cancellation ratios, and ladder deltas are recorded in §4. The 6-row summary is recorded in §5. No `±π` value-branch jump occurred. G3 FP64 residual `1.8346260e-13` is the largest s=0.058 FP64 residual. G2 candidate FP64 residual phase is `+0.064088388` rad (`+0.064088` rad). G5 candidate cancellation ratio is `0.81318335` (`0.813`); the two-term Hurwitz diagnostic cancellation ratio is `21.73931` (`21.74`). G6 cancellation is about `790.46`, G6 FP64 residual is `1.6239678e-11`, the G6 error argument is near `-π`, and the G6 value phase stays within `3.2505e-12` rad of `Li_hp`. Diagnostic FP256 reduced every residual versus FP64 and versus software FP128. Software FP128 and diagnostic FP256 are not native hardware results. Native IEEE binary128 and binary256 are unavailable on this machine. This documentation commit did not rerun the prototype. The ladder-log hash matches the lock. Dual-Res was not re-checked. Keldysh RO tracking is excluded/deferred per governance. This note does not lift HOLD, does not set `T_min`, and does not authorize FP256. FP256 stays NO-GO. Q-μ stays HOLD. No repository Hurwitz/Lerch implementation is added.

**Inference.** On these six points the Hurwitz/Lerch candidate is limited by working precision, except that G6 FP64 shows a large inversion cancellation ratio `≈790` and a residual `1.62e-11`. Raising software precision reduces that residual, so the FP64 G6 gap is consistent with cancellation under binary64 arithmetic rather than a branch error. G5 does not need `ln(−z)` on the Lerch path; the `ln(−z)` cancellation appears only if the two-term Hurwitz form is used at small `z`. The G2 candidate phase is a property of this residual and is not required to equal the prior compiled-reference phase `+0.042387` rad. These readings are algorithm observations only. None of them is a `T_min`, a HOLD lift, or an FP256 authorization.

**Proposal.** Keep Q-μ on HOLD, `allow_promote=0`, Option C flag only, Q2/Q4/Option B non-adopted, and the ion `fd_only` draft non-adopted. Keep FP256 NO-GO. Do not add a Hurwitz or Lerch evaluator to `simulator/src/core/` from this note. Do not treat the software FP128/FP256 diagnostic rows as native hardware results. If a later directive asks for an in-repo prototype, that order would still need a declared single parameter set, a 50-dps `Li_hp` comparison on G1–G6, and the same branch, G2-phase, and G5-cancellation checks, without editing the tree from this audit. Do not push this branch from this note.

---

## 10. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not edit prior notes, `simulator/src/**`, or `simulator/tests/**`.
- Does not rerun the prototype, CTest, or an ion run.
- Does not authorize FP256 or a repository Hurwitz/Lerch implementation.
- Does not treat software FP128 or diagnostic FP256 as native hardware results.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
