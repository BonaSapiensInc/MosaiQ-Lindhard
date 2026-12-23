# Stage 3 audit closure

**Status:** `Q_MU_STAGE3_CLOSURE_NOTE`. **Protocol Stage 3 is closed as an audit deliverable.** Outcome: `reversal_from_gamma_unity_holding`, non-promoting. Built from existing logs only. No new run. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. No `T_min` is established. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`stage3_closure_criteria_note.md`](stage3_closure_criteria_note.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) §3 · [`stage2_run_note.md`](stage2_run_note.md) §5 · [`v6_ion_run_note.md`](v6_ion_run_note.md) §4<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `0a5e8e5650efa9e43de39ef41b68f694e3e2f3c2`

---

## 1. Result

The ion 1 K → 0 K reversal seen at `γ=1` is absent when density is held fixed. This holds at both samples, in production and in the reference. **The reversal therefore comes from holding `γ=1`.**

Sample A is the default ladder sample, so this reading applies directly to the recorded `mono_hold=0`. That record is not changed.

This note replaces the `not_run` status of Stage 3 in earlier notes. Those notes are left as written.

---

## 2. Full ladder comparison

### 2.1 Sources

| Sample | `q̄` | `ω̄` | `ζ` | Log | sha256, checked against the run note |
|--------|------|------|------|-----|--------------------------------------|
| A | 0.50 | 0.30 | 0.05 | `stage2.log` | `7b3c5d8904c1f160a4dcf56ac8319d52caf670c68ad54f9dd802132e5387541b` |
| B | 0.85 | 0.15 | 0.08 | `v6run.log` | `4bfa7b6dd17139567e13460b0e04b1e6f1c642ff10f642bd5e7fd75e2e239fd8` |

Both logs are outside the repository. All rows are `ion_fe`, `fd_only`, Fp64, production step `h`, unshifted. Values are `Re χ`. The tables were generated from the logs by script. `E_abs` is the gap between production and the reference.

### 2.2 Tables

#### Sample A

**`γ=1`**

| `T` (K) | Production | Reference | `E_abs` | Reference error |
|---------|------------|-----------|---------|-----------------|
| 80 | −3.424592534039 | −3.424592534039 | `2.0e-14` | `1.2e-14` |
| 40 | −2.451199294394 | −2.451199294394 | `4.0e-15` | `1.8e-15` |
| 20 | −1.775556100819 | −1.775556100819 | `2.2e-14` | `4.4e-16` |
| 10 | −1.316329688779 | −1.316329688758 | `2.1e-11` | `2.2e-16` |
| 4 | −0.952451631796 | −0.952451013322 | `6.2e-07` | `3.3e-15` |
| 1 | −0.798470397677 | −0.798412694281 | `5.8e-05` | `1.1e-15` |
| 0 | −0.881404341263 | −0.881404341263 | `0` | see §2.3 |

**Fixed density, `γ(T)`**

| `T` (K) | `γ` | Production | Reference | `E_abs` | Density residual | Reference error |
|---------|-----|------------|-----------|---------|------------------|-----------------|
| 80 | −231.379031 | −0.016630678177 | −0.016630678177 | `2.4e-17` | `2.2e-16` | `3.1e-16` |
| 40 | −94.948890 | −0.033014859329 | −0.033014859329 | `6.9e-18` | `0` | `1.8e-16` |
| 20 | −37.068929 | −0.064965287112 | −0.064965287112 | `4.2e-17` | `0` | `2.2e-16` |
| 10 | −13.281978 | −0.125366301882 | −0.125366301882 | `3.4e-15` | `0` | `1.9e-16` |
| 4 | −2.435979 | −0.278734502773 | −0.278734515376 | `1.3e-08` | `1.1e-16` | `3.3e-16` |
| 1 | 0.745506 | −0.657323602982 | −0.656810607640 | `5.1e-04` | `1.1e-16` | `1.1e-16` |
| 0 | 1 | −0.881404341263 | −0.881404341263 | `0` | n/a | see §2.3 |

#### Sample B

**`γ=1`**

| `T` (K) | Production | Reference | `E_abs` | Reference error |
|---------|------------|-----------|---------|-----------------|
| 80 | −3.429195780039 | −3.429195780039 | `1.3e-14` | `5.8e-15` |
| 40 | −2.457750503813 | −2.457750503813 | `1.8e-15` | `6.2e-15` |
| 20 | −1.784934601681 | −1.784934601681 | `2.0e-14` | `4.4e-16` |
| 10 | −1.329897060911 | −1.329897060887 | `2.4e-11` | `0` |
| 4 | −0.975106750213 | −0.975106032413 | `7.2e-07` | `2.2e-15` |
| 1 | −0.845057065800 | −0.845023677832 | `3.3e-05` | `5.6e-16` |
| 0 | −0.928484903811 | −0.928484903811 | `2.2e-16` | see §2.3 |

**Fixed density, `γ(T)`**

