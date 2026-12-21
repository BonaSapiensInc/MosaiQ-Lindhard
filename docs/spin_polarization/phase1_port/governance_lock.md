# Phase 1 port — governance lock

**Status:** Binding for this port track. Any sentence that relaxes a lock in this file is a defect.  
**Parents:** [`README.md`](README.md) · [`grok_port_report.md`](grok_port_report.md) · [`open_questions.md`](open_questions.md)  
**Authored:** 2026-12-21

---

## 1. MosaiQ-Keldysh is read-only

`MosaiQ-Lindhard` and `MosaiQ-Keldysh` are **strictly separate projects**. Cross-project invocation is limited to explicit external calls and contracts. Implicit sharing of sources, headers, meshes, artifacts, or physics objects is forbidden.

The neighboring repository `/Users/igkim/Developments/MosaiQ-Keldysh` is a **strict read-only reference checkpoint**.

| Item | Locked value |
|------|--------------|
| Requested checkpoint | `origin/main` `b6a6be91da0430a487e3dbe306dab7888469d7fe` (the `22_38_172` record after `5d13de2`) |
| Stamps | `NOT_PHYSICS_PASS=1`, `pending=1`, `authorized=0`, `gaps_closed=0`, `physics_pass_claimed=0`, `production_d_pi_closed_claimed=false` |
| Allowed operations | Read, `git show` / `git grep` at checkpoint, document citation |
| Forbidden | File edits, commit, push, writes for a branch switch, stash, Dual-Res rewrite, baseline regeneration |

At investigation time, local Keldysh `origin/main` had advanced to `ba90e76` and the working tree was dirty. The reference truth is **`b6a6be91` plus the sealed Dual-Res**. The dirty tree and any later local HEAD do not replace the checkpoint.

Do not include or link Keldysh `src/` into a Lindhard Phase 1 target. Header copies are also forbidden. They pull in 676, crystal `(k,q)`, and Dual-Res `Π₄`.

---

## 2. Dual-Res seal

| Item | Value |
|------|-------|
| File | `MosaiQ-Keldysh/artifacts/22_38_qft_dualres_8x8x8_sealed.h5` |
| sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| mode | `0o444` (`-r--r--r--`) |
| mtime | `2026-11-18 23:03:58 KST` |
| sidecar | `artifacts/22_38_qft_dualres_8x8x8_sealed.h5.sha256` with the same hash |

Allowed: existence check, `stat`, `shasum -a 256`.  
Forbidden: content change, permission change, mtime change, using a copy as a production input, resealing after a hash mismatch.

Port runs do not open Dual-Res. `lindhard_jellium_dual_used` is locked at **0**. `dualres_reads` is locked at **0**. Sealed Dual-Res artifacts stay read-only audit anchors. Setting `lindhard_jellium_dual_used` to 1 is a permanent non-equivalence guard, not an AUTH ticket. AUTH-K1 covers external contract and artifact boundary changes only, and is CLOSED within approved T1 boundary scope at `38101b7dea95bafeace9f45f2ab838b4ad80de2b`. AUTH-K11 is CLOSED within approved T1 manifest / schema scope at the same commit. AUTH-K3 remains OPEN, unapproved, and `DEFERRED_OUT_OF_SCOPE`. Lifecycle changes beyond read-only inspection of the sealed Dual-Res artifact are AUTH-K2 and remain `HELD` / `NON-APPROVED` / OPEN. Live definitions are in [`open_questions.md`](open_questions.md). Close record: [`t1_boundary_close_record.md`](t1_boundary_close_record.md).

### 2.1 Dual-Res vs. two-fermion jellium (non-equivalence)

In `MosaiQ-Keldysh`, **Dual-Res** denotes separate k-mesh resolution across all-electron **core**, **core-valence**, and **valence** electronic states.

A **two-fermion jellium** port in `MosaiQ-Lindhard` is **not** equivalent to Dual-Res. It does not replace, supersede, or stand in for all-electron core / core-valence / valence k-mesh separation.

Binding rules:

- Do not conflate Dual-Res with a two-fermion jellium model.
- Do not claim two-fermion jellium as a substitute for Dual-Res.
- Do not treat continuum Fe jellium majority/minority channels, Lindhard Dual-Res language, or Phase 1 smokes as all-electron Dual-Res k-mesh separation.
- Dual-Res names, seals, and `Π₄` objects remain Keldysh-owned. Lindhard may cite the seal as a read-only audit anchor only.

---

## 3. Absolute port constraints

