# Diagnostic row gates: v4 baseline and Stage 1 shift status

**Status:** `Q_MU_ROW_GATE_FIELDS_NOTE`. Records audit-only fields for v4 §3 and plan §4.4. **All `T_min` sweeps remain unexecuted.** `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains HOLD. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`tolerance_draft_v4.md`](tolerance_draft_v4.md) · [`sinc_quadrature_fp_plan.md`](sinc_quadrature_fp_plan.md)<br>
**Track:** `Q-μ`<br>
**Run date:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `607f54301be36ad34b97899c791b72ae9e62b29f`. Tests used that tree plus the source changes recorded with this note.

---

## 1. What was added

All fields go into `lindhard.phase1.kk_quadrature_diag.v1`. Existing fields are unchanged.

| Field | Behavior |
|-------|----------|
| `species` | Label set by the caller. It is not checked against `τ` |
| `density_residual_unity`, `gamma_unity_status` | v4 §3, including the quadrature-error margins and the `64·2^-52` floor. A failing row gets `row_disposition=gamma_unity_excluded` |
| `residual_nodes_near_edge` | Smaller of the two per-edge counts inside `4τ`. Each edge is also logged. `"n/a"` on `fd_only` rows, at `τ=0`, and for `γ ≤ 0` |
| `shift_status` | Plan §4.4.3, evaluated over the seven shifts at one step. Logged with the shift kind, thermal shift, deviation, and spread |

This supersedes the "not coded yet" statement in v4 §4. The v4 file is locked and was not edited.

Choices made here, because the plan and v4 leave them open:

- A `fixed_density` row without `species` is `unresolved`, so it cannot pass by omission.
- The reference can decide `tol_th` only if its error is at most a tenth of the limit. That error is never taken below `1.4e-14`.
- A row that fails the density gate makes its whole shift set `unresolved`.

---

## 2. Tests

Build directories and the source copy were outside the repository.

| Command | Exit | Result |
|---------|------|--------|
| `ctest --test-dir <build>`, `BUILD_PHASE1=OFF` | `0` | 25/25 |
| `ctest --test-dir <build>`, `BUILD_PHASE1=ON` | `0` | 36/36, including the new `Phase1KkRowGates` |
| `test_phase1_kk_precision_ladder` | `0` | Log identical to the run before this change |

---

## 3. Point checks

All samples are off the temperature ladder. They test the fields and are not a sweep.

**`γ=1` baseline.** At `τ=6e-4` the solved electron row is `distinct`. The same row with `γ` reset to 1 still has `within_tol_n=1`, but is `not_distinct` and excluded.

**Shift status.** Excised path at `τ=0.01`, `γ=1`. The reference thermal shift is `6.08e-05`:

| Step | `residual_nodes_near_edge` | Spread | Worst deviation | `shift_status` |
|------|----------------------------|--------|-----------------|----------------|
| `h` | 0 | `5.7e-03` | `5.6e-03` | `layer_missed` |
| `h/8` | 0 | `5.1e-04` | `4.7e-04` | `layer_missed` |
| `h/16` | 1 | `1.9e-04` | `1.5e-04` | `alignment_sensitive` |
| `h/32` | 3 | `5.1e-05` | `5.4e-05` | `alignment_sensitive` |
| `h/64` | 6 | `3.4e-05` | `2.5e-05` | `alignment_sensitive` |
| `h/128` | 12 | `7.6e-06` | `5.4e-06` | `alignment_sensitive` |
| `h/256` | 24 | `2.2e-06` | `2.1e-06` | `shift_stable` |

At `h/256` the aligned row has `E_abs=2.1e-06`, above `tol_abs`. A `shift_stable` row can still fail v4.

---

## 4. Open points

- **`fd_only` rows cannot satisfy the Stage 1 exit condition.** Their `shift_status` is `"n/a"` as directed, but the protocol requires `shift_stable`. Every nonzero ion ladder row is `fd_only`. The spread and deviation are logged, but the rule for judging them is not settled.
- **The planned electron grids may be too coarse below about 80 K.** See §6.
- Still missing: a reference precise enough for electron shifts near 1 K, and the run HEAD in the ladder log.

---

## 5. Guards

| Item | Value |
|------|-------|
| Branch / base anchor | `feat/lindhard-phase1-port` / `main` @ `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh HEAD / dirty porcelain | `3a81a913586009afe04276df4ea035ec97e53f46` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Masses | Production `1836.15267343`, separate from Fe `55.845 × 1836.15267343` |
| `direct_cmake_header_linking` / `keldysh_src_injection` / `dual_res_equivalence_claim` | `forbidden` / `forbidden` / `forbidden` |

---

## 6. Fact / Inference / Proposal

**Fact.** Rows now carry the v4 baseline test and the Stage 1 shift status. An electron row that kept `γ=1` is excluded. Both suites pass, and the ladder log is unchanged.

**Inference.** Resolution depends on the step relative to `τ`. If the `τ=0.01` result scales that way, `h/4096`, the finest planned electron step, is `shift_stable` only for `τ` above about `6e-4`, near 80 K. At 1 K the same resolution would need a step near `h/340000`. This was not run.

**Proposal.** Before Stage 1, decide how `fd_only` rows are judged and whether the electron part of the plan should stop near 80 K or use nodes concentrated at the Fermi edge.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- No `T_min` is established. All three species stay `"not_established"`.
- `distinct` and `shift_stable` are audit labels. They do not promote a row.
- Does not execute any stage, lift Q-μ HOLD, or resolve the `mono_hold=0` exception.
- Does not close Q-N1, Q-WT1, or Q-EP1, or AUTH-K4, AUTH-K5, or AUTH-K7. Does not lift AUTH-K3 or T3.
- Does not change any tolerance or the production kernel, or promote binary128 / binary256.
- Does not read Dual-Res as a physics payload or write to Keldysh.
- Does not edit `open_questions.md` or `governance_lock.md`.
- Does not push this branch.
