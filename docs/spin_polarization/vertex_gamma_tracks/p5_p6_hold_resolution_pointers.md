# P5/P6 hold resolution pointers

**Status:** Pointer to off-repository diagnostics. `NON_PROMOTING`. `claim: plausibility_only`. `physics_sc_claimed=false`. `allow_promote=0`. `auth_k6_evidence=false`.<br>
**Channel:** Oculus.<br>
**Parent:** [`qwt1_subchannel_audit_pointer.md`](qwt1_subchannel_audit_pointer.md) at `7aa1d2bfc5e413ff1cdf992001d4aa4b2a3507ff`<br>
**Authored:** 2026-12-28

---

## 1. Archive pointers

All archives sit under `MosaiQ-Lindhard-archive/num_r0_h1_h3_integration/`.

| Archive | `SHA256SUMS` sha256 | Mode |
|---------|---------------------|------|
| `ion_subchannel_diag/` | `217c470cc738867a36437d8304e4abc95611343f6847a6160cdcd1fff9b5a0cb` | `ION_DIAGNOSTIC_ONLY` / `NON_PROMOTING` |
| `p5_p6_sc_bridge_diag/` | `6ac5772c89003c8e6f9886053bd4aa0ea38a92807d09fde53eb3dfa7f0af5be2` | `BRIDGE_DIAGNOSTIC_ONLY` / `NON_PROMOTING` |
| `p5_p6_sc_bridge_hold_resolution/` | `c2b9fa89302ad3a53dfd0ef7b55509e5d8918c6817a0feafd3a830cc48f6d588` | `BRIDGE_DIAGNOSTIC_ONLY` / `NON_PROMOTING`, `REREGISTERED` |

Code commit `98e2524d1d6f7e14b0283093c918aaf3c62337aa`. Baseline `standard_rpa_baseline_v1` `11369ccf80efb5f75e6067aab4d1be62b0e7913f50119008fa0bbb39d64005f3`, H4 `FIXED`.

---

## 2. Resolved conventions

| ID | Convention |
|----|------------|
| P5-6 | `canonical_channel = "t"`, `alias = "s"` (`alias_of: "t"`). Summing `s + 2u` is forbidden. `u` uses `Δ = μ_↑ − μ_↓` in its WTI |
| P5-7 | `scr_in_control_window` receives reduced `q̄ = q/k_Fσ` and `ω̄ = ω/E_Fσ`. `TransverseSpin` vanishes at `ζ = 0`. Re and Im share one real denominator |
| P6-1 | Wigner `j=1/2` rotation with `d½(+½,−½) = +sin(β/2)`. Condon–Shortley is `inverse_ref`. `2π = −1`, `4π = +1`. Double application is forbidden |

These conventions are recorded in the archive only. No source changes.

Held states: P6-3 and P6-4 `BLOCKED`; P5-8 `"n/a"`; `wt_residual_*` and the S8 `1/ω` intercept `OUTSIDE_GATE`; P3 `EMPTY(BLOCKED)`; Q-WT1 `CLOSED_SUBCHANNEL_ONLY`; AUTH-K3 and AUTH-K6 not entered; S10 `A4–A11` `DIAGNOSTIC_ONLY`; MosaiQ-Keldysh `EXCLUDED`.

---

## 3. Prior chain

| Seal | sha256 |
|------|--------|
| `subchannel_qwt1_s4_monotonic_diag/SHA256SUMS.previous` | `ce75348ccaaafd139335d88230e79f2a61b36777782a2196a3c34e89fc66eebd` |
| `subchannel_qwt1_s4_monotonic_diag/SHA256SUMS` | `730c2b63f0400ad12a392e3b14d0175703a5f8dfbf3f0d9d1f82750e7d2a93c5` |

The nine earlier seals are listed in the parent pointer. A mismatch in any seal sets `CHECKSUM_DRIFT_HOLD` and stops the procedure.

---

## 4. Rollback

The archives do not cite this commit, so rollback touches the repository only.

- Delete the local branch: `git switch chore/qwt1-subchannel-audit-pointer && git branch -D chore/p5-p6-hold-pointers`.
- Or revert the commit: `git revert <commit>` on `chore/p5-p6-hold-pointers`.
