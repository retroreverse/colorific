# Colorific (`RALCLR.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Colorific |
| **DLL / Binary ID(s)** | `RALCLR.DLL` |
| **Version(s)** | 3.0 |
| **DOS Platform** | Yes (BC++ 3.1 NE16) |
| **NT Platform** | No |
| **DOS Byte-Exact** | Whole-DLL Exact |
| **NT Byte-Exact** | N/A |
| **Humanization** | Full |
| **Source Unification** | Single-platform clean repository |
| **Support Utilities** | None |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.

## Known Original Bugs & DOS/NT Divergences (For Future Light-Patch Pass)

> Kept verbatim in this repository to preserve byte-exactness (`cmp -s` exit 0). Planned for cleanup in a future light-patch branch.

- **Preserved original bugs / `(sic)` quirks:**
  - `RALCLR.C`: /* (sic) never used, nor is the last */
  - `RALCLR.C`: /* (sic) */
  - `RALCLR.C`: /* (sic) */
  - `RALCLR.C`: /* (sic) */
  - `RALCLR.C`: /* (sic) */
  - `RALCLR.C`: /* (sic) */

