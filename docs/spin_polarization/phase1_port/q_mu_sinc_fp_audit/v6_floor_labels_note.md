# v6 ion floor labels: `floor_diagnostic`

**Status:** `Q_MU_V6_FLOOR_LABELS_NOTE`. Records audit-only code for v6 §3, for future runs only. **No `T_min` sweep was run, and no earlier run was re-scored or labeled.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`tolerance_draft_v6.md`](tolerance_draft_v6.md) §3–§4 · [`trend_gate_fields_note.md`](trend_gate_fields_note.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `c986f0e2b7b3e89f2b9466ebf82bae9b622cf2b2`. Tests used that tree plus the source changes recorded with this note.

---

## 1. What was added

The code is in new files, `KkFloorDiagnostic.hpp` and `KkFloorDiagnostic.cpp`. No existing source or header was edited. Two CMake lists register the new files.

| Function | Purpose |
|----------|---------|
| `make_kk_floor_step` | Evaluates one ion `fd_only` grid, its next higher rung, and the five truncation controls |
| `kk_reference_thermal_shift` | Reference `Re χ(T) − Re χ(0)`. For `fixed_density` samples the 0 K baseline is `γ=1` |
| `evaluate_kk_floor_diagnostic` | Computes the levels and the label for one sequence |
| `format_kk_floor_diagnostic` | Writes a separate log line, schema `lindhard.phase1.kk_floor_diagnostic.v1` |

| Logged field | Meaning |
|--------------|---------|
| `r`, `t` per grid | `r(N)` and `t(N)` of v6 §3.2. `"n/a"` if unavailable. `r` is always `"n/a"` on Fp256 |
| `eps_trunc`, `tightening_controls` per grid | Largest change of any supplied control, and whether both `L/2` and `20τ` were supplied |
| `R`, `T_tr` per change | Plain sums over the two grids, with no margin factor |
| `trend_change`, `trend_floor` per change | Same values as the v3 trend rule |
| `rounding_candidates`, `truncation_candidates` | Length of the run of changes, ending at the finest grid, at or below the level |
| `rounding_withheld`, `truncation_withheld` | Every failed condition of v6 §3.3 |
| `floor_diagnostic` | `n/a`, `rounding_floor_limited`, `truncation_floor_limited`, `not_measured`, or `none` |

This closes the code gap in v6 §4 **for future runs only**. The v6 file is locked and was not edited, so its "not coded" text is out of date.

---

## 2. The label changes no gate

- The function returns its own record. It takes its rows as read-only input and is not called by any gate.
- `kk_trend_passes`, `evaluate_kk_trend_gate`, `shift_status`, and the ladder runner are unchanged. A sequence can be labeled and still be `trend_not_passed`.
- Every line carries `changes_trend_gate=0`, `changes_shift_status=0`, `changes_mono_hold=0`, `t_min="not_established"`, and `allow_promote=0` as fixed text.

---

## 3. Choices made here

- **`not_measured`** is used when no label applies and any grid lacks a level. An unlabeled Fp256 sequence is therefore always `not_measured`, never `none`.
- **`t(N)`** needs all three of `2L`, `80τ`, and no cut.
- **`ε_trunc`** is judged on every control supplied, on each grid used. `L/2` and `20τ` may be missing, because v6 §4 does not require them at every step. The log shows when they are.
- **Held rows:** a held base row, higher-rung row, or control on any grid withholds both labels.
- **Withheld conditions** are logged only when a label had at least two candidate changes. A sequence that is too short or has a held row is always logged.
- **Mismatched input** is refused: mixed samples, a wrong control, a skipped rung, or any higher rung on Fp256.

---

## 4. Tests

Build directories and the source copy were outside the repository.

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 38/38, including the new `Phase1KkFloorDiagnostic` |
| `test_phase1_kk_precision_ladder` | `0` | Log byte-identical to the earlier one, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |

`Phase1KkFloorDiagnostic` uses mostly hand-built sequences:

| Rule | Cases |
|------|-------|
| `rounding_floor_limited` | Fp64 and Fp128. The labeled Fp64 sequence still fails `kk_trend_passes`. One candidate is not enough, and no margin factor is applied |
| `truncation_floor_limited` | Fp128 and Fp256. Rounding is decided first when both levels cover the changes |
| Fp256 | `r(N)` is absent. An unlabeled sequence is `not_measured` |
| `not_measured` | Each relaxing control missing on the refined grids, and a missing higher rung |
| Tightening controls | A large `L/2` effect counts toward `ε_trunc` but not `t(N)` |
| Withheld | Each condition of v6 §3.3, including `tol_rung` and `ε_trunc` failures |
| Scope | Electron and excised sequences are `n/a` |
| Log line | Fixed non-promoting fields, and no pass wording |

One off-ladder sample was computed to test the fields. It is not a sweep and not evidence for any temperature: `q̄=0.70`, `ω̄=0.45`, `γ=1`, `τ=12`, steps `h/1, 2, 4`.

| Rung | `floor_diagnostic` | Last change | `R` | `T_tr` |
|------|--------------------|-------------|-----|--------|
| Fp64 | `rounding_floor_limited` | `2.7e-15` | `2.7e-15` | `0` |
| Fp128 | `none` | `3.5e-30` | `5.2e-36` | `7.6e-36` |
| Fp256 | `not_measured` | `3.5e-30` | `"n/a"` | `2.2e-74` |

---

## 5. Limits found while coding

**The two cut controls do nothing on `fd_only` rows.** That path has no residual cut, so `80τ` and no cut return exactly the base value. On these rows `t(N)` is the `2L` effect alone. Both controls are still required, as v6 §3.2 says. For the same reason, `20τ` adds nothing to `ε_trunc`.

**The rounding label is weak evidence.** The change on one rung can exceed the change on the next rung by at most `R`. Once the higher rung has converged, the lower rung's changes fall within `R` almost automatically. The label then means that the higher rung does not show the change. It does not give an independent cause.

**`R` is compared after rounding to binary64.** When a change equals `R` almost exactly, as in the Fp64 row above, the last digit can decide the label. No margin was added, because v6 rules it out.

---

## 6. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain, re-observed | `64e6aedae2cb710d14fc24911a86193d3ffbc4c3` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 7. Fact / Inference / Proposal

**Fact.** The v6 §3 labels are coded and tested as audit-only functions. Both suites pass, and the ladder log is unchanged. No ladder temperature was evaluated with the new code.

**Inference.** A run that uses the labels needs up to seven rows per ion grid instead of one, with one of them on a higher rung. The Fp64 rounding label will probably be common, for the reason in §5, so it should not be read as a finding by itself.

**Proposal.** Use a new sample and a fixed step list for the first run under v6, with its own directive. If the cut controls or the rounding definition should change, that needs a new tolerance draft before the run.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established. All three species stay `"not_established"`.
- Does not re-score or label any earlier run.
- A label is not an accuracy or convergence result, and does not excuse a failed gate.
- Does not execute or close any stage. Stages 3–5 stay `not_run`.
- Does not lift Q-μ HOLD, resolve the `mono_hold=0` exception, or accept the `τ=0.02` jump.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