| `T` (K) | `γ` | Production | Reference | `E_abs` | Density residual | Reference error |
|---------|-----|------------|-----------|---------|------------------|-----------------|
| 80 | −231.379031 | −0.016666433190 | −0.016666433190 | `6.6e-17` | `2.2e-16` | `1.7e-17` |
| 40 | −94.948890 | −0.033156470668 | −0.033156470668 | `2.0e-16` | `0` | `2.5e-16` |
| 20 | −37.068929 | −0.065518177105 | −0.065518177105 | `2.5e-16` | `0` | `9.7e-17` |
| 10 | −13.281978 | −0.127449494102 | −0.127449494102 | `4.2e-15` | `0` | `3.1e-16` |
| 4 | −2.435979 | −0.289128140852 | −0.289128155642 | `1.5e-08` | `1.1e-16` | `2.8e-16` |
| 1 | 0.745506 | −0.705295943846 | −0.704719489590 | `5.8e-04` | `1.1e-16` | `1.1e-16` |
| 0 | 1 | −0.928484903811 | −0.928484903811 | `2.2e-16` | n/a | see §2.3 |

### 2.3 The 0 K rows

- **`γ(0)=1` is exact**, so both rules share one 0 K value and there is no density residual.
- Production at 0 K is a closed form and uses no quadrature.
- **The logs hold no separate reference error for 0 K.** They do hold the error of the reference difference between `T` and 0 K, and the error at `T`. Together these bound the 0 K error below `1e-15` at both samples, against `tol_ref = 1e-6`. This bound is arithmetic on logged values.

### 2.4 Direction

| Sample | Rule | Production | Reference |
|--------|------|------------|-----------|
| A | `γ=1` | Reverses. `mono_hold=0` at 0 K | Same |
| A | Fixed density | Monotone. `mono_hold=1` throughout | Same |
| B | `γ=1` | Reverses. `mono_hold=0` at 0 K | Same |
| B | Fixed density | Monotone. `mono_hold=1` throughout | Same |

---

## 3. Criteria check

| # | Criterion | Evidence | Result |
|---|-----------|----------|--------|
| C1 | Two distinct samples | A and B differ in both `q̄` and `ω̄` | **Met** |
| C2 | Monotone at fixed density, production and reference | §2.4 | **Met** |
| C3 | Reversal present at `γ=1` in the same run, production and reference | §2.4 | **Met** |
| C4 | All seven ladder temperatures, with `γ(0)=1` | §2.2 | **Met** |
| C5 | `tol_n` and `tol_ref`, both `1e-6` | Residuals at most `2.3e-16`. Reference errors at most `1.2e-14`. The 0 K reference is covered by the bound in §2.3, not by a logged value | **Met** |
| C6 | Input gate run again for each `γ(T)` | The gate runs before every ladder row in both programs. Neither log has a blocked row | **Met** |
| C7 | `γ≤0` rows tagged and non-promoting | 269 rows in A and 389 in B. All have `gamma_nonpositive_audit=1`, `gamma_nonpositive_non_promoting`, and `allow_promote=0`. None feeds production `G` | **Met** |
| C8 | `mono_hold=0` and `mono_exception_open` unchanged | No record was edited | **Met** |
| C9 | Full tables and residuals in this directory | §2.2 | **Met by this note** |

---

## 4. Protocol outcome

| Field | Value |
|-------|-------|
| Stage 3 | `closed_audit_only` |
| Outcome | `reversal_from_gamma_unity_holding` |
| Protocol §3 row | "Reversal absent at fixed density" |
| Promotion | None. `allow_promote=0` |
| `γ≤0` rows | `gamma_nonpositive_audit=1` kept |
| `mono_hold=0` / `mono_exception_open` | Unchanged / open |
| `T_min`, all three species | **`"not_established"`** |

---

## 5. What this closure does not do

- **Does not lift Q-μ `HOLD`.** That needs its own explicit declaration.
- **Does not establish `T_min` for any species.** This applies especially to `ion_fe`, whose nonzero ladder rows are all `fd_only`.
- **Does not close the `τ=0.02` jump.** That is Stage 4, and the jump stays on `HOLD`.
- **Makes no claim about interacting systems.** The reading covers an ideal gas at these two samples only.
- Does not turn `mono_hold=0` into a pass or close `mono_exception_open`.

---

## 6. Limits of the evidence

- **The criteria were written after both results were seen.** This is a consistency check, not an independent prediction.
- **Both samples share the same `γ(T)`.** For ions `τ` depends only on temperature, so sample B does not test the density solver again. Only the response at a different `q̄` and `ω̄` is new.
- Both samples use the same kernel, reference, and audit code. The ladder comparison code is identical in both runs.
- The ladder rows were run at one step, one precision, and no grid shift.
- **At 1 K production fails `tol_abs` in all four sequences.** At fixed density the error is `5.1e-04` at A and `5.8e-04` at B. The change from 1 K to 0 K is `2.2e-01`, so the direction does not depend on that error. Closure is about direction, not accuracy.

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

**Fact.** Both logs match the sha256 values in their run notes. All nine criteria are met, and Stage 3 is closed as an audit deliverable with outcome `reversal_from_gamma_unity_holding`. The label `closed_audit_only` in §4 is a name chosen here. Nothing was re-run or re-scored.

**Inference.** The reversal is a result of the `γ=1` rule and not a quadrature error, because the independent reference shows it too. It probably appears at other ideal-gas samples, but only two were tested.

**Proposal.** Stage 4, the `τ=0.02` jump, is the next open stage. It needs its own directive, with the temperatures, steps, and precision levels fixed before the run.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not run a sweep, re-score a run, or change a recorded result or disposition.
- No `T_min` is established, for any species.
- Does not execute or close Stage 4 or Stage 5.
- Does not lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
