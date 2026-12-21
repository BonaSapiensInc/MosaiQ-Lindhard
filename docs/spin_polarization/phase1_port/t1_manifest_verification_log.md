# Phase 1 port — T1 manifest verification log

**Status:** `VERIFICATION_LOG_RECORDED`. Close evidence recorded for the Lindhard-local `jsonl_manifest_v1` artifact. AUTH-K1 and AUTH-K11 remain OPEN. Not an AUTH close. Not Keldysh ingest. Not PHYSICS / SC.  
**Parents:** [`README.md`](README.md) · [`t1_verification_and_recheck_procedure.md`](t1_verification_and_recheck_procedure.md) · [`t1_boundary_approval_record.md`](t1_boundary_approval_record.md) · [`t1_jsonl_manifest_v1.jsonl`](t1_jsonl_manifest_v1.jsonl)  
**Track:** `T1`  
**Authored:** 2026-12-21

---

## 0. Log header

| Field | Value |
|-------|-------|
| `log_id` | `T1-MANIFEST-VERIFICATION-LOG-001` |
| Matching approval record | `T1-BOUNDARY-APPROVAL-RECORD-001` |
| Matching procedure | `T1-VERIFICATION-RECHECK-PROCEDURE-001` |
| `track` | `T1` |
| Covered tickets | `AUTH-K1`, `AUTH-K11` only |
| `AUTH-K1` | User-approved scope recorded. Ticket remains OPEN |
| `AUTH-K11` | User-approved scope recorded. Ticket remains OPEN |
| Auto-close | Forbidden. This log does not mark either ticket closed |
| AUTH-K3 / T2 / T3 | Untouched. AUTH-K3 OPEN. T2 OPEN. T3 `HELD` / `NON-APPROVED` / OPEN |

This log records a real file validation of a Lindhard-local manifest artifact under approved AUTH-K1 / AUTH-K11 boundary scope. It does not ingest into Keldysh slots. It does not close AUTH until an explicit user ticket-close decision names the ticket ID.

---

## 1. Anchors and guards

| Item | Value |
|------|-------|
| Lindhard branch | `feat/lindhard-phase1-port` |
| Lindhard HEAD at this log | `8e0e2d1d5c46822c2afe1776257b772fd24eccf9` |
| Base anchor | `ddcc132c37b9970d01c8409964bb3873f8cb06cd` |
| Keldysh checkpoint | `b6a6be91da0430a487e3dbe306dab7888469d7fe` |
| Local observed Keldysh `origin/main` / HEAD | `c661a8c6450a693f4c5ffe38c21665b7ed9866da` |
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode / mtime | `0o444`, `2026-11-18 23:03:58 KST` |
| `dualres_reads` | `0` |
| `lindhard_jellium_dual_used` | `0` |
| `physics_sc_claimed` | `false` |
| `direct_cmake_header_linking` | `forbidden` |
| `keldysh_src_injection` | `forbidden` |
| `dual_res_equivalence_claim` | `forbidden` |
| Push | None |

Reference truth remains **`b6a6be91` plus the sealed Dual-Res**.

---

## 2. Validated artifact

| Item | Value |
|------|-------|
| Artifact path | `docs/spin_polarization/phase1_port/t1_jsonl_manifest_v1.jsonl` |
| Artifact sha256 | `e0747021a8b6b4a3286cb82823d7a105c6861e6b2bf258f6d4a42c2c92753a85` |
| Schema version | `jsonl_manifest_v1` |
| Packet id on both lines | `T1-MANIFEST-VERIFICATION-001` |
| Status on both lines | `USER_APPROVED_PENDING_CLOSE_EVIDENCE` |
| `lindhard_head` on both lines | `8e0e2d1d5c46822c2afe1776257b772fd24eccf9` |
| Records | 2. `HEDIN_SK_BASELINE` and `SMOKE_OUTER_PARQUET` |
| Exchange destination | Lindhard-local artifact only. No Keldysh slot ingest |
| Dry 62/62 note | Prior schema-shape evidence only. Not this log |

The artifact reuses the recorded M3 smoke residuals. `"n/a"` remains the JSON string `"n/a"`. Mix and algebraic residuals stay on separate fields.

