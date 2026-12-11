# Writing it the way Blizzard did

Iblis-Codex is cleaning up 1.14d's matched sources into plausible Blizzard code: names, files, headers and shapes.
D2R is mostly that same code, so Iblis 2R follows the same rules **from the first candidate**. Then nothing written
here has to be cleaned up twice, and every Codex cleanup reaches 2R through the pairing.

## Names

- Use the name `names.csv` gives the address. For a function Iblis-Codex has, that is Codex's current name, with
  Codex's source tier.
- The tiers are Codex's:
  - `blizzard`: Blizzard's own name, from exports, symbols or diagnostics.
  - `library`: the name in the library the code comes from (the MSVC runtime, zlib, ...).
  - `d2moo`: a community name.
  - `inferred`: named here, in Blizzard's format for its file.
  - `placeholder`: `sub_<VA>_<Verb>`, waiting for a real name.

  The `evidence` column says where the name came from (`verified`, `codex-string`, ...).
- A name you give is `inferred`: use Blizzard's format for the file, `<FILEPREFIX>_<Verb><Object>`, the prefix the
  file's other functions use (`ITEMS_`, `SKILLS_`, `STATLIST_`, `DRLG_`...). For D2R-only code, take the prefix from
  the file the function belongs in when it is known (`SkillWar.cpp` gives `SKILLWAR_`). A `sub_` name is the last
  resort.
- You don't have to rename by hand once a verified source is in: `tools/source_tree.py` writes the tree under the
  names `names.csv` gives, and those follow Codex's renames.

## Files

- A function lives in the file Blizzard's path names for it: `D2Client\src\UI\trade.cpp` is
  `Source/D2Client/UI/trade.cpp`. The retail build keeps few paths, so most files come from the Iblis-Codex pair
  (`names.csv` note) and from what verified neighbours prove.
- Functions of one original file that cannot share its compilation unit yet go to `<File>_<address>.cpp` beside it,
  named after the piece's first function. That's Codex's convention, and the tree tool does it for you.
- A function whose file isn't known yet is in `Unknown_<address>.cpp`.

## Declarations and structs

- **One definition of each struct.** Copy layouts from `Source/Include/D2R/Structs.h` (every member there is proved
  by a verified function) rather than writing a private partial one. Name members the way Codex's headers do.
- **Declare callees as the real function is declared:** the D2R signature, with the address marker. Don't use an
  invented wrapper or an "emit helper".
- **No unused declarations.** Codex drops struct definitions and prototypes nothing uses. Write only what the
  function needs.
- **No stand-ins for real code.** If a callee is small enough to inline, call it by its real name; the compiler will
  inline it. A helper whose only purpose is to make the bytes come out right is a non-original construct. Mark it
  with a comment (`// non-original: ...`), and expect it to be replaced.

## Code

- **Start from Codex's body when there is one** (`tools/codex_convert.py`). It carries the statement order, the
  temporaries and the loop shapes Blizzard wrote. Change only what D2R changed: asserts, the data-table set, removed
  memory pools, accessors, x64 types. docs/MATCHING_LESSONS.md lists those changes.
- **Asserts are the retail build's:** `D2_ASSERT(expr)` from `Source/Include/D2Assert.h`, where the brief shows the
  FOG_DisplayHalt/exit calls. No `#line`.
- **LTCG inlining:** a callee from another file that LTCG inlined is defined `inline` in the unit with its real body,
  with a comment naming its real file. That is the one sanctioned stand-in.
- **No casts or temporaries that the original didn't need.** If one is the only way to match, comment why.
- Byte matching comes first, always. Every rule here gives way to a match. A non-original construct that matches is
  better than original-looking code that doesn't, as long as it is labelled.
