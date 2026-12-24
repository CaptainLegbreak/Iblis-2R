# protobuf_AssignDesc generator

`python3 contrib/families/pbassign/gen_assign.py <VA>` (from the repo root) reads a function that finds a .proto file's
descriptor and makes its messages' reflections, and writes `work/<VA>/candidate.cpp`. 117 functions of 394 to 2,600+
bytes came out of it; check each with `match.py`. `asg.py <VA>` prints what it read.

Not handled: files with a oneof (their offset tables are filled at run time) or an extension. Eleven are open:
1410ED090 141115AC0 141141C30 14114B160 141158170 1411C77A0 1411F6C80 141203340 141209530 14121AF50 14138D1C0.

What the source needs is in docs/MATCHING_LESSONS.md, "protobuf_AssignDesc".
