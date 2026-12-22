# protobuf_AssignDesc generator

`python3 contrib/families/pbassign/gen_assign.py <VA>` (from the repo root) reads a function that finds a .proto file's
descriptor and makes its messages' reflections, and writes `work/<VA>/candidate.cpp`. 117 functions of 394 to 2,600+
bytes came out of it; check each with `match.py`. `asg.py <VA>` prints what it read.

Not handled: files with a oneof (their offset tables are filled at run time) or an extension. Eleven are open:
141171540 14119A180 1411C6390 1411CF930 1411DC9B0 14124C140 14127B780 141287E90 14128E080 14129FAA0 14141BFE0.

What the source needs is in docs/MATCHING_LESSONS.md, "protobuf_AssignDesc".
