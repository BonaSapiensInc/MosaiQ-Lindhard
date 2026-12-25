# Ladder log out-of-repository erratum

**Status:** `Q_MU_LADDER_LOG_OUT_OF_REPO_ERRATUM_NOTE`. **Documentation only.** Corrects prior absence statements about the legacy ladder log. No code, test, data, figure, quadrature, or tolerance draft is changed. Prior notes stay unedited. History is preserved; this note does not amend any earlier commit. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`internal_123_audit_and_20_gates_note.md`](internal_123_audit_and_20_gates_note.md) · [`f_full_474_axis_decomposition_note.md`](f_full_474_axis_decomposition_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-25<br>
**Baseline HEAD (parent / pre-commit):** `6ed9b9f0a7a75189fd63c1695e57309a60082db7`

---

## 1. Result

- **The named erratum target does contain an absence statement.** At commit `cf515bc95aff0d052f9b02a1778b1e6576600d4c`, [`internal_123_audit_and_20_gates_note.md`](internal_123_audit_and_20_gates_note.md) §5 records: `Log file not present for a fresh hash.`
- **A later committed note also states absence.** At commit `6ed9b9f0a7a75189fd63c1695e57309a60082db7`, [`f_full_474_axis_decomposition_note.md`](f_full_474_axis_decomposition_note.md) §8 records: `File absent.`
- **Correction.** A subsequent read-only check outside the repository confirmed the legacy ladder log exists and matches locked sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. The log was not rewritten.
- **This note does not set `T_min`, lift Q-μ HOLD, or adopt the ion `fd_only` draft.** Spin-RG integration remains NO-GO.

---

## 2. Erratum target and verified absence statements

The named target is the prior statement in [`internal_123_audit_and_20_gates_note.md`](internal_123_audit_and_20_gates_note.md) at commit `cf515bc95aff0d052f9b02a1778b1e6576600d4c` that the legacy ladder log was absent. Both prior notes were read and left unedited.

| Note | Commit | Sentence verified |
|------|--------|-------------------|
| [`internal_123_audit_and_20_gates_note.md`](internal_123_audit_and_20_gates_note.md) §5 | `cf515bc95aff0d052f9b02a1778b1e6576600d4c` | `Log file not present for a fresh hash.` |
| [`f_full_474_axis_decomposition_note.md`](f_full_474_axis_decomposition_note.md) §8 | `6ed9b9f0a7a75189fd63c1695e57309a60082db7` | `File absent.` |

The named note does contain an absence statement. The later axis-decomposition note contains a second absence statement. Neither file is edited here.

---

## 3. Correction

A subsequent read-only check found the legacy ladder log outside the repository. Its sha256 is `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`, matching the lock. The log was not rewritten. No absolute machine path is recorded here. This erratum does not rerun the ladder test.

---

## 4. Scope and governance

| Item | Value |
|------|-------|
| History | Preserved. No amend |
| Prior notes | Unedited |
| Keldysh | Read-only tracking excluded / deferred. No live SHA recorded here |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `allow_promote` | `0` |
| `physics_sc_claimed` | `false` |
| Spin-RG integration | NO-GO |
| Ion `fd_only` draft | Not adopted |
| Q2, Q4, Option B | Not adopted |
| Option C | Flag only |
| Locked ZetaRPA weights, `evaluate_lindhard`, `find_chemical_potential` | Unchanged |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |

---

## 5. Fact / Inference / Proposal

**Fact.** The named note at `cf515bc95aff0d052f9b02a1778b1e6576600d4c` states `Log file not present for a fresh hash.` The axis-decomposition note at `6ed9b9f0a7a75189fd63c1695e57309a60082db7` states `File absent.` A later read-only check outside the repository found the log and matched the locked sha256. Both prior notes remain unedited. Keldysh re-observation was skipped.

**Inference.** The absence statements were incorrect. The locked hash still holds. The correction does not change production, `T_min`, or HOLD.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Leave both prior notes unedited. Do not adopt the ion `fd_only` draft. Do not push this branch.

---

## 6. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not amend `cf515bc95aff0d052f9b02a1778b1e6576600d4c` or `6ed9b9f0a7a75189fd63c1695e57309a60082db7`.
- Does not rewrite the ladder log.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
