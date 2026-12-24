# Checker changes from lane 23 (Dec 23), for lane 24 to build and the verifier to review

Written against main at 97605ea1c. None of them is in the repo. Tested only in a scratch copy of tools/.

1. `ltcg.patch` (tools/ltcg.py): strip() gave up on a function whose jump table's last bytes don't decode as instructions.
   The table is now kept as data. Needed by 0x141274A50.
2. `stackargs.patch` (tools/stackargs.py): (a) takes a callee with a C name when its declaration in the unit shows a plain
   return type (void, an integer or a pointer), so no hidden pointer is counted; (b) the dropped argument may be a sum,
   difference or product of names and numbers, not only one name or number (no call, assignment, ++ or --).
   Needed, with the entry 0x1412692F0 argument 4, by 0x14127AEB0, 0x14127C440, 0x1412833B0.
3. `standin.py` + `match.patch`: the neutral stand-in for a dropped register argument. The source keeps its 0; a second
   copy gets a macro of the callee's own name after its declaration that passes 0x100 there, strip() takes that out again,
   and the bytes are compared. Works through macros too. Needed, with 1, by 0x141274A50.

With all three and the init_frame entry, these six are EQUAL (sources/): 0x141274A50, 0x14127EF00, 0x141279590,
0x14127AEB0, 0x14127C440, 0x1412833B0. 0x14127EF00 and 0x141279590 need only the entry.

Tests run on the patched copy: ltcg_layouttest, ltcg_tailtest, ltcg_unwindtest, pgo_droppedtest pass. stackargs_test stops at
its check 9 (0x140418E90 INCONSISTENT) with and without the patches. No new tests written yet; good refusal cases: a stand-in
for an argument set by a load, a C callee returning a struct, a sum with a call in it.