---

## 3. Validation command, stdout, stderr, exit code

Working directory: `/Users/igkim/Developments/MosaiQ-Lindhard`.

Exact command:

```bash
python3 - docs/spin_polarization/phase1_port/t1_jsonl_manifest_v1.jsonl <<'PY'
import json, sys
from pathlib import Path

path = Path(sys.argv[1])
required = [
    "schema", "packet_id", "track", "status", "lindhard_head",
    "keldysh_checkpoint_sha", "artifact_sha256", "label", "alpha",
    "r_mix_G", "r_mix_D", "r_schur", "r_parquet_axb",
    "physics_sc_claimed", "lindhard_jellium_dual_used", "dualres_reads",
    "production_ion_mass_ratio", "fe_jellium_mass_ratio_context",
    "direct_cmake_header_linking", "dual_res_equivalence_claim",
]
allowed_labels = {"HEDIN_SK_BASELINE", "SMOKE_OUTER_PARQUET"}
expected = {
    "schema": "jsonl_manifest_v1",
    "packet_id": "T1-MANIFEST-VERIFICATION-001",
    "track": "T1",
    "status": "USER_APPROVED_PENDING_CLOSE_EVIDENCE",
    "lindhard_head": "8e0e2d1d5c46822c2afe1776257b772fd24eccf9",
    "keldysh_checkpoint_sha": "b6a6be91da0430a487e3dbe306dab7888469d7fe",
    "artifact_sha256": "a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6",
    "physics_sc_claimed": False,
    "lindhard_jellium_dual_used": 0,
    "dualres_reads": 0,
    "production_ion_mass_ratio": 1836.15267343,
    "fe_jellium_mass_ratio_context": 1.0253994604769835e+05,
    "direct_cmake_header_linking": "forbidden",
    "dual_res_equivalence_claim": "forbidden",
}

def is_na(v):
    return isinstance(v, str) and v == "n/a"

def is_num(v):
    return isinstance(v, (int, float)) and not isinstance(v, bool)

checks = 0
fails = []

def check(name, cond):
    global checks
    checks += 1
    if cond:
        print(f"PASS {checks:02d} {name}")
    else:
        fails.append(name)
        print(f"FAIL {checks:02d} {name}")

raw = path.read_text(encoding="utf-8")
lines = [ln for ln in raw.splitlines() if ln.strip()]
check("artifact exists and is non-empty", path.is_file() and len(lines) > 0)
check("exactly two JSONL records", len(lines) == 2)

records = []
for i, ln in enumerate(lines, 1):
    try:
        obj = json.loads(ln)
        records.append(obj)
        check(f"line {i} JSON parse", True)
        check(f"line {i} is object", isinstance(obj, dict))
    except Exception as e:
        records.append(None)
        check(f"line {i} JSON parse ({e})", False)
        check(f"line {i} is object", False)

for i, obj in enumerate(records, 1):
    if not isinstance(obj, dict):
        for field in required:
            check(f"line {i} field {field} present", False)
        check(f"line {i} no extra fields", False)
        continue
    check(f"line {i} all required fields present", all(f in obj for f in required))
    extra = sorted(set(obj) - set(required))
    check(f"line {i} no extra fields", extra == [])
    for k, v in expected.items():
        check(f"line {i} {k}=={v!r}", obj.get(k) == v)
    check(f"line {i} label allowed", obj.get("label") in allowed_labels)
    check(f"line {i} PHYSICS_SC forbidden", obj.get("label") != "PHYSICS_SC" and "PHYSICS_SC" not in json.dumps(obj))
    for field in ("r_mix_G", "r_mix_D", "r_schur", "r_parquet_axb"):
        v = obj.get(field)
        check(f"line {i} {field} number or 'n/a'", is_num(v) or is_na(v))
        if isinstance(v, str):
            check(f"line {i} {field} string is exactly n/a not numeric 0", v == "n/a")
        else:
            check(f"line {i} {field} numeric residual is not the string n/a", is_num(v))

if len(records) == 2 and all(isinstance(r, dict) for r in records):
    by_label = {r["label"]: r for r in records}
    check("both labels present once", set(by_label) == allowed_labels)
    h = by_label.get("HEDIN_SK_BASELINE", {})
    p = by_label.get("SMOKE_OUTER_PARQUET", {})
    check("Hedin alpha 0.35", h.get("alpha") == 0.35)
    check("Parquet alpha 1.0", p.get("alpha") == 1.0)
    check("Hedin Mix residuals numeric", is_num(h.get("r_mix_G")) and is_num(h.get("r_mix_D")))
    check("Hedin algebraic residuals are string n/a", h.get("r_schur") == "n/a" and h.get("r_parquet_axb") == "n/a")
    check("Hedin algebraic n/a is not numeric 0", h.get("r_schur") != 0 and h.get("r_parquet_axb") != 0)
    check("Parquet Mix residuals are string n/a", p.get("r_mix_G") == "n/a" and p.get("r_mix_D") == "n/a")
    check("Parquet Mix n/a is not numeric 0", p.get("r_mix_G") != 0 and p.get("r_mix_D") != 0)
    check("Parquet algebraic residuals numeric", is_num(p.get("r_schur")) and is_num(p.get("r_parquet_axb")))
    check("residuals unmerged: Hedin Mix not copied onto Parquet Mix", h.get("r_mix_G") != p.get("r_mix_G"))
    check("residuals unmerged: Parquet r_schur not copied onto Hedin r_schur", p.get("r_schur") != h.get("r_schur"))
    check("Parquet r_schur=0.0 is algebraic not SC", p.get("r_schur") == 0.0 and p.get("physics_sc_claimed") is False)
    check("AUTH-K3 ingest field absent", all("ingest" not in r and "chi_spin_retarded" not in r for r in records))
    check("T2 spin tickets absent", all("AUTH-K4" not in json.dumps(r) and "AUTH-K5" not in json.dumps(r) and "AUTH-K7" not in json.dumps(r) for r in records))
    check("T3 tickets absent", all(all(t not in json.dumps(r) for t in ("AUTH-K2","AUTH-K6","AUTH-K8","AUTH-K9","AUTH-K10","AUTH-K12")) for r in records))

print(f"SUMMARY checks={checks} fails={len(fails)}")
if fails:
    print("FAILED:")
    for f in fails:
        print(f" - {f}")
    sys.exit(1)
print("RESULT PASS")
sys.exit(0)
PY
```

