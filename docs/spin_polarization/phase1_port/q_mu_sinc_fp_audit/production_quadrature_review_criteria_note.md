# Production quadrature review: card ruling and pre-run criteria

**Status:** `Q_MU_PROD_QUAD_REVIEW_CRITERIA_NOTE`. Opens the review on paper and fixes its criteria before any candidate is evaluated. **How Stage 0 card §1 applies to adopting Options C and F is still `PENDING_USER_RULING`.** No code edit, no sweep, no kernel change approved. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`production_quadrature_review_scope_note.md`](production_quadrature_review_scope_note.md) · [`tolerance_draft_v6.md`](tolerance_draft_v6.md) · [`../../02_stage0_spec_card.md`](../../02_stage0_spec_card.md) §1<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `cad9d2ccabb0a8b9fb8d71b9fef4c747a61b57eb`

---

## 1. Summary

- **Option B is excluded.** It contradicts the card as written.
- **Options C and F may be compared as audit-only prototypes.** That leaves production and the card unchanged. Adopting either one needs a user ruling first (§2).
- **Only F used at every `τ>0` can meet the full criteria.** C, and F used only below the switch, leave the `fd_only` error in place at and above `τ=0.02`.
- **Limits are those of v6, unchanged.** The samples, `τ` values, cost limit, and outcome rules are fixed in §4 to §7.
- **Nothing may run yet.** Freezing the old audit grid is a separate directive and comes first.

---

## 2. Stage 0 card §1 and `N=128`

**What the card says.** In the `sinc` row of §1: "Production `N = default_kk_sinc_nodes = 128`." The section may not be reopened ([`../governance_lock.md`](../governance_lock.md) §3). It is quoted here, not edited or reinterpreted as amended.

**What is unclear.** The card state is `τ→0`, where `Re χ` is a closed form and uses no nodes. The entry could therefore be read in two ways:

| Reading | Meaning |
|---------|---------|
| Narrow | The named constant stays `128`. A method that does not use that constant is outside the entry |
| Broad | Production `Re χ` at `τ>0` stays on the 128-node sum |

**Working interpretation for this review.** It is provisional and is not a ruling:

| Option | Prototype outside production | Adoption in production |
|--------|------------------------------|------------------------|
| B, larger `N` | **Excluded** | **Excluded.** Contradicts both readings |
| C, separate grid below the switch | Allowed, because production is untouched | `PENDING_USER_RULING`. Possible only under the narrow reading |
| F-low, edge-resolving below the switch | Allowed, same reason | `PENDING_USER_RULING`. Possible only under the narrow reading |
| F-full, edge-resolving at every `τ>0` | Allowed, same reason | `PENDING_USER_RULING`. Possible only under the narrow reading. It would also replace the `τ=0.05` sum that `Stage0CardTest` asserts |

**Question for the user:** does the `N=128` entry bind only the named constant (narrow), or every production `Re χ` sum at `τ>0` (broad)?

- Under the broad reading no option can be adopted. The review could still report prototype results.
- Until there is a ruling, the broad reading applies to any production edit.
- Under either reading, `default_kk_sinc_nodes` stays `128`, and the card's sign, normalization, and `τ=0` value stay as they are.

---

## 3. Options compared

| Option | Role |
|--------|------|
| A, current production | Baseline |
| C | Candidate, for `0 < τ < 0.02` |
| F-low | Candidate, for `0 < τ < 0.02` |
| F-full | Candidate, for every `τ > 0` in range |

Not compared: B is excluded by §2. D moves the jump without removing it. E showed no benefit in earlier runs.

**C, fixed step rule.** Use the excised formula with step `h/f`. `f` is the smallest power of two with `h/f <= min(τ/5, 1e-3)`. The extent and the `40τ` cut stay as they are. Nodes outside the cut are skipped by index, because their terms are exactly zero.

**F, fixed structure.** Keep the analytic step term. Integrate the smooth remainder on panels that break at `s = ±√γ`, and treat the principal value at `s = ξ` explicitly. Where `γ<=0` there is no edge, and panels break at `s = 0`. The panel layout, order, and principal-value method must be written in the source, with its sha256 recorded, before the first evaluation.