| Lock | Content |
|------|---------|
| 676 Device Outer | Port forbidden. AE `N_AO=26`, super `676×676`, Kokkos Device Schur |
| `src/quarkyon/` | Creation and dependence forbidden. Doc 30 is Design-Only |
| Wigner–Moyal time axis | Forbidden. `KbeStepper` time advance forbidden |
| `norb==8` | Lock forbidden. Continuum `norb=1` per channel (spin, when needed, is split across fields) |
| `evaluate_lindhard` | Signature widening forbidden |
| Charge constants | Do not leak `W_ζ`, softening `0.01`, or `(3/(2π))·(7/40)` into spin/Hedin channels |
| `chi_spin_retarded` | Do not fill with jellium SCR/Hedin |
| Stage 0 card §1 | Reopening forbidden |
| Production ion mass | Keep `PlasmaContext` default `1836.15267343`. Fe mass is owned only by the Phase 1 context |
| Public bridge | `mosaiq::lindhard` (`CausalPrimitives`) contract unchanged |
| Project boundary | `MosaiQ-Lindhard` and `MosaiQ-Keldysh` stay strictly separate. Cross-project invocation is limited to explicit external calls and contracts |
| Dual-Res meaning | Dual-Res is Keldysh all-electron core / core-valence / valence k-mesh separation. Two-fermion jellium is not Dual-Res and is not a substitute |

---

## 4. Label firewall

Only three labels exist.

| Label | mix | Residual | Meaning |
|-------|-----|----------|---------|
| `HEDIN_SK_BASELINE` | `α=0.35` | Mix `r_G`, `r_D` | SK-damped Hedin baseline verification |
| `SMOKE_OUTER_PARQUET` | `α=1.0` | Algebraic `r_schur`, `r_parquet_axb` | Outer/Parquet smoke |
| `PHYSICS_SC` | — | — | **Always false**. No setter |

Rules:

1. `r_schur ~ 1e-15` is a smoke algebraic residual. Do not merge it with a Mix/SC residual into one number.
2. The Keldysh 22_29 record that `r_schur≈2.44e-15` and `r_G≈0.154` coexist is the evidence for the split.
3. Passing the smoke gate `r_schur<1e-8` is not SC success.
4. A decrease of the `α=0.35` Mix residual is not PHYSICS SC.
5. Do not treat the string `PHYSICS PASS` in a log as a success condition.
6. `ConvergenceStamp.physics_sc_claimed`, `parquet_sc_claimed`, and `a5_sc_complete` are always 0. Equivalently, `physics_sc_claimed=false`.

Conceptual contract at implementation time:

```text
struct ConvergenceStamp {
  label;                 // one of the three values above
  alpha;
  r_mix_G, r_mix_D;
  r_schur;
  physics_sc_claimed;    // always false
  parquet_sc_claimed;    // always false
};
```

The `Phase1LabelFirewall` test treats output that breaks this contract as a failure.

---

## 5. `DX=C` numerical lock

The only allowed “inverse” is a linear solve.

1. `D_reg = D`. If `η>0`, add `+iη I` on R (`−iη I` on A when the object is a Keldysh triad).
2. LDLT. Fail if a pivot is below `k_pivot_epsilon=1e-14`.
3. On failure, LU with partial pivoting.
4. If both fail, throw. Pseudoinverse and truncated SVD are forbidden.
5. Record residual `||D_reg X − C||` separately from the Mix residual.
6. Do not store `D^{-1}`. Do not expose `(I−K)^{-1}` as a production API.
7. Do not use `log-det` / SDet / the `computeBerezinian` return value as a Phase 1 convergence or physics-closure claim.

The SDet numbers of the existing `BerezinianTest` remain a Phase 2 regression. The Phase 1 gate is the Schur / `DX=C` residual.

`η` is recorded as an input. Do not retune it after the fact to pass a residual. Do not force one `η` value onto the electron block and the ion block.

---

## 6. Default-OFF switches

Even after implementation opens, the following stay false / off / stub by default.

| Switch | Default |
|--------|---------|
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | OFF |
| CS | `tree_level_stub` |
| WT projection | Diagnostic only, projection off |
| phonon ladder | Migdal, `K_ep=0` |
| `EP_W` / `EP_D` | opt-in |
| Parquet | S8 smoke only |
| KK auto-promote | `allow_promote=0` |
| SCR `λ` | Keep existing `scr_lambda_default()=0` |
| TwoTime stepper | Rejected |

---

## 7. Reconfirm values after investigation (2026-12-21)

| Guard | Observation |
|-------|-------------|
| Lindhard HEAD | `ddcc132`, branch `main` |
| Dual-Res sha / mode / mtime | Match the sealed values |
| `src/quarkyon/` | Absent |
| `feat/lindhard-phase1-port` | Absent |

Refill the same table at M0/M4. If a value changes, stop port work and record the cause.
