# v5 trend gate: origin, `pre_resolution`, and `unresolved_at_floor`

**Status:** `Q_MU_TREND_GATE_FIELDS_NOTE`. Records audit-only code for v5 §3 and §4, for future runs only. **No `T_min` sweep was run, and no earlier run was re-scored.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`tolerance_draft_v5.md`](tolerance_draft_v5.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md) · [`row_gate_fields_note.md`](row_gate_fields_note.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `cde881a946cff06f9d7bdbd87729329b974c64ed`. Tests used that tree plus the source changes recorded with this note.

---

## 1. What was added

`evaluate_kk_trend_gate` takes one full shift set per step, coarsest first, and judges the trend at one fixed shift. `format_kk_trend_gate` writes the result as its own log line, schema `lindhard.phase1.kk_trend_gate.v1`.

| Field | Behavior |
|-------|----------|
| `trend_origin` | Index of the first judged step. For excised electron rows, the coarsest step with a positive near-edge count at every shift and `shift_status` of `alignment_sensitive`, `stable_but_wrong`, or `shift_stable`. `"n/a"` if none qualifies. `0` for all other rows |
| `trend_status` of each change | `pre_resolution` up to and including the change that arrives at the origin. After it, the v3 §3 status, judged as a new sequence |
| `unresolved_at_floor` | `1` if the first judged change is at or below the rung floor. It stays `1` even when the gate passes |
| `floor_conditions_met` | `1` only if every judged change is at the floor and all of v5 §4.2 holds |
| `trend_gate` | `passes`, or the first reason it does not pass |

This closes the code gap in v5 §6 **for future runs only**. The v5 file is locked and was not edited, so its "not coded yet" text is out of date.

`evaluate_kk_trend`, `kk_trend_passes`, and the diagnostic row schema are unchanged and still follow v3. The secondary `fd_only` labels were not added to the code and remain diagnostic only.

---

## 2. Choices made here

- The function needs a full shift set at every step for every species, including ions. For ions v5 does not ask for this, but §4.2 needs the thermal shift at every grid.
- A sequence without `species`, or with mixed samples, rungs, extents, or cuts, is refused.
- A row counts as held if it also fails the density gate.
- A held row before the origin does not fail the gate, because it is not judged.
- In §4.2, "small enough to decide `tol_th`" uses the same test as `shift_status`: at most a tenth of the limit, and never taken below `1.4e-14`.
- The v3 §3.3 condition that the floor be below `0.1` times the reference shift is now checked for a `floor_reached` end. `kk_trend_passes` does not check it.

---

## 3. Tests

Build directories and the source copy were outside the repository.

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 37/37, including the new `Phase1KkTrendGate` |
| `test_phase1_kk_precision_ladder` | `0` | Log byte-identical to the earlier one, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

`Phase1KkTrendGate` uses mostly hand-built sequences:

| Rule | Cases |
|------|-------|
| Origin | Each qualifying status, `unresolved`, `layer_missed`, zero count, no origin, fewer than three grids, layer lost after the origin |
| `pre_resolution` | Rising changes before the origin are logged and not judged. v3 still fails the same values |
| `failed` | Permanent after the origin, even when later changes decrease |
| §4.2 | Each condition broken in turn blocks the gate. A later change above the floor returns the sequence to v3 |

Computed rows were checked at two off-ladder points. They test the fields and are not a sweep:

| Sample | Rung | Steps | Origin | `trend_gate` |
|--------|------|-------|--------|--------------|
| Electron, `τ=0.01` | Fp64 | `h/1, 8, 16, 64, 256` | `h/16` | `passes` |
| Electron, `τ=0.01` | Fp128 | `h/1, 8, 16` | `h/16` | `too_few_grids` |
| Ion `fd_only`, `τ=12` | Fp64 | `h/1, 2, 4` | `h` | `passes`, with `unresolved_at_floor=1` |

---

## 4. What the gate does not decide

- `trend_gate=passes` settles the trend only. The production row must still meet `tol_abs`, both parts of `tol_th`, and every other v5 limit.
- For ions it does not replace `shift_status="n/a"`, lift `mono_hold=0`, or bypass the `τ=0.02` jump `HOLD`. Under v5 §5 no `fd_only` row can support `T_min`.
- Every line carries `t_min="not_established"` and `allow_promote=0` as fixed text. The function never sets a floor.

---

## 5. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain | `63a38b5153e35f3055fe4bd7c3f133009f0f579f` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 6. Fact / Inference / Proposal

**Fact.** The v5 §3 and §4 rules are coded and tested as audit-only functions. Both suites pass, and the ladder log is unchanged. No ladder temperature was evaluated with the new gate.

**Inference.** A future electron run costs more than Stage 1 did, because it needs all seven shifts at every step rather than only at the coarsest and finest.

**Proposal.** Any run under v5 needs its own directive. It should fix the step list in advance and should not repeat the Stage 1 sample as if it were an independent test of these rules.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established. All three species stay `"not_established"`.
- Does not re-score Stage 1 or any earlier run.
- Does not execute any stage, lift Q-μ HOLD, or resolve the `mono_hold=0` exception.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
