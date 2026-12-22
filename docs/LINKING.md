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

7,325 units would link by name today. The plain names agree almost everywhere now (395 declarations differ, 8,070 before
the pass of 2026-12-22); what keeps the decorated names apart is prototypes (10,678 declarations) and callers that
declare a class's member as a free function. An executable cannot be linked while functions are missing and data has no
definitions; a **byte-exact image with every verified function compiled from source and the rest carried over** can.

## Blizzard's own files (2026-12-22)

For the protobuf messages the source itself is back, not a reconstruction: protoc 2.6.0 with one change writes Blizzard's
`.pb.cc` files from the recovered `.proto` files (`Source/Proto/README.md` has the proof). Whole files compile as they
are. `tools/protogen.py` cuts a function out as a candidate and replaces verified stand-ins with it.

## Order of work

1. **Real names.** `build/proto_names.json` has 5,494 (protobuf). Where Source/Proto has the function, its original source
   replaces ours (`tools/protogen.py --all --commit`); other names go in with `tools/rename.py`, which recompiles the
   function and everything that calls it.
2. **One name and prototype per function.** Names: done but for 395. Next the prototypes and member functions behind the
   23,942 references above (`tools/modernize.py --only protos --units ...`).
3. **Data.** Give each global one definition, with its bytes read from the image at build time as Codex does.
4. **Files.** Assemble units into Blizzard's files. The protobuf modules first: their .proto sources, file names and
   function order are known.
5. **Byte-exact build**, then an ordinary link once the functions are complete.
