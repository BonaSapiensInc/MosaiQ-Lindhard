# Gamma-sweep and PolyLog contract line audit

**Status:** `Q_MU_GAMMA_SWEEP_POLYLOG_LINE_AUDIT_NOTE`. **Documentation only.** Records exact line citations for gamma-sweep output naming, PolyLog scalar isolation, and the CLI contract test. No code, test, data, figure, quadrature, or tolerance draft is changed. Prior notes stay unedited. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`ladder_log_out_of_repo_erratum_note.md`](ladder_log_out_of_repo_erratum_note.md) · [`internal_123_audit_and_20_gates_note.md`](internal_123_audit_and_20_gates_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-25<br>
**Baseline HEAD (parent / pre-commit):** `e5503817fe23891838b2fb701c696f2d463178f1`

---

## 1. Result

- **Every cited line was re-read at this HEAD and matches the file.**
- **This note does not add a CTest, run CTest, or write repository output.**
- **This note does not set `T_min`, lift Q-μ HOLD, or adopt the ion `fd_only` draft.** Spin-RG integration remains NO-GO.

---

## 2. `simulator/src/main.cpp`

| Citation | Lines | Content verified |
|----------|-------|------------------|
| Gamma filename definitions | 42–46 | `output_Sq_gamma.dat`, `output_Sq_gamma_standard.dat`, `output_Sq_gamma_zeta.dat`, `output_Sq_gamma_zeta_experimental.dat` |
| `gamma_sweep_pathway_filename` StandardRPA | 148–149 | Returns `static_sq_gamma_standard_filename` |
| `gamma_sweep_pathway_filename` ZetaRPA | 150–151 | Returns `static_sq_gamma_zeta_filename` |
| `gamma_sweep_pathway_filename` experimental | 152–153 | Returns `static_sq_gamma_zeta_experimental_filename` |
| PolyLog fallthrough / default | 154–157 | `PolyLogRPA` `break`, then `return static_sq_gamma_filename` |
| `copy_file` with `overwrite_existing` | 602–605 | Copies the default gamma-sweep file to the pathway-specific name |
| PolyLog `--gamma-sweep` refusal | 1011–1015 | Refuses `--pathway polylog-rpa` with `--gamma-sweep` |
| `run_zeta_scalar_mode` scalar path selection | 665–666 | PolyLog `χ` to `polylog_scalar_filename`; otherwise `zeta_scalar_filename` |
| `output_polylog_rpa_roots.dat` write | 709–713 | Opens `polylog_roots_filename` only when `use_polylog` |

---

## 3. Scripts

| Citation | Lines | Content verified |
|----------|-------|------------------|
| `scripts/regenerate_sq_gamma.sh` zeta-rpa run / check | 21–24 | Runs zeta-rpa `--gamma-sweep`; requires `output/output_Sq_gamma_zeta.dat` |
| `scripts/regenerate_sq_gamma.sh` standard-rpa run / check | 28–31 | Runs standard-rpa `--gamma-sweep`; requires `output/output_Sq_gamma_standard.dat` |
| Default restoration from the Zeta copy | 35 | `cp output/output_Sq_gamma_zeta.dat output/output_Sq_gamma.dat` |
| `scripts/plot_Sq_gamma.py` default read | 38 | `DATA_FILE = OUTPUT_DIR / "output_Sq_gamma.dat"` |

---

## 4. CLI contract test

| Citation | Lines | Content verified |
|----------|-------|------------------|
| `simulator/tests/CMakeLists.txt` `CliDispersionPolyLogContract` | 65–76 | Executable, link, dependency, `add_test`, timeout |
| `simulator/tests/test_cli_dispersion_polylog.cpp` existence checks | 130–133 | Dispersion and Zeta scalar exist; PolyLog roots and scalar absent after the Zeta run |
| Dispersion column check | 140 | `require_columns(dispersion, 6)` |
| Zeta scalar column check | 146 | `require_columns(zeta_scalar, 11)` |
| File-size isolation check | 160 | `fs::file_size(zeta_scalar) == zeta_bytes_before` |
| CTest / test-source search | — | No match under `simulator/tests/` for `gamma-sweep`, `output_Sq_gamma`, `Sq_gamma`, or `regenerate_sq_gamma` |

The file-size check is not a byte-identity check. The test does not invoke `--gamma-sweep`. This note did not run the test.

---

## 5. Governance

| Item | Value |
|------|-------|
| Prior erratum [`ladder_log_out_of_repo_erratum_note.md`](ladder_log_out_of_repo_erratum_note.md) | Remains in force |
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
| Ladder log | Found outside the repository. sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. Not rewritten |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |

---

## 6. Fact / Inference / Proposal

**Fact.** The line citations in §§2–4 match the files at HEAD `e5503817fe23891838b2fb701c696f2d463178f1`. `simulator/tests/` has no match for the four gamma-sweep search strings. Prior notes stay unedited. Keldysh re-observation was skipped. No CTest was run.

**Inference.** The citations freeze the current gamma-sweep copy path, PolyLog scalar isolation, and CLI contract limits. They do not add coverage.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Do not adopt the ion `fd_only` draft. Any new regression test needs its own directive. Do not push this branch.

---

## 7. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not edit prior notes, `simulator/src/**`, or `simulator/tests/**`.
- Does not run CTest or any binary that writes repository output.
- Does not record a live Keldysh SHA or an absolute machine path.
- Does not push this branch.
