# Q-WT1 subchannel audit pointer

**Status:** `CLOSED_SUBCHANNEL_ONLY`. Pointer to an off-repository diagnostic. The live Q-WT1 ticket remains OPEN. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. `auth_k6_evidence=false`.<br>
**Channel:** Oculus.<br>
**Parent:** [`standard_rpa_baseline_refix.md`](standard_rpa_baseline_refix.md)<br>
**Authored:** 2026-12-28

---

## 1. Archive pointer

| Field | Value |
|-------|-------|
| Archive | `MosaiQ-Lindhard-archive/num_r0_h1_h3_integration/subchannel_qwt1_s4_monotonic_diag/` |
| `previous_sha256sums` | `ce75348ccaaafd139335d88230e79f2a61b36777782a2196a3c34e89fc66eebd` |
| `report.json` | `bf84982233d2a19d1a96235ca0aef79503bc2fb1e456ec29d074bd6aef8fa490` |
| `report.md` | `503cac52d6d6873b5b9f5602f9b73c6a052b42c76949809a77f631e096dc8c50` |
| `premises.json` | `496313dbb11f39befe5683ea76d9c31e60e62dea377ce8f6912d1033f1dd0084` |
| Code commit | `98e2524d1d6f7e14b0283093c918aaf3c62337aa` (`feat/num-r0-h1-h3-integration`) |
| Baseline | `standard_rpa_baseline_v1` `11369ccf80efb5f75e6067aab4d1be62b0e7913f50119008fa0bbb39d64005f3`, H4 `FIXED` |
| Timing | `REREGISTERED` |
| Mode | `SUBCHANNEL_DIAGNOSTIC` / `NON_PROMOTING` |

This file cites `previous_sha256sums` only. The archive's `update_log.json` cites this commit, so the two records do not reference each other in a cycle.

---

## 2. Summary

| Item | Result |
|------|--------|
| `r_WTI`, channel `e` (each electron spin alone) | `1.90e-12` max, `PASS` |
| `r_WTI`, channel `n` (electron number density, no ion part) | `1.13e-12` max, `PASS` |
| Gate | Corrected `R_δ`, `PASS ≤ 1e-10`, `DIAGNOSTIC ≤ 1e-8`, `s₀ = 1e-3 E_F,e` |
| States | `r_s = 1, 2, 5`, `ζ = 0–0.2`, `10⁴ K`, on-node points inside the spin window |
| S4 monotonic paths on `ℓ ∈ [0, 1]` | Refined `r_flow ≤ 1.36e-11`, endpoint `r_WTI ≤ 8.95e-12`, bound held |
| Toolchains | Apple clang 21.0.0 `-ffp-contract=off`; GCC 16.2.0 `MOSAIQ_LINDHARD_GCC_PHASE1_CONTRACT_OFF=ON` |

Excluded from verdicts: FMA-enabled builds, `HedinLoop.cpp` `wt_residual_*`, the S8 `1/ω` intercept, and the S4 `0 → 1.5 → 1` path. The ion channel, `S_ei`, the ion acoustic mode, and any `f_ei ≠ 0` cross vertex were not measured.

Held states: P3 `EMPTY(BLOCKED)`; S10 `A4–A11` `DIAGNOSTIC_ONLY`; AUTH-K3 and AUTH-K6 not entered; MosaiQ-Keldysh `EXCLUDED`.

---

## 3. Audit checklist

| # | Check | Result | Signer |
|---|-------|--------|--------|
| 1 | `main` and `origin/main` at `257e49a`; seven locks unchanged | `PASS` | |
| 2 | 40 `manuscript/` files match their hashes; working tree otherwise unchanged | `PASS` | |
| 3 | MosaiQ-Keldysh `EXCLUDED`; AUTH-K3 and AUTH-K6 not promoted | `PASS` | |
| 4 | Nine prior `SHA256SUMS` and `previous_sha256sums` match | `PASS` | |
| 5 | Labels `CLOSED_SUBCHANNEL_ONLY`, `REREGISTERED`, P3 `BLOCKED` agree | `PASS` | |
| 6 | Archive kept separate; scope limited to this pointer; rollback path stated | `PASS` | |

A mismatch in check 4 sets `CHECKSUM_DRIFT_HOLD` and stops the procedure.

| Prior seal | `SHA256SUMS` sha256 |
|------------|---------------------|
| `num_r0_h1_h3_integration` | `4c22a3c6f75a9fbfaef36690c42508f00fc79f9e8193450ca5b914093e84111c` |
| `wti_gate_auth_k3_k6_prep` | `3639713a65f895afc07226767c6f5ec83f59d31c9618e9a936be76321456679b` |
| `wti_gate_s1_s3_s5_s7_probe` | `c3c6f77afc761a1664dbb15c14efb06c2a6abba6c146fdd607e04133bdc47fbe` |
| `keldysh_gamma_recon` | `53b164c7e2c96484c608f3167b191a89ff4ef413fcba0e0b5165f58de566e74a` |
| `wti_gate_s2_s4_s6_s8_s11_probe` | `978364496310f81dbae75889326b9dcacc75e5b250b0a51d5833b0b6c32ad9f2` |
| `s4_s8_s10_diagnostics` | `ce12dbb880368044ea048f4e551c4df56de468d87495844ae2e9fc0ec388af46` |
| `s10_non_neutral_alternatives` | `5e776cdb3f65d6d8091011ee8a973829bfae91b77cb8be9fb5a8c9b7f90be5a9` |
| `eo_p1_p2_p4` | `e06fed1e8e03f4a03c58325f2d9f626952ffb241ce9522c14bbc49dafe2633e2` |
| `eo_p3_p5_p6_draft` | `a0f3d131dfb57a2a9d3c77eb64e2e2a9a0f866e5a1062bc758215cef5e9db9c0` |

---

## 4. PR description draft

Draft only. No PR is opened and nothing is merged into `main`.

```markdown
## Summary
- Add a pointer to the off-repository Q-WT1 subchannel diagnostic (`CLOSED_SUBCHANNEL_ONLY`).
- Record the audit checklist and the rollback procedure.

## Scope
- One documentation file. No source, build, or `manuscript/` change.
- Live Q-WT1 stays OPEN. AUTH-K3 and AUTH-K6 are not entered.

## Test plan
- [ ] Checks 1–6 pass and are signed.
- [ ] `git diff --name-only 98e2524...HEAD` lists only this file.
```

---

## 5. Rollback

Roll back when any check fails, `CHECKSUM_DRIFT_HOLD` is set, the diff grows beyond this file, or the owner withdraws the pointer.

1. Repository: `git revert <commit>` on `chore/qwt1-subchannel-audit-pointer`.
2. Archive: move `SHA256SUMS.previous` back to `SHA256SUMS`, remove `update_log.json`, and confirm `ce75348c…`.

| Field | Entry |
|-------|-------|
| Date | |
| Trigger | |
| Reverted commit | |
| Restored archive seal | |
| Checks 1–6 after rollback | |
| Operator | |
