# F-full 474-row axis decomposition

**Status:** `Q_MU_F_FULL_474_AXIS_DECOMPOSITION_NOTE`. **Documentation only.** Records the axis-wise maxima of `|Re χ_F-full − Re χ_h|` on the existing 474-row out-of-repository snapshot. No code, test, data, figure, quadrature, or tolerance draft is changed. The collection was not rebuilt. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. Q-μ remains on `HOLD`, and `T_min` is `"not_established"` for all three species. Not PHYSICS / SC.<br>
**Parents:** [`README.md`](README.md) · [`f_full_low_t_snapshot_audit_note.md`](f_full_low_t_snapshot_audit_note.md) · [`internal_123_audit_and_20_gates_note.md`](internal_123_audit_and_20_gates_note.md)<br>
**Track:** `Q-μ`<br>
**Authored:** 2026-12-25<br>
**Baseline HEAD (parent / pre-commit):** `cf515bc95aff0d052f9b02a1778b1e6576600d4c`

---

## 1. Result

- **The recorded global frozen-`h` gap is `5.785849e-02`**, relative `8.044259e-02`, at `q̄=1.0`, `ω̄=0.0`, `τ=0.02`, `γ=4h²`. On that same row, `|F-full − ref| = 6.661e-16`.
- **`Im χ` and `τ=0` `Re χ` remain bit-identical** to one quarter of the frozen rung and to the frozen rung.
- **The `5.786e-2` gap reflects the frozen-`h` `τ=0.02` threshold switch, not a finite-`T` floor.**
- **This note does not set `T_min`, lift Q-μ HOLD, or adopt the ion `fd_only` draft.** Spin-RG integration remains NO-GO.

---

## 2. Snapshot provenance

The measurement used the existing out-of-repository snapshot `chi.csv`, sha256 `a93deb54d274751ada47328497abc829d6d008536b798fea95161072196c6d09`. No rebuild.

| Item | Recorded |
|------|----------|
| Rows | 474 |
| `τ>0` rows | 418 |
| `τ=0` rows | 56 |
| `freeze_336` unassigned-`T` `unassigned_reduced` rows | 72 |
| Finite rows | 474 / 474 |

---

## 3. Global max

Worst `|Re χ_F-full − Re χ_h|` at `τ>0`: `5.785849e-02`.

| Field | Value |
|------|--------|
| species | `unassigned_reduced` |
| γ | `4h²` (`0.6872233929727671`) |
| T | unassigned |
| q̄ | `1.0` |
| ω̄ | `0.0` |
| τ | `0.02` |
| relative `|Δ| / max(\|Re χ_F-full\|, 1e-12)` | `8.044259e-02` |
| `|F-full − ref|` | `6.661e-16` |
| Im χ F-full | `-0.0` |

`Im χ` versus one quarter of the frozen rung: worst absolute difference `0`. `Re χ` at `τ=0` versus the frozen rung: worst absolute difference `0` on 56 rows.

---

## 4. Axis-wise maxima

`τ>0` only. Sub-80 K finite-`T` rows are tagged `not_established` diagnostic only.

### 4.1 `T`

Unassigned-`T` freeze rows: 72, max `5.785849e-02`. Largest finite-`T` maximum: `T=0.1` K, `5.538848e-03`. `T=0`: 56 rows, max `0`.