The C rule was chosen with earlier audit errors in view. That is why §4 separates seen samples from new ones.

---

## 4. Target range and samples

**Range:** `7.5e-6 <= τ <= 40`. This covers the 1–80 K ladder for both electron species and for `ion_fe`. No result may be extended outside it.

| Zone | `τ` values | Candidates |
|------|------------|------------|
| Low | `7.5e-6`, `7.5e-5`, `6e-4`, `2e-3`, `5e-3`, `1e-2`, and the largest binary64 value below `0.02` | C, F-low, F-full |
| High | `0.02`, `0.05`, `0.1`, `0.25`, `0.5`, `1`, `2`, `5`, `10`, `40` | F-full only |
| Zero | `0` | All. Must equal current production bit for bit |

| Sample | `q̄` | `ω̄` | Status | Smallest <code>&#124;ξ±²−1&#124;</code> |
|--------|------|------|--------|-----------------------|
| D1 | 0.50 | 0.30 | Seen before | 0.698 |
| D2 | 0.85 | 0.15 | Seen before | 0.737 |
| H1 | 0.30 | 0.10 | New | 0.900 |
| H2 | 1.20 | 0.60 | New | 0.278 |
| H3 | 1.60 | 0.80 | New | 0.103 |
| H4 | 0.10 | 0.00 | New | 0.998 |

- All six clear the `0.05` input window at `γ=1`. This is arithmetic only.
- Each runs at `γ=1` and at fixed-density `γ(τ)`. The input gate runs again for every `γ(τ)`. A blocked row is logged and **not replaced** by another sample.
- Rows with `γ<=0` keep `gamma_nonpositive_audit=1` and stay non-promoting.
- D1 and D2 may be used to find programming errors. **H1–H4 are evaluated once, after the source is frozen.** If the source changes after that, they count as seen and new samples are needed.
- Reduced inputs fix `Re χ`, so no species label is attached to a row.

---

## 5. Acceptance criteria

All must hold at every unblocked row in a candidate's zone. One failure is enough to fail that zone.

| # | Check | Limit | Source |
|---|-------|-------|--------|
| Q1 | Error against the reference, `E_abs` | `<= 1e-6` | v6 `tol_abs` |
| Q2 | Thermal-shift error | `<= 0.1` relative **and** `<= 1e-5` absolute | v6 `tol_th` |
| Q3 | Reference self-convergence | `<= 1e-6` | v6 `tol_ref` |
| Q4 | Rung agreement at identical settings | `<= 1e-12` for Fp128 against Fp64, `<= 1e-30` for Fp256 against Fp128 | v6 `tol_rung` |
| Q5 | Density residual for `γ(τ)` rows, with `gamma_unity_status` for electron rows | `<= 1e-6` | v6 `tol_n` |
| Q6 | Truncation, by rung | `1e-4` / `1e-6` / `1e-8` | v6 `ε_trunc` |
| Q7 | No fallback, no `PRECISION_HOLD` | None | v6 |
| Q8 | Reference error, relative to the reference thermal shift | `<= 0.01` | **Added here.** Needed because the shift is tiny at low `τ` |
| Q9 | Stability of the candidate | See below | **Added here** |
| Q10 | Independent check | `<= 1e-6` | **Added here** |
| Q11 | Bare `Im χ`, and `Re χ` at `τ=0` | Bitwise equal to current production | **Added here** |
| Q12 | Cost | §6 | **Added here** |

Q5 applies the `gamma_unity_status` rule to every low-zone `γ(τ)` row, since rows carry no species label.

- **Q9 for C:** all seven node shifts at `f`, `2f`, and `4f`. Every shifted row must meet Q1 and Q2, and the v6 trend rules apply.
- **Q9 for F:** halve every panel, and separately raise the order. Each change must stay within `1e-6` and within 10% of the reference thermal shift.
- **Q10:** the reference also breaks panels near the edge, so it is not fully independent of F. Low-zone F rows are therefore also compared with C at step `h/(4f)`. High-zone F rows are compared with the existing `fd_only` audit sum at `h/128`. F may not reuse the reference's code or nodes.
- **If Q3 or Q8 fails, the row is `unresolved`.** It is not a pass and not a candidate failure.

