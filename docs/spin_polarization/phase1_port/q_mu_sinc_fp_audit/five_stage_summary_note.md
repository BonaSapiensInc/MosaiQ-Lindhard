# Five-stage Q-μ audit summary

**Status:** `Q_MU_FIVE_STAGE_SUMMARY_NOTE`. Summarizes protocol Stages 1–5 from the committed notes. **`T_min` is `"not_established"` for all three species, and Q-μ remains on `HOLD`.** No new run and no re-scoring. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`five_stage_t_min_protocol.md`](five_stage_t_min_protocol.md) · [`tolerance_draft_v6.md`](tolerance_draft_v6.md) · the run and closure notes linked in §2<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `8a5bbd1a3da8ad42d63bea872a1cf72f7bd98d48`

---

## 1. Result

- **All five stages have a recorded result, but none gives a temperature floor.**
- **Electrons** fail `tol_th` at the production step at every temperature tested, from 80 K to 2450 K.
- **Ions** have only `fd_only` rows at the nonzero temperatures tested for a floor. The rules do not accept these as a basis for `T_min`. Accuracy also fails at low temperature.
- **The two earlier anomalies now have an explanation, but neither is lifted.** The ion reversal comes from holding `γ=1`. The `τ=0.02` jump is discretization error.
- **Rounding is not what blocks a floor**, although one ion row still fails `tol_rung` (§4).

If this summary differs from a linked note, the linked note governs.

---

## 2. Stages

| Stage | Question | Recorded result | Judged under | Note |
|-------|----------|-----------------|--------------|------|
| 1 | Which grid control limits the electron thermal term? | Step and node position, at 80 K. Electrons are `layer_missed` at `h` and `shift_stable` at `h/4096`. Ions cannot meet the exit condition | v4 | [run](stage1_run_note.md) |
| 2 | What is `T_min` for each species? | `"not_established"` for all three | v5 | [run](stage2_run_note.md) |
| 3 | Is the ion 1 K → 0 K reversal caused by holding `γ=1`? | Yes: `reversal_from_gamma_unity_holding`. Closed as an audit deliverable from existing logs, non-promoting | Criteria C1–C9 | [criteria](stage3_closure_criteria_note.md), [closure](stage3_closure_note.md) |
| 4, first run | What causes the `τ=0.02` jump? | `unresolved`. One of two samples missed the `1e-6` limit at `h/256`, with `2.1e-06` | Checks K1–K4 | [run](stage4_run_note.md) |
| 4, re-check | Same, down to `h/1024` with a third sample | `discretization` at all three samples | Same limits | [re-check](stage4_recheck_note.md) |
| 5 | Do the three rungs agree? | `consistent` for all three species on its matrix. No row held. No floor | v6 | [run](stage5_run_note.md) |

The first Stage 4 result stays `unresolved`. The re-check is a separate result and does not replace it.

Three runs outside the stages also count as evidence:

| Run | Result | Judged under | Note |
|-----|--------|--------------|------|
| New sample, all species | Electron trend gate passes. Electron `tol_th` still fails | v5 | [run](v5_trend_gate_run_note.md) |
| Electrons, 500–2400 K | Nodes survive at `h` at the higher temperatures, but `tol_th` still fails | v5 | [probe](high_t_electron_probe_note.md) |
| Ions, new sample | Every trend sequence passes. One `tol_rung` failure | v6 | [run](v6_ion_run_note.md) |

---

## 3. Disposition by species

| Species | What blocks a floor | `T_min` |
|---------|---------------------|---------|
| `electron_majority` | Relative `tol_th` at every tested temperature | **`"not_established"`** |
| `electron_minority` | Relative `tol_th` at every tested temperature | **`"not_established"`** |
| `ion_fe` | Every nonzero row tested for a floor is `fd_only`. Accuracy fails at low temperature, and `mono_hold=0` at `γ=1` | **`"not_established"`** |

`"not_established"` means that no temperature passed. It does not mean 0 K, and it does not show that no floor exists.