| T (K) | n | max abs | max rel | species of max | tag |
|------|---|---------|---------|----------------|-----|
| 0.1 | 2 | 5.538848e-03 | 6.018460e-03 | ion_fe | sub-80 diagnostic |
| 0.5 | 2 | 5.316504e-03 | 6.626451e-03 | ion_fe | sub-80 diagnostic |
| 0.7 | 2 | 2.431847e-03 | 3.056832e-03 | ion_fe | sub-80 diagnostic |
| 1 | 46 | 6.520364e-04 | 9.955320e-04 | ion_fe | sub-80 diagnostic |
| 1.5 | 2 | 1.704475e-04 | 2.028687e-04 | ion_fe | sub-80 diagnostic |
| 2 | 1 | 4.014293e-05 | 4.659014e-05 | ion_fe | sub-80 diagnostic |
| 3 | 2 | 1.874037e-06 | 2.118349e-06 | ion_fe | sub-80 diagnostic |
| 4 | 44 | 1.982984e-05 | 2.913896e-05 | electron_minority | sub-80 diagnostic |
| 5 | 4 | 4.481931e-08 | 4.312256e-08 | ion_fe | sub-80 diagnostic |
| 6 | 1 | 2.507073e-08 | 2.269281e-08 | ion_fe | sub-80 diagnostic |
| 8 | 2 | 1.580867e-09 | 1.311934e-09 | ion_fe | sub-80 diagnostic |
| 10 | 44 | 4.956947e-05 | 7.283985e-05 | electron_minority | sub-80 diagnostic |
| 15 | 2 | 1.775469e-12 | 1.128541e-12 | ion_fe | sub-80 diagnostic |
| 20 | 46 | 9.912182e-05 | 1.456546e-04 | electron_minority | sub-80 diagnostic |
| 25 | 2 | 1.865175e-14 | 9.486426e-15 | ion_fe | sub-80 diagnostic |
| 30 | 1 | 9.769963e-15 | 4.546713e-15 | ion_fe | sub-80 diagnostic |
| 40 | 44 | 1.981752e-04 | 2.912085e-04 | electron_minority | sub-80 diagnostic |
| 70 | 2 | 4.440892e-16 | 1.381765e-16 | ion_fe | sub-80 diagnostic |
| 80 | 50 | 3.960765e-04 | 5.820150e-04 | electron_minority | boundary, not_established |
| 90 | 6 | 3.127985e-07 | 3.548868e-07 | electron_minority | not_established |
| 100 | 3 | 3.482512e-07 | 3.722155e-07 | electron_minority | not_established |
| 150 | 2 | 7.835691e-07 | 8.374895e-07 | electron_minority | not_established |
| 300 | 4 | 3.475703e-06 | 3.943397e-06 | electron_minority | not_established |
| 500 | 2 | 1.116008e-05 | 1.320686e-05 | electron_minority | not_established |
| 600 | 4 | 1.224154e-05 | 1.326632e-05 | electron_minority | not_established |
| 800 | 4 | 2.472395e-05 | 2.805203e-05 | electron_minority | not_established |
| 1000 | 2 | 4.466031e-05 | 5.285320e-05 | electron_minority | not_established |
| 1200 | 4 | 4.899287e-05 | 5.309812e-05 | electron_minority | not_established |
| 1500 | 2 | 1.005610e-04 | 1.190167e-04 | electron_minority | not_established |
| 1600 | 4 | 9.900578e-05 | 1.123496e-04 | electron_minority | not_established |
| 2400 | 6 | 2.579833e-04 | 3.053872e-04 | electron_minority | not_established |
| 2450 | 4 | 2.326063e-04 | 2.640273e-04 | electron_minority | not_established |

### 4.2 `q̄`

| q̄ | n | max abs | max rel | max coordinates |
|----|---|---------|---------|-----------------|
| 0.50 | 210 | 5.403095e-02 | 7.945922e-02 | unassigned, γ=`4h²`, ω̄=`−0.3`, τ=`0.02` |
| 0.60 | 8 | 2.579833e-04 | 3.053872e-04 | minority, γ=`1`, T=`2400`, ω̄=`0.4`, τ=`0.01914` |
| 0.70 | 34 | 5.538848e-03 | 6.018460e-03 | ion, γ=`0.99795`, T=`0.1`, ω̄=`0.25`, τ=`0.04978` |
| 0.85 | 94 | 5.374540e-02 | 7.263214e-02 | unassigned, γ=`4h²`, ω̄=`0.15`, τ=`0.02` |
| 1.00 | 72 | 5.785849e-02 | 8.044259e-02 | unassigned, γ=`4h²`, ω̄=`0.0`, τ=`0.02` |

### 4.3 `ω̄`

| ω̄ | n | max abs | max rel | near-zero / threshold | max coordinates |
|----|---|---------|---------|----------------------|-----------------|
| −0.3 | 72 | 5.403095e-02 | 7.945922e-02 | no | q̄=`0.5`, τ=`0.02`, γ=`4h²` |
| 0.0 | 72 | 5.785849e-02 | 8.044259e-02 | near-zero | q̄=`1.0`, τ=`0.02`, γ=`4h²` |
| 0.15 | 94 | 5.374540e-02 | 7.263214e-02 | no | q̄=`0.85`, τ=`0.02`, γ=`4h²` |
| 0.2 | 8 | 4.014293e-05 | 4.659014e-05 | no | ion, T=`2`, q̄=`0.7` |
| 0.25 | 26 | 5.538848e-03 | 6.018460e-03 | no | ion, T=`0.1`, q̄=`0.7` |
| 0.3 | 138 | 5.403095e-02 | 7.945922e-02 | no | q̄=`0.5`, τ=`0.02`, γ=`4h²` |
| 0.4 | 8 | 2.579833e-04 | 3.053872e-04 | no | minority, T=`2400`, q̄=`0.6` |

---

## 5. Top-5 lists

### 5.1 Finite-`T` top 5

All five are sub-80 K, tagged `not_established` diagnostic only.