| Stream | Captured value |
|--------|----------------|
| Exit code | `0` |
| stderr | empty, `0` bytes |
| stdout | 75 lines. Full capture below |

Captured stdout:

```
PASS 01 artifact exists and is non-empty
PASS 02 exactly two JSONL records
PASS 03 line 1 JSON parse
PASS 04 line 1 is object
PASS 05 line 2 JSON parse
PASS 06 line 2 is object
PASS 07 line 1 all required fields present
PASS 08 line 1 no extra fields
PASS 09 line 1 schema=='jsonl_manifest_v1'
PASS 10 line 1 packet_id=='T1-MANIFEST-VERIFICATION-001'
PASS 11 line 1 track=='T1'
PASS 12 line 1 status=='USER_APPROVED_PENDING_CLOSE_EVIDENCE'
PASS 13 line 1 lindhard_head=='8e0e2d1d5c46822c2afe1776257b772fd24eccf9'
PASS 14 line 1 keldysh_checkpoint_sha=='b6a6be91da0430a487e3dbe306dab7888469d7fe'
PASS 15 line 1 artifact_sha256=='a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6'
PASS 16 line 1 physics_sc_claimed==False
PASS 17 line 1 lindhard_jellium_dual_used==0
PASS 18 line 1 dualres_reads==0
PASS 19 line 1 production_ion_mass_ratio==1836.15267343
PASS 20 line 1 fe_jellium_mass_ratio_context==102539.94604769835
PASS 21 line 1 direct_cmake_header_linking=='forbidden'
PASS 22 line 1 dual_res_equivalence_claim=='forbidden'
PASS 23 line 1 label allowed
PASS 24 line 1 PHYSICS_SC forbidden
PASS 25 line 1 r_mix_G number or 'n/a'
PASS 26 line 1 r_mix_G numeric residual is not the string n/a
PASS 27 line 1 r_mix_D number or 'n/a'
PASS 28 line 1 r_mix_D numeric residual is not the string n/a
PASS 29 line 1 r_schur number or 'n/a'
PASS 30 line 1 r_schur string is exactly n/a not numeric 0
PASS 31 line 1 r_parquet_axb number or 'n/a'
PASS 32 line 1 r_parquet_axb string is exactly n/a not numeric 0
PASS 33 line 2 all required fields present
PASS 34 line 2 no extra fields
PASS 35 line 2 schema=='jsonl_manifest_v1'
PASS 36 line 2 packet_id=='T1-MANIFEST-VERIFICATION-001'
PASS 37 line 2 track=='T1'
PASS 38 line 2 status=='USER_APPROVED_PENDING_CLOSE_EVIDENCE'
PASS 39 line 2 lindhard_head=='8e0e2d1d5c46822c2afe1776257b772fd24eccf9'
PASS 40 line 2 keldysh_checkpoint_sha=='b6a6be91da0430a487e3dbe306dab7888469d7fe'
PASS 41 line 2 artifact_sha256=='a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6'
PASS 42 line 2 physics_sc_claimed==False
PASS 43 line 2 lindhard_jellium_dual_used==0
PASS 44 line 2 dualres_reads==0
PASS 45 line 2 production_ion_mass_ratio==1836.15267343
PASS 46 line 2 fe_jellium_mass_ratio_context==102539.94604769835
PASS 47 line 2 direct_cmake_header_linking=='forbidden'
PASS 48 line 2 dual_res_equivalence_claim=='forbidden'
PASS 49 line 2 label allowed
PASS 50 line 2 PHYSICS_SC forbidden
PASS 51 line 2 r_mix_G number or 'n/a'
PASS 52 line 2 r_mix_G string is exactly n/a not numeric 0
PASS 53 line 2 r_mix_D number or 'n/a'
PASS 54 line 2 r_mix_D string is exactly n/a not numeric 0
PASS 55 line 2 r_schur number or 'n/a'
PASS 56 line 2 r_schur numeric residual is not the string n/a
PASS 57 line 2 r_parquet_axb number or 'n/a'
PASS 58 line 2 r_parquet_axb numeric residual is not the string n/a
PASS 59 both labels present once
PASS 60 Hedin alpha 0.35
PASS 61 Parquet alpha 1.0
PASS 62 Hedin Mix residuals numeric
PASS 63 Hedin algebraic residuals are string n/a
PASS 64 Hedin algebraic n/a is not numeric 0
PASS 65 Parquet Mix residuals are string n/a
PASS 66 Parquet Mix n/a is not numeric 0
PASS 67 Parquet algebraic residuals numeric
PASS 68 residuals unmerged: Hedin Mix not copied onto Parquet Mix
PASS 69 residuals unmerged: Parquet r_schur not copied onto Hedin r_schur
PASS 70 Parquet r_schur=0.0 is algebraic not SC
PASS 71 AUTH-K3 ingest field absent
PASS 72 T2 spin tickets absent
PASS 73 T3 tickets absent
SUMMARY checks=73 fails=0
RESULT PASS
```