**Continuity at the switch.** For the whole range, the jump between `τ=0.02` and the value just below it must also be `<= 1e-6`. C and F-low cannot meet this, because production at `0.02` is still off by up to about `9e-3` at D1.

**No limit may be changed after output is seen.** A failure is reported as a failure.

---

## 6. Cost limit

**At most 5,140 kernel terms per `Re χ` call,** which is ten times the current 514. A term is one evaluated product of the occupation function and the principal-value kernel, summed over both branches. The factor of ten is a choice made here.

Expected count for C at `γ=1`, from node positions only:

| `τ` | `f` | Terms per call | Same step without skipping |
|-----|-----|----------------|----------------------------|
| `7.5e-6` | 524288 | 1,520 | 268,435,458 |
| `7.5e-5` | 32768 | 948 | 16,777,218 |
| `6e-4` | 4096 | 948 | 2,097,154 |
| `2e-3` | 2048 | 1,580 | 1,048,578 |
| `5e-3` | 512 | 996 | 262,146 |
| `1e-2` | 512 | 2,020 | 262,146 |
| just below `0.02` | 512 | 4,420 | 262,146 |

**This narrows the cost remark in the scope note.** That note counts every node, which gives a factor of about 1000 at `h/1024`. Below the switch most of those terms are exactly zero, so C can stay within the limit if it skips them. The scope note itself is not edited.

Running time is recorded but does not decide the outcome.

---

## 7. Outcomes

| Outcome | Condition |
|---------|-----------|
| `meets_full_criteria` | Every check holds in both zones, with continuity at the switch |
| `meets_low_tau_only` | Every check holds in the low zone only |
| `fails_criteria` | Any check fails, other than Q3 or Q8 |
| `unresolved` | No candidate failure, but at least one row is `unresolved` or missing |

- Blocked rows are listed separately. If all four new samples are blocked at some `τ`, that `τ` is `unresolved`.
- If more than one candidate meets the same criteria, the lower term count is listed first. That is not a selection.
- **No outcome approves a kernel edit.** Adoption needs the §2 ruling and its own directive.

---

## 8. Kept separate: `T_min` and the ion `fd_only` rule

- **No result of this review is a `T_min`,** for electrons or ions. It compares methods at reduced inputs.
- F has no uniform grid, so the v6 `shift_status` check does not apply to it as written. Q9 replaces it **for this review only.** Using F in a later `T_min` audit would need a separate tolerance decision.
- Accurate F-full rows at high `τ` do not make an ion `fd_only` row acceptable. This note sets no `ion_fe` rule and drafts no tolerance.
- `mono_hold=0` and `mono_exception_open` are unchanged.

---

## 9. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 10. Order of the remaining steps

Step numbers follow the scope note §7.2.

| Step | State after this note |
|------|-----------------------|
| 1. Open the review | Opened on paper. The §2 ruling is still pending |
| 2. Acceptance criteria | Fixed here |
| 3. Freeze the old audit grid | **Not started. Needs its own directive.** Must keep the ladder log byte-identical |
| 4. Prototype outside production | Not approved. Follows step 3 |
| 5–7. Kernel edit, new baselines, new audit | Not approved. Step 5 also needs the §2 ruling |

---

## 11. Fact / Inference / Proposal

**Fact.** Card §1 records production `N=128`. This note excludes Option B, limits C and F to audit-only comparison, and fixes the samples, limits, and cost before any evaluation. The term counts are arithmetic. No `Re χ` was computed.

**Inference.** The narrow reading fits the card's `τ→0` state, and the broad reading fits its wording "Production". The text alone does not settle it. F-full is the only listed option that could remove both the low-`τ` error and the jump.

**Proposal.** The user rules on §2. Separately, a directive freezes the old audit grid. The freeze does not depend on the ruling, so it can go first.

---

## 12. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not reopen, edit, or settle the meaning of Stage 0 card §1.
- Does not approve, select, prototype, or implement a quadrature change.
- Does not freeze the audit grid or change any test.
- No `T_min` is established, for any species. Does not lift Q-μ HOLD or the `τ=0.02` jump `HOLD`.
- Does not change a v6 limit, add a tolerance draft, or add an ion `fd_only` rule or AUTH ticket.
- Does not re-score or alter any earlier result.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
