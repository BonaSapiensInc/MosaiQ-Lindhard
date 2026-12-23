# ZetaRPA neutrality flag and PolyLog output rules in production

**Status:** `Q_MU_ZETA_C_FLAG_POLYLOG_QUARANTINE`. **Production change to output and flags only**, applied by user directive. No response value, weight, or signature of an existing function changed. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`zeta_rpa_small_q_and_polylog_criteria_note.md`](zeta_rpa_small_q_and_polylog_criteria_note.md) · [`zeta_q_dependent_weight_prototype_note.md`](zeta_q_dependent_weight_prototype_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-23<br>
**Baseline HEAD (parent / pre-commit):** `d272b3cfd5f005bf83527e7b9cee48f260c6f518`

---

## 1. Result

- **Two-component ZetaRPA rows now carry a `non_neutral` flag.** Every existing column is unchanged.
- **PolyLog zeros are now in their own file, on explicit request only, with a status on each row.** Rules P2 to P6 of the criteria note are in the code.
- **No PolyLog row passes every check** in the two states run here.
- **The PolyLog zeros below `q̄` ≈ 0.5 are numerical artifacts.** At those zeros `Li_s` is wrong by a factor of up to `1e10`.
- Both suites pass: `OFF` 25 of 25 and `ON` 38 of 38, both exit `0`.

---

## 2. ZetaRPA flag (option C, flag only)

`non_neutral = 1` when the leftover term is more than 1% of static `ε`:

`|v_ee v_ii χ_e χ_i (W_ee W_ii − W_ei²)| / |1 − W_ee v_ee χ_e − W_ii v_ii χ_i| > 0.01`, at `ω=0`

| Item | Behavior |
|------|----------|
| Files | `output_structure_factor.dat` and `output_Sq_gamma.dat`, as the last column |
| Paths | `zeta-rpa` and `zeta-rpa-experimental`. StandardRPA files have no new column |
| Warning | The command line reports how many `q̄` values are flagged |
| Code | `zeta_neutrality_share`, `zeta_breaks_neutrality`, `zeta_neutrality_share_max` in `StructureFactor` |

- At `r_s=2` and 1e4 K, 53 of 999 `q̄` values are flagged, up to `q̄=2.70`. The comparison note gave 2.745 for the limit.
- `zeta-rpa-experimental` is never flagged. It gives all three channels the same weight when both species have the same `Γ`, as they do here.
- The plot scripts read the new files without change, but they do not show the flag.

---

## 3. PolyLog output

| Rule | Now |
|------|-----|
| P2 | Zeros are computed and written only with `--pathway polylog-rpa` and `--scalar-diagnostic` together |
| P3 | They go to `output_polylog_rpa_roots.dat`. `output_zeta_rpa_dispersion.dat` has 6 columns, without PolyLog |
| P4 | Each row has the zero, `Im ε`, number of upward zeros, width over `ω̄`, `ω̄` over the plasma frequency, `s`, evaluator error, and a status |
| P5 | `evaluator_unverified` unless `Li_s` at the zero agrees with an independent value within 1% |
| P6 | Rows are called zeros, not plasmons, in the file, the command line, and the plot script |

- **Status is the first failed check**, in this order: `no_root`, `evaluator_unverified`, `multiple_zeros`, `strongly_damped`, `below_plasma_frequency`, `checks_passed`. `no_root` is added to the list in the criteria note. A later check can also fail on the same row, and its column shows this.
- **The independent value** comes from the expansion of `Li_s` about `z=1`. It shares no code with the production evaluator and matches a 30-digit reference within `1e-11` at four points. It is not available for `|ln z| > 5` or for integer `s`. Those rows count as unverified.
- **The production evaluator was not corrected.**
- `scripts/plot_pathway_ab_dispersion.py` no longer draws PolyLog. The new option `--polylog-dat` adds the zeros as unconnected markers, labelled "not a plasmon". It needs `--out`, so they cannot reach the tracked figure.
- The `χ` grid in `output_zeta_rpa_scalar.dat` still holds PolyLog values when PolyLog is requested. The rules cover zeros only.

### Rows by status

999 values of `q̄` from 0.1 to 50:

| State | `s` | `evaluator_unverified` | `strongly_damped` | `checks_passed` |
|-------|-----|------------------------|-------------------|-----------------|
| `r_s=1`, 1e4 K, `Γ=31.2` | 1.53 | 930 | 69 | 0 |
| `r_s=2`, 1e5 K, `Γ=1.56` | 0.058 | 923 | 76 | 0 |

| Unverified because | `r_s=1` | `r_s=2` |
|--------------------|---------|---------|
| Error above 1% | 8 rows, `q̄` 0.1 to 0.45, error `4e3` to `1e10` | 13 rows, `q̄` 0.1 to 0.7, error 0.5 to `2e9` |
| No independent value | 922 rows, `q̄` ≥ 3.95 | 910 rows, `q̄` ≥ 4.55 |
| Largest error on verified rows | `1.9e-9` | `1.6e-12` |

**Cause of the false zeros.** `ε = 1/Li_s`, so `Re ε` is zero wherever the computed `Li_s` becomes very large. Next to the branch cut, a grid point of the integral can fall almost on a pole, and the sum then spikes.

---

## 4. Checks

Command-line output before and after, same inputs:

| Run | Result |
|-----|--------|
| `standard-rpa`, standard run and `Γ` sweep | Byte-identical |
| `zeta-rpa`, standard run and `Γ` sweep | Existing columns identical. One new column |
| `zeta-rpa-experimental`, `Γ` sweep | Existing columns identical. One new column |
| Scalar runs, `χ` grid | Byte-identical |
| Scalar runs, dispersion | StandardRPA and ZetaRPA columns identical. PolyLog columns removed |
| `polylog-rpa` without `--scalar-diagnostic` | Refused, as before |

A scalar ZetaRPA run takes 45 s instead of 78 s, because it no longer computes PolyLog. A PolyLog run takes 111 s instead of 91 s. Several runs shared the machine, so these times are approximate.

New checks were added to three existing tests: `ZetaRPATest`, `PolyLogRPATest`, and `ComplexPolylogarithmTest`. One deliberate error per copy, built outside the repository:

| Error put in | Caught by |
|--------------|-----------|
| `W_ei` left out of the flag | `ZetaRPATest` |
| Flag limit 10% instead of 1% | `ZetaRPATest` |
| Missing independent value treated as verified | `PolyLogRPATest` |
| Evaluator compared with itself | `PolyLogRPATest` |
| Number of zeros ignored | `PolyLogRPATest` |

The new columns in the command-line files have no automated test. They were checked by the comparison above.

---

## 5. Extra trailer on `d272b3c`

Commit `d272b3cfd5f005bf83527e7b9cee48f260c6f518` has a second trailer, `Co-authored-by: In-Gee Kim`, which was not in the message as written.

- **Cause:** a git hook set through `core.hooksPath`. A Grok Build cloud agent installed it at 21:19 KST on 2026-12-23, before that commit. It adds the trailer to every agent commit and scans commits for secrets.
- **It is metadata only.** It is not an approval, a ruling, or a promotion, and `allow_promote=0` is unchanged.
- The commit was not amended, and the hook was not changed. **Later agent commits, including this one, get the same trailer.**

---

## 6. Guards

| Item | Value |
|------|-------|
| Locked ZetaRPA weights, `evaluate_lindhard` signature, `CausalPrimitives.hpp` | Unchanged |
| Q2, Q4, `W_ei = √(W_ee W_ii)` | Not adopted |
| Ladder log | Byte-identical, sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f` |
| Tracked figures | Not regenerated |
| `0.700554` or `7/40` | Not used |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| `mono_hold` / `mono_exception_open` | `0` / untouched |
| Q-N1, Q-WT1, Q-EP1, AUTH-K4, AUTH-K5, AUTH-K7 | OPEN |
| Keldysh HEAD / dirty porcelain, re-observed | `6f06d8fe8cea3bb39e2e5fa501b7e93c649e2997` / **46**. Prior lock observation **49**. Read-only |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |

---

## 7. Fact / Inference / Proposal

**Fact.** Existing numbers are unchanged. ZetaRPA rows are flagged up to `q̄=2.70` at `r_s=2`, 1e4 K. No PolyLog row passes every check in two states.

**Inference.** The false zeros explain why earlier PolyLog roots at small `q̄` hardly depended on `Γ`: they follow the integration grid, not the physics.

**Proposal.** Each needs its own directive:

- Derive the small-`q̄` form of `W_ab(q)` from a physical condition, and replace the rescue count (the planned follow-up).
- Correct the `Li_s` evaluator near the cut and at small `s`, or refuse to return a value there.
- Show the `non_neutral` range in the `S(q)` figures when they are regenerated.

---

## 8. Non-claims

- A row without the flag is not shown to be correct. The flag tests one known defect, at `ω=0`.
- The 1% limits are working choices.
- `checks_passed` would not make a PolyLog zero a plasmon.
- The file format changed. External readers of the 8-column dispersion file need an update.
- Does not lift Q-μ HOLD, set `T_min`, or close any open gate.
- Does not re-score or edit any earlier run or note. Does not read Dual-Res as a physics payload or write to Keldysh. Does not push this branch.
