# Q-μ sinc / FP audit — tolerance draft v1

**Status:** `Q_MU_SINC_FP_TOLERANCE_DRAFT_V1`. The values in §1 are approved as directed and locked for v1. **No sweep was executed.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`../q_mu_80_to_0k_audit_followup_note.md`](../q_mu_80_to_0k_audit_followup_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `b4c5f28851b04015e1d95b66be7e44f2c01c9bfd`

---

## 1. Locked tolerance table

| # | Item | Fp64 | Fp128 | Fp256 | Rule |
|---|------|------|-------|-------|------|
| 1 | Inter-rung convergence, `Δ_rung` | Baseline only. No standalone pass | `<= 1e-12`, with a decreasing trend under grid refinement | `<= 1e-30`, with a decreasing trend under grid refinement | Agreement on a shared grid and cutoff cannot pass by itself |
| 2 | Sinc truncation / tail residual, `ε_trunc` | `<= 1e-4`. Diagnostic ceiling | `<= 1e-6` | `<= 1e-8` | Abort / hold if truncation exceeds the `T=0` shift |
| 3 | Thermal response survival, `ε_thermal` | `t0_delta > 0`, cutoff not vanished | Same | Same | `t0_delta == 0` or Fermi-edge blowup excludes the sample from `T_min` |
| 4 | Monotonicity / discontinuity, `ε_mono` and the `τ=0.02` jump | `mono_hold=1` | Same | Same | `mono_hold=0` (`mono_exception_open`) blocks floor promotion |
| 5 | Fallback / downcast budget | `fallback_flag=0` | Same | Same | `ulp_downcast` is recorded only. `fallback_flag=1` or `PRECISION_HOLD` invalidates the rung |

The same numbers apply to each species, and each species is judged separately. Values are absolute, in the reduced units of the logged `Re χ`. All five items must hold. Passing one does not offset failing another.

---

## 2. Floor establishment rules

1. `T_min` must hold at its own temperature **and at every tested temperature above it**.
2. `electron_majority`, `electron_minority`, and `ion_fe` each get their own entry. They are never averaged or combined.
3. Any failure, exclusion, invalid rung, missing row, or undefined criterion makes that temperature fail.
4. If no temperature qualifies, the entry is the string `"not_established"`. It is never `0`.
5. An established floor would be a numerical limit only. It would not lift Q-μ HOLD.
6. The §1 values are not changed after sweep output is seen. A change needs a new version and a new directive before the affected run.

---

## 3. How the limits compare with recorded values

These limits were set after earlier audit results were known, but before any sweep in this plan. The comparison uses recorded values only.

| Item | Recorded value | Consequence |
|------|----------------|-------------|
| 1 | On the 63 default rows, the largest `\|Fp128 − Fp64\|` is `2.9e-14` and the largest `\|Fp256 − Fp128\|` is `9.5e-36` | Both numeric caps are already met on the production grid. The caps alone screen out little, so the refinement requirement carries the weight |
| 2 | The 80 K majority reference shift is `2.16e-07` | The Fp64 and Fp128 ceilings are larger than the electron shift. The comparison with the `T=0` shift is therefore the binding rule there |
| 3 | At `γ=(2h)²`, nodes survive and `t0_delta > 0`, but the shift is about 720 to 62,000 times the reference | `t0_delta > 0` alone would accept a badly wrong value. The blowup exclusion must catch it |
| 3 | At `γ=1`, all ladder electron rows have `t0_delta=0` | Those rows are excluded. They give no electron floor |
| 4 | `ion_fe` has `mono_hold=0` at 0 K on all rungs | On the current `γ=1` ladder the `ion_fe` floor is `"not_established"` |
| 4 | The grid-independent reference shows the same ion reversal | This gate blocks a feature that is not a quadrature error. The block stands. It is a conservative policy, not evidence of a numerical fault |
| 4 | The `8.5e-3` jump lies between ladder rows | `mono_hold` on the ladder temperatures does not detect it. The Stage 4 bracket is still required |

Truncation belongs to the grid, not the rung. Because all rungs must pass, `1e-8` is the effective `ε_trunc` limit for any floor decision, subject to the tighter `T=0`-shift rule.

---

## 4. Definitions still open

The directed values do not settle the points below. Until each is settled, a decision that depends on it fails closed under §2 rule 3.

| Open point | Why it matters |
|------------|----------------|
| What must show the "decreasing trend" in item 1 | Rung differences on one grid are rounding differences and need not shrink as nodes are added. The change in `Re χ` between successive grids on each rung is the more natural quantity |
| Which rung pair each `Δ_rung` cap uses | §3 assumes Fp128 against Fp64 and Fp256 against Fp128, matching the logged deltas |
| What `ε_trunc` covers | Read here as finite extent and cut only. The grid-step error is separate and has no limit in v1 |
| Which `T=0` shift item 2 uses | Production gives `0` for `γ=1` electrons. The reference shift is usable; its own error must also be bounded |
| Numeric threshold for "Fermi-edge blowup" | No value was given |
| "Cutoff not vanished" on `fd_only` rows | That `Re` path has no cut or residual nodes. Record survival as `"n/a"` and judge `t0_delta` alone |
| Numeric limit for the `τ=0.02` jump | Only the `mono_hold` rule was given |

### 4.1 Relation to the plan's named tolerances

| Plan name | Status after v1 |
|-----------|-----------------|
| `tol_rung` | Set by item 1 |
| `tol_abs` for `E_abs` | **Unset.** `ε_trunc` does not cover total error against the reference |
| `tol_th` for `E_th` | **Unset.** Item 3 tests survival, not accuracy |
| `tol_ref` for reference convergence | **Unset** |
| `tol_n` for density residual | **Unset** |

The plan's rule is unchanged: a run cannot start while a tolerance it needs is unset. The protocol's `T_min` definition needs `tol_abs` and `tol_th`, so **v1 alone does not permit a `T_min` decision**.

---

## 5. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint / prior lock observation | `b6a6be91da0430a487e3dbe306dab7888469d7fe` / `eed78b8c7dbff9fe3dde6871ce2dd1790b7b24d6` |
| Keldysh HEAD / dirty porcelain | `5861f7e713d7f07bd645f721f92862c835d413e7` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 6. Fact / Inference / Proposal

**Fact.** The five-item table and the floor rules are recorded as directed. No sweep was run. The recorded values in §3 come from the earlier audit logs and the follow-up note. `tol_abs`, `tol_th`, `tol_ref`, and `tol_n` remain unset.

**Inference.** The FP limits test arithmetic consistency well but do not bound quadrature error. Without limits on `E_abs` and `E_th`, a stable but wrong value could meet items 1, 3, and 5.

**Proposal.** Settle the §4 definitions and set the four remaining tolerances in a v2 before any run. For item 1, apply the trend to the change between successive grids on each rung. For item 3, define blowup as a limit on `E_th`, which would also supply `tol_th`.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not execute a sweep or establish any `T_min`.
- Rung agreement is not quadrature accuracy.
- Does not lift Q-μ HOLD or resolve the `mono_hold=0` exception.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change the production kernel or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