---

## 4. Failures that remain

None of these is re-scored or withdrawn here.

| Item | Recorded values | Source |
|------|-----------------|--------|
| Electron `tol_th` at `h` | `E_th` is about 1.0 at `γ=1` and 0.54–0.57 at fixed density, against a limit of 0.1 | Every electron run |
| Ion `fd_only` | `shift_status="n/a"`, so these rows cannot support `T_min`, even where the numerical gates pass | Every ion floor run |
| Ion accuracy at `h` | `tol_abs` fails at 1 K (Stage 1), 1 K and 0.1 K (Stage 5), 2 K (v5 run), 3 K and below at `γ=1` and 1 K and below at fixed density (Stage 2), and 1.5 K and below (v6 run) | As listed |
| Ion `mono_hold=0` at `γ=1` | Present in production in every ion run, and in the reference in Stages 2, 3, and 5 and the v6 run. `mono_exception_open` stays open | As listed |
| Ion `mono_hold=0` at fixed density | Production only, between 0.1 K and 0 K. The reference is monotone. The 0.1 K row fails `tol_abs` | Stage 5 |
| Ion `tol_rung` | One row at 70 K, `γ=1`, step `h/2`, shift `0.375`: `3.3e-12` against `1e-12` | v6 run |
| Ion trend gate | Not passed at some temperatures from 6 K to 100 K. The set varies with run, rung, and `γ` rule | Stages 1, 2, and 5, v5 run |
| Ion truncation | `1.49e-08` with `L/2` at 100 K on Fp256, against `1e-8` | v5 run |
| Electron trend gate | Fails at 80 K under v4. Passes in every later run, under the v5 origin rule | Stage 1 |
| `τ=0.02` jump in production | `-8.5e-03`, `-1.0e-02`, and `+3.2e-03` at the three samples. **On `HOLD`** | Stage 4 |

The fixed-density `mono_hold=0` in Stage 5 does not change the Stage 3 outcome. Stage 3 covers the ladder temperatures, which stop at 1 K before 0 K, at two other samples.

---

## 5. What was not tested

- Electrons below 80 K, and electron floors above the `τ=0.02` switch.
- The Stage 4 jump at fixed density.
- A production step other than `h`. Refined steps were run for the audit only.
- Interacting systems. Every row is an ideal-gas sample.
- Independence of the code. All runs share one kernel, one reference, and one set of audit code. The reference avoids the production quadrature grid, but it uses the same ideal-gas formula.

---

## 6. State after the five stages

| Item | State |
|------|-------|
| Q-μ | **`HOLD`**. Completing the stages does not lift it (protocol §6) |
| `τ=0.02` switch and jump | Not moved / `HOLD` |
| `mono_hold=0` / `mono_exception_open` | Unchanged / open |
| Q-N1, Q-WT1, Q-EP1 | `OPEN` |
| AUTH-K4, AUTH-K5, AUTH-K7 | `OPEN` |
| Tolerances | v6, unchanged |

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

**Fact.** Stages 1, 2, 4, and 5 were run, and Stage 3 was closed from existing logs. No species has a temperature that passes every required gate. The failures in §4 stand as recorded.

**Inference.** For electrons the limiting item is the production step: refined steps recover the thermal shift, and higher precision does not. For ions there are two separate obstacles. One is low-temperature accuracy at the production step. The other is a rule, because `fd_only` rows have no accepted accuracy criterion. More runs with the same step and rules would probably not produce a floor.

**Proposal.** Under a separate directive, write a scope note for reviewing the production quadrature, before any code change. It should state which values would change and which recorded logs would no longer reproduce. Whether to define an ion `fd_only` accuracy criterion is a second, independent decision that needs a new tolerance draft. Neither follows automatically from this note.

---

## 9. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established, for any species.
- Does not lift Q-μ HOLD, accept the `τ=0.02` jump, or move the switch.
- Explaining an anomaly does not resolve its `HOLD` or exception record.
- Does not run, re-score, or alter any earlier result.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
