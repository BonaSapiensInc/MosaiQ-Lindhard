# Audit re-baseline and CLI / PolyLog output hygiene

**Status:** `Q_MU_AUDIT_REBASELINE_OUTPUT_HYGIENE`. Re-observes sibling anchors and patches command-line output naming. Locked ZetaRPA weights are unchanged. Option C, flag only, remains the interim small-`q̄` rule. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`figure_regeneration_note.md`](figure_regeneration_note.md) · [`zeta_c_flag_and_polylog_quarantine_note.md`](zeta_c_flag_and_polylog_quarantine_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-25<br>
**Baseline HEAD (parent / pre-commit):** `161d0da8f530921686e5943cdaf49d0166cfe011`

---

## 1. Result

- **Sibling MosaiQ-Keldysh was re-observed read-only.** HEAD is `47344781cb2c8ea90231818421898e8aa69b6ce6`. Dirty porcelain is **46**, three below the prior lock count **49**. Untracked `artifacts/22_38_d5_live_work/` is present. This change wrote nothing to Keldysh.
- **The duplicate hash `7fe4ea19` on `output_Sq_gamma.dat` and `output_Sq_gamma_zeta.dat` is a copy, not two independent sweeps.** The figure-regeneration script wrote one default file, copied it, overwrote the default with the StandardRPA companion, then copied the ZetaRPA bytes back.
- **Gamma-sweep output is now pathway-specific, and the CLI default name is kept.** Callers that still read `output/output_Sq_gamma.dat` continue to work.
- **A Zeta scalar run no longer shares its `χ` grid with PolyLog.** PolyLog `χ` values go to `output/output_polylog_rpa_scalar.dat`. PolyLog zeros stay in `output/output_polylog_rpa_roots.dat`. Dispersion stays at 6 columns. Rules P1 to P7 stay in force.
- Both suites passed: `OFF` 26 of 26 and `ON` 39 of 39, both exit `0`. The new CTest is `CliDispersionPolyLogContract`.

---

## 2. Re-observed anchors

| Item | Value |
|------|-------|
| Lindhard branch / parent | `feat/lindhard-phase1-port` / `161d0da8f530921686e5943cdaf49d0166cfe011` |
| Keldysh HEAD / dirty porcelain, re-observed | `47344781cb2c8ea90231818421898e8aa69b6ce6` / **46** |
| Prior lock observation | dirty **49** |
| Last recorded figure-regeneration observation | `ae76ae9f68b67395bb119114dbdaee5df46448cd` / **46** |
| Untracked `artifacts/22_38_d5_live_work/` | Present |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |

Keldysh HEAD moved after the figure regeneration. Dirty count stayed at 46. Dual-Res seal is unchanged.

---

## 3. Duplicate hash `7fe4ea19`

At the figure regeneration, both files had sha256 `7fe4ea194073ec3c6d3aeb438301b9333dccc743bcd5575012fd0dc30504e081`. Local copies still match that hash. `output_Sq_gamma_standard.dat` is a different file, sha256 `7057441fffc9892de996130df7646b6c63e20260c4f9286541084d999960d067`.

The overwrite / copy history in `scripts/regenerate_sq_gamma.sh` at `161d0da` was:

1. Run `--pathway zeta-rpa --gamma-sweep`. The CLI wrote only `output/output_Sq_gamma.dat`.
2. Copy that default file to `output/output_Sq_gamma_zeta.dat`.
3. Run `--pathway standard-rpa --gamma-sweep`. The CLI overwrote `output/output_Sq_gamma.dat`.
4. Copy the overwritten default to `output/output_Sq_gamma_standard.dat`.
5. Copy `output/output_Sq_gamma_zeta.dat` back onto `output/output_Sq_gamma.dat`.

After step 5 the default file and the ZetaRPA copy were byte-identical, so they shared one hash. Before this change the CLI had no pathway-specific gamma-sweep name. The default file was the only destination.

The CLI now always writes the default name, for existing callers, and also writes:

| Pathway | Pathway-specific file |
|---------|------------------------|
| `standard-rpa` | `output/output_Sq_gamma_standard.dat` |
| `zeta-rpa` | `output/output_Sq_gamma_zeta.dat` |
| `zeta-rpa-experimental` | `output/output_Sq_gamma_zeta_experimental.dat` |

`scripts/regenerate_sq_gamma.sh` now requires those pathway-specific files. After the StandardRPA sweep it restores the default name from the ZetaRPA copy, because `scripts/plot_Sq_gamma.py` still reads `output/output_Sq_gamma.dat`.

A short smoke with `--omega-step 1 --q-max 0.1` confirmed that a later StandardRPA sweep leaves `output_Sq_gamma_zeta.dat` unchanged, and that restoring the default from that copy makes the two ZetaRPA files match again.

---

## 4. Scalar `χ` grid and PolyLog quarantine

P1 to P7 stay as recorded in [`zeta_c_flag_and_polylog_quarantine_note.md`](zeta_c_flag_and_polylog_quarantine_note.md). This change closes the remaining `χ`-grid gap named in that note.

| Rule | Now |
|------|-----|
| P1 | PolyLog stays refused without `--scalar-diagnostic`, and stays out of two-component `S(q)` |
| P2 | Zeros are written only with `--pathway polylog-rpa` and `--scalar-diagnostic` |
| P3 | Zeros go to `output_polylog_rpa_roots.dat`. Dispersion has 6 columns |
| P4–P6 | Each zero row still carries the status fields. No row is labelled a plasmon |
| P7 | Tracked plasmon figures are unchanged by this commit |
| `χ` grid | A Zeta scalar run writes Zeta columns to `output_zeta_rpa_scalar.dat`. A PolyLog run writes PolyLog columns to `output_polylog_rpa_scalar.dat` and does not replace the Zeta file |

`CliDispersionPolyLogContract` runs both scalar pathways in a temporary directory. It checks the 6-column dispersion table, the absence of a PolyLog roots file on a Zeta run, the 9-column roots file on a PolyLog run, and that the Zeta `χ` grid is unchanged after the PolyLog run.

---

## 5. `Co-authored-by` metadata on `d272b3c` and later commits

Commit `d272b3cfd5f005bf83527e7b9cee48f260c6f518` and later commits on this branch carry one or more `Co-authored-by` trailers. Those trailers were added by a git hook set through `core.hooksPath`. They were already recorded as metadata on `d272b3c` in the quarantine note.

- **They are metadata only.** A trailer is not an approval, a ruling, or a promotion.
- `allow_promote=0` is unchanged.
- This commit is not amended, and the hook is not changed. A later agent commit may receive the same trailer.

---

## 6. Deferred `Re χ` low-`T` and spin-RG gate

This commit does not start production `Re χ` low-temperature quadrature edits, and it does not start spin-polarized RG changes.

- Q-μ stays on `HOLD`. `T_min` stays `"not_established"` for all three species.
- AUTH-K4, AUTH-K5, and AUTH-K7 stay OPEN.
- The production quadrature review remains a later, separately directed gate. No kernel edit is approved here.

---

## 7. Checks

Builds were Release, outside the repository.

| Suite | Exit | Count |
|-------|------|-------|
| `BUILD_PHASE1=OFF` | `0` | 26/26 |
| `BUILD_PHASE1=ON` | `0` | 39/39 |

Legacy ladder log (`test_phase1_kk_precision_ladder` stdout): byte-identical, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`.

`CausalPrimitives.hpp` sha256 remains `cff6ae5010ca746cf8a13790bd739350ad65367326d3755a542dcc37d8ec5f3f`. `evaluate_lindhard` keeps its four-argument signature.

---

## 8. Guards

| Item | Value |
|------|-------|
| Locked ZetaRPA weights, `evaluate_lindhard` signature, `CausalPrimitives.hpp` | Unchanged |
| Q2, Q4, Option B | Not adopted |
| Option C | Flag only |
| `0.700554` or `7/40` | Not used |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Keldysh HEAD / dirty porcelain, re-observed | `47344781cb2c8ea90231818421898e8aa69b6ce6` / **46**. Prior lock observation **49**. Untracked `artifacts/22_38_d5_live_work/` present. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 9. Fact / Inference / Proposal

**Fact.** Keldysh HEAD is now `47344781cb2c8ea90231818421898e8aa69b6ce6` with dirty porcelain 46. The shared `7fe4ea19` hash came from copying one ZetaRPA sweep onto two names. Gamma-sweep files are now pathway-specific, the default CLI name remains, and PolyLog no longer writes the Zeta `χ` grid. Both suites passed.

**Inference.** The earlier duplicate hash did not mean that StandardRPA and ZetaRPA sweeps were the same. It meant the regeneration script restored one ZetaRPA file onto both names after an overwrite.

**Proposal.** Keep option C, flag. Keep the default gamma-sweep name until callers that still read it are updated. Do not start the deferred `Re χ` low-`T` or spin-RG edits from this note. Do not push this branch.

---

## 10. Non-claims

- Pathway-specific files do not close the ZetaRPA small-`q̄` neutrality gap.
- A passing CTest is not a PHYSICS PASS and does not lift Q-μ HOLD.
- Does not change any locked weight, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