| rank | abs | rel | species | γ | T (K) | q̄ | ω̄ | τ |
|------|-----|-----|---------|---|-------|----|----|---|
| 1 | 5.538848e-03 | 6.018460e-03 | ion_fe | 0.9979544244 | 0.1 | 0.7 | 0.25 | 0.04977803034 |
| 2 | 5.371118e-03 | 5.829125e-03 | ion_fe | 1 | 0.1 | 0.7 | 0.25 | 0.04977803034 |
| 3 | 5.316504e-03 | 6.626451e-03 | ion_fe | 0.9431686282 | 0.5 | 0.5 | 0.3 | 0.2488901517 |
| 4 | 4.455892e-03 | 5.313677e-03 | ion_fe | 1 | 0.5 | 0.5 | 0.3 | 0.2488901517 |
| 5 | 2.431847e-03 | 3.056832e-03 | ion_fe | 0.8816014918 | 0.7 | 0.85 | 0.15 | 0.3484462124 |

### 5.2 Unassigned-`T` freeze top 5

| rank | abs | rel | species | γ | T | q̄ | ω̄ | τ |
|------|-----|-----|---------|---|---|----|----|---|
| 1 | 5.785849e-02 | 8.044259e-02 | unassigned_reduced | 0.687223393 | unassigned | 1.0 | 0.0 | 0.02 |
| 2 | 5.420679e-02 | 7.142844e-02 | unassigned_reduced | 0.7455 | unassigned | 1.0 | 0.0 | 0.02 |
| 3 | 5.403095e-02 | 7.945922e-02 | unassigned_reduced | 0.687223393 | unassigned | 0.5 | −0.3 | 0.02 |
| 4 | 5.403095e-02 | 7.945922e-02 | unassigned_reduced | 0.687223393 | unassigned | 0.5 | 0.3 | 0.02 |
| 5 | 5.374540e-02 | 7.263214e-02 | unassigned_reduced | 0.687223393 | unassigned | 0.85 | 0.15 | 0.02 |

---

## 6. Named pairs

| pair | n (`τ>0`) | max abs | max rel | max at |
|------|-----------|---------|---------|--------|
| (0.5, 0.3) | 138 | 5.403095e-02 | 7.945922e-02 | γ=`4h²`, τ=`0.02`, T unassigned |
| (0.85, 0.15) | 94 | 5.374540e-02 | 7.263214e-02 | γ=`4h²`, τ=`0.02`, T unassigned |
| (0.5, −0.3) | 72 | 5.403095e-02 | 7.945922e-02 | γ=`4h²`, τ=`0.02`, T unassigned |
| (1.0, 0.0) | 72 | 5.785849e-02 | 8.044259e-02 | γ=`4h²`, τ=`0.02`, T unassigned |

---

## 7. Residual unmeasured items

- A per-species freeze-set split is absent from the CSV. Those rows are labeled `unassigned_reduced`.
- 72 freeze rows have unassigned `T`.

**Conclusion.** `5.786e-2` reflects the frozen-`h` `τ=0.02` threshold switch, not a finite-`T` floor.

---

## 8. Guards

| Item | Value |
|------|-------|
| Locked ZetaRPA weights, `evaluate_lindhard`, `find_chemical_potential` | Unchanged |
| Q2, Q4, Option B, ion `fd_only` draft | Not adopted |
| Option C | Flag only |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Q-μ / `T_min` | `HOLD` / `"not_established"` for all three species |
| Ladder log | File absent. Last recorded sha256 `8d3c24fa4e2a9955ee80b29a819098928db04cba0a3284cfe4fa03d4ca882c2f`. Not rerun. No fresh hash |
| Keldysh | Read-only tracking deferred / unsynchronized. No live SHA recorded here |
| Dual-Res seal | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6`, `0o444`, `2026-11-18 23:03:58 KST`. Hash / stat only |
| `dualres_reads` / `lindhard_jellium_dual_used` | `0` / `0` |
| `physics_sc_claimed` / `allow_promote` | `false` / `0` |
| Spin-RG integration | NO-GO |

---

## 9. Fact / Inference / Proposal

**Fact.** The existing `chi.csv` matched sha256 `a93deb54d274751ada47328497abc829d6d008536b798fea95161072196c6d09`. The global max is `5.785849e-02` at `q̄=1.0`, `ω̄=0.0`, `τ=0.02`, `γ=4h²`. `Im χ` and `τ=0` `Re χ` are bit-identical. Finite-`T` maxima stay far smaller, and sub-80 K rows are diagnostic only. The collection was not rebuilt. Keldysh re-observation was skipped.

**Inference.** The `5.786e-2` gap is a frozen-grid threshold effect at `τ=0.02`, not a finite-temperature floor. F-full remains close to the independent reference on the same row.

**Proposal.** Keep Q-μ on `HOLD` and `T_min` `"not_established"` for all three species. Do not treat these axis maxima as a floor. Do not adopt the ion `fd_only` draft. Do not push this branch.

---

## 10. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- Does not set `T_min` or lift Q-μ HOLD.
- Does not rebuild the 474-row collection.
- Does not adopt the ion `fd_only` draft.
- Does not record a live Keldysh SHA.
- Does not push this branch.
