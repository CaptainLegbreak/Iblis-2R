# From matched functions to a linkable source tree

Where Iblis 2R stands against what Iblis-Codex has, measured 2026-12-22 with `tools/linkstat.py`.

| | |
|---|---|
| functions to reconstruct | 51,230 (18.6 MB) |
| verified | 38,520 of them, 39 % of the bytes |
| verified units whose own compiled bytes go to their address as they are | 34,243 of 38,649 |
| the rest | 3,151 need a recorded tolerance (LTCG, PGO, home slots) or more than the quick compare follows; 1,255 thunks |

What a linker would meet in the 180,372 references of the 34,243:

| reference to | count |
|---|---|
| data declared but defined nowhere | 76,980 |
| a verified function, under the name its definition has | 34,022 |
| the runtime or a library | 24,896 |
| a verified function, under another decorated name | 23,942 |
| the unit's own strings and constants | 12,370 |
| a function nobody has solved | 7,627 |

7,325 units would have linked by name then. The same count at the end of that day, after the passes over prototypes and data:

| | before | after |
|---|---|---|
| units whose every reference links by name (zero-start variables taken as defined under their most used name) | 7,325 | 12,973 |
| references to variables, under the variable's own name | not measured | 72,971 of 78,572 |
| references to verified functions, under the definition's name | 34,022 | 45,441 |
| variables with a definition | 0 | 5,287 |

The two counts of linking units differ a little in method: the first asked that all units agree on a variable's name, the second
that the unit uses the most common one. By the first method the later count is 11,928.

2026-12-23, after `append`, `assign` and `reserve` became members of the string class, 20 more names, a second pass of
`tools/signatures.py` and `tools/defsig.py` (definitions with placeholder types take their callers' prototype): **13,680 of 39,804
units** link by name; 49,559 references to verified functions carry the definition's name and 15,926 another; 2,430 declarations
differ from a verified definition's prototype.

2026-12-23, evening, after 335 protobuf functions took Blizzard's own generated source (docs/PROTO_FILES.md): **13,949 of 40,479 units** link by
name; 51,360 references to verified functions carry the definition's name, 15,872 another, and 2,120 go to a copy the unit has itself.

2026-12-23, night, after another 364 protobuf functions and 409 of their helpers (`tools/protohelpers.py`) took their own source: **14,506 of
40,723 units** link by name. References to verified functions: 52,329 under the definition's name, 16,018 under another. The largest groups left are
the class registration helpers (`IntSettings`, `ClassInfo::AddMember`: about 980 references to three functions) and the aligned allocator.

An executable cannot be linked while functions are missing; a **byte-exact image with every verified function compiled from
source and the rest carried over** can.

## The image, built from source (2026-12-22)

`python tools/build.py` blanks every verified function in a copy of the original, compiles each from its source, resolves
its relocations and writes it back. All 39,232 verified functions:

| | |
|---|---|
| compiled and placed as they are | 35,865 |
| placed with an adjustment match.py documents (dropped arguments, home slots, the profile build's guards) | 3,363 |
| carried over from the original | 4 |
| code from source | 7,693,840 bytes, 41.4 % of the game's |
| read-only data from source | 489,512 bytes |
| references resolved from the source's address markers | 248,410 |
| references to a unit's own strings, constants and statics, whose addresses are read from the original | 55,387 |

The image is identical to the original. A function whose linked bytes were wrong would be carried over, so the count of
placed functions is the result to watch, not the checksum. A second run takes seconds: only changed units compile again.

The four carried over: 0x140656060, 0x14016A2B0, 0x140079D20, 0x140655FD0. The current judge calls them DIFF at the
`atexit` helper of their static object; they need another look.

## Blizzard's own files (2026-12-22)

For the protobuf messages the source itself is back, not a reconstruction: protoc 2.6.0 with one change writes Blizzard's
`.pb.cc` files from the recovered `.proto` files (`Source/Proto/README.md` has the proof). Whole files compile as they
are. `tools/protogen.py` cuts a function out as a candidate and replaces verified stand-ins with it.

## Order of work

1. **Real names.** `build/proto_names.json` has 5,494 (protobuf). Where Source/Proto has the function, its original source
   replaces ours (`tools/protogen.py --all --commit`); other names go in with `tools/rename.py`, which recompiles the
   function and everything that calls it.
2. **One name and prototype per function.** Mostly done (`tools/modernize.py --only names`, `tools/signatures.py`). The
   2,430 prototypes left are chiefly definitions with stand-in parameter types and globals typed in two ways.
3. **Data.** `tools/onetype.py` gave each variable one type and name in the units that declare it, and `tools/datadefs.py` writes the
   definitions (`Source/Data/Globals.cpp`, counts in docs/DATA.md). Left: about 2,200 variables whose start value the image does not
   have. `tools/start_values.py` found 33 in build 93847; the others are not paired with a variable there.
4. **Files.** Assemble units into Blizzard's files. The protobuf modules first: their .proto sources, file names and
   function order are known.
5. **Byte-exact build:** done for what is verified (`tools/build.py`). An ordinary link follows once the data has
   definitions and the functions are complete.
