# From matched functions to a linkable source tree

Where Iblis 2R stands against what Iblis-Codex has, measured 2026-12-22 with `tools/linkstat.py`.

| | |
|---|---|
| functions to reconstruct | 51,459 (18.8 MB) |
| verified | 33,411 units, about 29 % of the bytes |
| verified functions whose own compiled bytes go to their address as they are | 29,978 of 32,443 compared |
| the rest | need a recorded tolerance (LTCG, PGO, home slots) or more than the quick compare follows |

What a linker would meet in the 146,696 references of the 29,978:

| reference to | count |
|---|---|
| data declared but defined nowhere | 68,626 |
| a verified function, under the name its definition has | 23,801 |
| the runtime or a library | 22,124 |
| a verified function, under another name or prototype | 15,387 |
| a function nobody has solved | 8,474 |
| the unit's own strings and constants | 7,929 |

6,388 units would link by name today. An executable cannot be linked while functions are missing and data has no
definitions; a **byte-exact image with every verified function compiled from source and the rest carried over** can.

## Blizzard's own files (2026-12-22)

For the protobuf messages the source itself is back, not a reconstruction: protoc 2.6.0 with one change writes Blizzard's
`.pb.cc` files from the recovered `.proto` files (`Source/Proto/README.md` has the proof). Whole files compile as they
are. `tools/protogen.py` cuts a function out as a candidate and replaces verified stand-ins with it.

## Order of work

1. **Real names.** `build/proto_names.json` has 5,494 (protobuf). Where Source/Proto has the function, its original source
   replaces ours (`tools/protogen.py --all --commit`); other names go in with `tools/rename.py`, which recompiles the
   function and everything that calls it.
2. **One name and prototype per function.** The 15,387 references above; a few hundred callees make up most of them
   (0x14005CDA0 alone is 1,566).
3. **Data.** Give each global one definition, with its bytes read from the image at build time as Codex does.
4. **Files.** Assemble units into Blizzard's files. The protobuf modules first: their .proto sources, file names and
   function order are known.
5. **Byte-exact build**, then an ordinary link once the functions are complete.