Captured stderr: empty.

**Overall: PASS, 73/73. Exit code `0`.**

File inspection after validation: the artifact still contains four literal `"n/a"` strings. Hedin `r_schur` and `r_parquet_axb` are `"n/a"`. Parquet `r_mix_G` and `r_mix_D` are `"n/a"`. Residuals remain unmerged.

---

## 4. Non-injection and untouched-ticket confirmation

| Check | Observation |
|-------|-------------|
| Keldysh `src/` injection | None. This track did not write Keldysh files. No `mosaiq/lindhard/phase1` include is present in the Keldysh tree |
| Direct CMake header linking of Phase 1 headers into Keldysh | None. Keldysh CMake has no `MOSAIQ_LINDHARD` / `mosaiq/lindhard/phase1` match |
| Public Keldysh use of `CausalPrimitives.hpp` | Pre-existing public-bridge includes. Not Phase 1 header linking and not changed by this log |
| AUTH-K3 | Untouched. OPEN. Unapproved. No ingest |
| T2 AUTH-K4 / AUTH-K5 / AUTH-K7 | Untouched. OPEN |
| T3 AUTH-K2 / AUTH-K6 / AUTH-K8 / AUTH-K9 / AUTH-K10 / AUTH-K12 | Untouched. `HELD` / `NON-APPROVED` / OPEN |
| `open_questions.md` | Not edited |

