# Stage 3 audit closure criteria

**Status:** `Q_MU_STAGE3_CLOSURE_CRITERIA_NOTE`. Defines when protocol Stage 3 may be closed as an audit deliverable. **It does not close Stage 3, which stays `not_run`.** Nothing was computed for this note. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) §3 · [`stage2_run_note.md`](stage2_run_note.md) §5 · [`v6_ion_run_note.md`](v6_ion_run_note.md) §4 · [`tolerance_draft_v6.md`](tolerance_draft_v6.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `587d2d4a9e61c4756f42a43da13513544773f498`

---

## 1. Scope

Stage 3 asks one question: does the ion 1 K → 0 K reversal seen at `γ=1` survive when density is held fixed instead?

These criteria cover that question only. They are about the **direction** of `Re χ` with temperature, not its accuracy.

---

## 2. Closure criteria

All of these must hold:

| # | Criterion | Source |
|---|-----------|--------|
| C1 | At least two distinct ideal-gas samples. Distinct means a different `q̄` or `ω̄` | Directive |
| C2 | At each sample, `Re χ` at fixed density `γ(T)` is monotone from the warmest ladder temperature down to 0 K, in production **and** in the reference | Directive |
| C3 | At each sample, the `γ=1` sequence is shown beside it from the same run. The reversal must be present there, in production and in the reference | Protocol §3 |
| C4 | Every ladder temperature is covered: 80, 40, 20, 10, 4, 1, and 0 K. The 0 K row uses `γ(0)=1` | Protocol §3 |
| C5 | Every `γ(T)` solution meets `tol_n`, and its residual is recorded. The reference meets `tol_ref` | Protocol §3, v6 §2 |
| C6 | The input gate is run again for each `γ(T)`. A blocked row stays blocked, and that sample then does not count toward C1 | Protocol §3 |
| C7 | Every row with `γ≤0` carries `gamma_nonpositive_audit=1` and a non-promoting disposition, and never feeds production `G` | Directive |
| C8 | The `mono_hold=0` and `mono_exception_open` records are not changed | Directive |
| C9 | A note in this directory holds the full side-by-side table and the density residuals for each sample | Protocol §3 |

**If a criterion fails, Stage 3 stays open.** In particular:

- Production and reference disagree on direction: this is a quadrature failure, and no reading is allowed.
- The reversal is present at fixed density, or the samples disagree: the result is recorded. These criteria do not cover that case, so closing would need a new directive.

**Not required for closure:**

- `tol_abs`, `tol_th`, the trend gate, or a v6 label. Failures of these are still reported.
- Electron rows, because the question is about ions. If electron `fixed_density` rows are used, they must also pass `gamma_unity_status` in v4 §3.

---

## 3. How closure is declared

Meeting the criteria does not close the stage by itself. A separate directive must:

1. Check C1–C9 one by one against recorded results.
2. Record one of the three outcomes in the protocol §3 table.
3. State the limits in §4 again.

No existing run may be re-scored to meet a criterion.

---

## 4. What closure would not do

Closing Stage 3 as an audit deliverable:

- **Does not lift Q-μ `HOLD`.** That needs its own explicit declaration.
- **Does not establish `T_min` for any species.** All three stay `"not_established"`. This applies especially to `ion_fe`, whose nonzero ladder rows are all `fd_only`.
- **Does not close the `τ=0.02` jump.** That is Stage 4, and the jump stays on `HOLD`.
- **Makes no claim about interacting systems.** The reading covers an ideal gas at the tested samples only.
- Does not turn `mono_hold=0` into a pass or close `mono_exception_open`.

---

## 5. Evidence on record

This table shows where the evidence stands. **It is not a closure decision.** The two samples are `q̄=0.50`, `ω̄=0.30` ([Stage 2](stage2_run_note.md)) and `q̄=0.85`, `ω̄=0.15` ([v6 ion run](v6_ion_run_note.md)).

| # | On record | Gap |
|---|-----------|-----|
| C1 | Two samples | None seen |
| C2 | Monotone at both samples, in production and the reference | None seen |
| C3 | Reversal at `γ=1` at both samples, in production and the reference | None seen |
| C4 | Both run logs cover all seven temperatures, at step `h`, unshifted, on Fp64 and the reference | None seen |
| C5 | In both logs, every ladder residual is at most `2.3e-16` and every reference error at most `1.2e-14` | None seen |
| C6 | No row was blocked in either run | None seen |
| C7 | All `γ≤0` rows in both logs are tagged and non-promoting | None seen |
| C8 | Records unchanged | None seen |
| C9 | The notes tabulate the coldest rows only | **Open.** The full tables and residuals exist only in logs outside the repository |

---

## 6. Limits of the evidence

- **The criteria were written after both results were seen.** Meeting them is a consistency check, not an independent prediction.
- **The two samples share the same `γ(T)`.** For ions `τ` depends only on temperature, so changing `q̄`, `ω̄`, or `ζ` does not test the density solver again. Only the response at a different `q̄` and `ω̄` is new.
- Both samples use the same kernel, reference, and audit code.
- At 1 K and fixed density the production error is `5.1e-04` at the first sample and `5.8e-04` at the second. Both fail `tol_abs`. The changes from 1 K to 0 K are `2.2e-01`, so the direction does not depend on that error.

---

## 7. Guards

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

## 8. Fact / Inference / Proposal

**Fact.** This note sets nine closure criteria. C1, C2, C7, and C8 come from the directive. The others restate protocol §3 and v6 limits. These are choices made here: what counts as a distinct sample, that electron rows are not required, and that the full tables must be in this directory. Stage 3 stays `not_run`.

**Inference.** The recorded results appear to meet every criterion except C9. That gap is in the record, not in the runs, so it can probably be closed from the existing logs without a new run.

**Proposal.** Under a separate directive, write a closure note that tabulates both samples at all seven ladder temperatures from the existing logs, with residuals, checks C1–C9, and records the protocol outcome. A third sample would add little for the density solver, for the reason in §6.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not close or execute Stage 3, or any other stage.
- Does not run a sweep, re-score a run, or change a recorded result or disposition.
- No `T_min` is established, for any species.
- Does not lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
