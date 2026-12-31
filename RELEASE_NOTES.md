# Release Notes — Colorific (`RALCLR.DLL`) — Worldgroup 3.x NT Port

## What's Fixed / New in This Release

- **New Worldgroup 3.x NT Port:** Added native 32-bit Worldgroup 3.x NT build (`RALCLR.DLL`, 28,672 bytes) compiled with Borland C++ 5.0 (`BCC32` + `TLINK32`) and freshly compiled `RALCLR.MCV` message catalog (22,731 bytes).
- **Exports Preserved:** Exports both `_init__iltdcolor` (module initialization entry point) and `_reload__ralclr` (HWS Message File Reloader hook) via `nt/RALCLR.DEF`.
- **256-Channel & NT API Safety:** Uses `HMCVFILE` for `clrmb` under `#ifdef GCWINNT`, unsigned `char` (`-K`) for safe `ascok[c]` indexing across codes 1–254, and standard Worldgroup 3.x `WGSERVER.EXE` / `GALGSBL.dll` imports (`globs`, `nglobs`, `bturno`, `galfree`, `alczer`, etc.) with no direct `user[]`/`uacc[]` array indexing and no Btrieve dependencies.
- **Unified Single-Source Tree:** All NT changes are guarded by a single `#ifdef GCWINNT` in `SRC/RALCLR.C`; the DOS build remains 100% byte-identical (`cmp -s` exit 0 against original `RALCLR.DLL`, 29,845 bytes).

## Built-vs-Copied Asset Manifest (`colorific-nt-port-nt.zip`)

| File | Source | Description |
|---|---|---|
| `RALCLR.DLL` | **Built from source** | Worldgroup 3.x NT 32-bit PE DLL (`BCC32` 5.0 + `TLINK32`, exports `_init__iltdcolor`, `_reload__ralclr`) |
| `RALCLR.MCV` | **Built from `RALCLR.MSG`** | Compiled Worldgroup 3.x NT message catalog (via `WGSMSX.EXE`) |
| `RALCLR.MSG` | Copied from original v3.0 archive | Editable message & configuration definition source |
| `RALCLR.MDF` | Copied from original v3.0 archive | Module Definition File |
| `RALCLR.DOC` | Copied from original v3.0 archive | Online user manual (referenced by `RALCLR.MDF`) |
| `RALCLR.SYS` | Copied from original v3.0 archive | Original ASCII sysop manual |
| `RALCLR.RLN` | Copied from original v3.0 archive | Original v3.0 release notes |
| `RALCLR.WP` | Copied from original v3.0 archive | Original WordPerfect 6.0 manual |
| `RELEASE_NOTES.md` | **Authored for this release** | Port changelog, manifest, and sysop installation instructions |

## Sysop Installation

1. Back up any existing `RALCLR.*` (or legacy `CHRCLR.*`) files in your Worldgroup server directory.
2. Unzip `colorific-nt-port-nt.zip` into your Worldgroup 3.x NT server directory (e.g., `C:\WGSERV`).
3. Run Worldgroup Configuration (`CNF`) to review `RALCLR` options (`ACTCOD`, `CKEY`, `BLKEY`, `ASCKEY`, `CLDKEY`, `ABRTKEY`, `LBEFORE`, `DC001`–`DC254`) and restart the BBS.
4. To reproduce the original unmodified DOS shipping binary, run `python3 build.py --target dos` or check out the frozen `byte-exact` tag in this Git repository.