---

## 5. Post-exchange re-check observations

Read-only re-check after the Lindhard-local artifact validation:

| Check | Observation |
|-------|-------------|
| Dual-Res sha256 | `a72071c77eb5db08979924a9deccd2edf268c39de1f38ffc3ed270afc6a8f3b6` |
| Dual-Res mode | `0o444` |
| Dual-Res mtime | `2026-11-18 23:03:58 KST` |
| Dual-Res access | `stat` / `shasum` only. `dualres_reads=0` |
| Keldysh dirty porcelain | **48** |
| Keldysh tree repair | None. Not reverted, cleaned, or overwritten |
| `physics_sc_claimed` | `false` |
| `lindhard_jellium_dual_used` | `0` |
| `dualres_reads` | `0` |
| Direct CMake header linking | `forbidden`. No Phase 1 header linking into Keldysh |
| Keldysh `src/` injection | `forbidden`. None performed |
| `MOSAIQ_LINDHARD_BUILD_PHASE1` | `OFF` by default |
| Public `CausalPrimitives.hpp` | Unchanged |
| `evaluate_lindhard` | Four-argument signature unchanged |
| Production `ion_mass_ratio` | `1836.15267343` |
| Push | None |

---

## 6. Non-auto-close

`AUTH-K1` and `AUTH-K11` are **not** auto-closed by this log.

This verification log and post-exchange re-check record close evidence. Ticket close still requires an explicit user ticket-close decision that names `AUTH-K1` and/or `AUTH-K11`. Until that decision, both tickets remain OPEN.

This log does not open AUTH-K3, T2, or T3.

---

## 7. Fact / Inference / Proposal

**Fact.** The concrete artifact `docs/spin_polarization/phase1_port/t1_jsonl_manifest_v1.jsonl` was validated against `jsonl_manifest_v1`. Artifact sha256 `e0747021a8b6b4a3286cb82823d7a105c6861e6b2bf258f6d4a42c2c92753a85`. Validation exit code `0`. stderr empty. stdout `RESULT PASS`, 73/73. `"n/a"` strings preserved. Residuals unmerged. AUTH-K3, T2, and T3 untouched. Post-exchange re-check: Dual-Res sha256 / `0o444` / mtime match the seal, Keldysh dirty porcelain **48**, no tree repair, `dualres_reads=0`, `lindhard_jellium_dual_used=0`, `physics_sc_claimed=false`. No Keldysh `src/` injection. No Phase 1 CMake header linking. AUTH-K1 and AUTH-K11 remain OPEN and are not auto-closed. No push.

**Inference.** A file-backed validation log is stronger close evidence than the earlier dry 62/62 in-memory sample check. It still does not close AUTH, because ticket close requires an explicit user decision naming the ticket ID. Lindhard-local artifact validation is not Keldysh slot ingest.

**Proposal.** Keep AUTH-K1 and AUTH-K11 OPEN until the user explicitly closes the named ticket. Do not ingest this artifact into Keldysh. Do not open AUTH-K3, T2, or T3. Do not inject Keldysh `src/`, link Phase 1 headers, repair Keldysh, or push.

---

## 8. Non-claims

- Not PHYSICS PASS / SC / Parquet SC / Transfer land.
- AUTH-K1 and AUTH-K11 remain OPEN. This log does not auto-close them.
- Not Keldysh slot ingest. AUTH-K3 remains OPEN.
- T2 and T3 remain untouched.
- Dual-Res unused. `lindhard_jellium_dual_used=0`. `dualres_reads=0`.
- Two-fermion jellium is not Dual-Res.
- No Keldysh writes, reverts, or cleans.
- This log does not close AUTH-K1–AUTH-K12.
- This document set alone does not open `src/` / `tests/` / CMake.
