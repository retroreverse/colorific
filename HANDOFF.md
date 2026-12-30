# Colorific 3.0 for The Major BBS / Worldgroup (DOS): HANDOFF (2026-12-23)

**Status: byte-identical.** `RALCLR.DLL` is TLINK's own output, 29,845 bytes, `cmp -s` exit 0.
SHA-256, built and released: `1bc7c7f69ab7f7c57b587edb59b7616c9f01bc5d75e33cc530902e876beb0e26`.

    python3 -I build.py         # deletes ref/, obj/ and the DLL, rebuilds, compares; exit 0 = identical
    python3 -I compare.py       # cmp -s against a fresh extraction from the archive, then NE segments
    python3 -I tools/fdiff.py   # function by function (268 of 268 the same, at the same addresses)

| Segment | Bytes | Differing | Relocations |
|---|---:|---:|---|
| Header and NE tables | 512 | 0 | names, modules and entries equal |
| 1 code (`C0PHDLL`) | 424 | 0 | 12, equal |
| 2 code (`RALCLR.C`) | 15,821 | 0 | 1,006, equal |
| 3 data (`RALCLR.C`) | 4,009 | 0 | 3, equal |
| 4 data (DGROUP), 5 data (empty) | 149, 0 | 0 | none |

## References

- **RALCLR 3.0: the vendor's release, used.** `Colorific - RALCLR 3.0 DOS.zip`, inner `RALCLV30.ZIP`, `RALCLR.DLL` of
  1995-08-27 23:46. Developer Reality Systems, sold by Wizard Software. No sign of a crack or of Elwynor. The copy in the ISV
  file library (`ISVDYN - Dynamic Computer/RALCLR30.ZIP`) holds the same DLL.
- **CHRCLR 2.4: not rebuilt, because no original is available.** The DLL in `Colorific - CHRCLR 2.4 DOS.zip` is the cracked
  one: it contains the text "Cracked by fizz[obx]", `FILE_ID.DIZ` says the same, and it is the same file as the one in
  `_Cracks/`. No other copy was found by name under `bbs/software`.

The archives are only read.

## Toolchain

`build.py` checks the hash of every tool except the headers. The kits are in `research/mbbs-62-td/toolchain`.

- Borland C++ 3.1 `BCC`, `TLINK` 5.1, under headless DOSBox Staging, from read-only mounts.
- The Major BBS 6.2x developer kit: headers, `BBSMSX` (makes `RALCLR.H`), `GALIMP`, `GSBLIMP`, `NODEF.DEF`.
- Phar Lap 286: the stock `BC3\LIB\C0PHDLL.OBJ` and `PHAPI.LIB`.
- Flags, the kit's unchanged `MAKDLL.CFG`: `-2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -Ob -Oe -Os -k- -Ol -Op -g255`
  and its warning switches. No compiler warnings.
- Link: `C0PHDLL RALCLR`, libraries `PHAPI GALIMP GSBLIMP`, `/m /Twd /s /n`, `NODEF.DEF`.

No inline assembler, no post-link step.

## Source

`SRC/RALCLR.C`: 268 functions, 254 of them one-line text variables made by the macro `ASCVAR`. Names come from the export
table, message file, text variables and SDK where they exist there; the others are descriptive. Identical bytes do not prove
identical source.

The activation check's table of digit positions and weights is a string argument in the original, with zeros inside it. The
source writes it as octal escapes, because as an array it would be elsewhere in the data segment. It is the only such string.

Forms the match depends on:

- the uninitialised globals are in the reverse of their order in memory;
- `convert`: the "already given" flags are an array of five, of which the first is only cleared and the last never used;
- `convert`: the arm that writes back `input` has its own `parsin`, `clrprf` and `return`, which the compiler merges.

## Found in the original, and kept

- `NOBEEP` ("Disallow beeping?") is never read.
- `CLR_DC010` gives a space, `CLR_DC013` gives code 11, `CLR_DC026` code 22, `CLR_DC141` code 142 and `CLR_DC142` code 143.
- `CLR_DC048` ("0") follows the option of code 008.
- Code 008 means "disabled" inside the module, so typing it never gives a backspace, even if the sysop allows it.
- Without the character-code key, the digits after `\c` stay in the line: the test starts one character too early.
- `convert(0)`, which converts a text other than the input line, is never called.

## Before sharing

`chkact` and its table are the vendor's activation check. `obj/` holds the vendor's message file and `ref/` the vendor's DLL.
Keep this folder out of the clean-room repositories.

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed, and nothing was committed.
