# The compiler switch /GA ("optimize for a Windows application"), lane 14, Dec 23

What it does: tells the compiler that the code goes into an .exe, so its thread-local block is number 0. Thread-local variables, and with them the guard
of every function-local static, are read as `mov rax, gs:[0x58]; mov rcx, [rax]` instead of through `_tls_index`. The image has that everywhere.
tools/pgo.py makes it out of the longer form today, and can't where the guard stands in a loop or the instructions around it moved.
It's a documented switch of the same compiler; nothing in the comparison changes. Not on main: lane 24 puts it on a branch, the verifier reviews, the coordinator decides.

## Recorded functions with a guard, compared again with the switch on
1,315 recorded functions, one run each at 09:00 to 09:11 UTC: **1,303 give the same result as with the tools on main** (1,260 EQUAL; 39 INCONSISTENT and 4 DIFF, the same 43 also without the switch).
**12 change from EQUAL to DIFF:** 1404CCCF0 1404E3A60 1404E3F20 1404E4320 14051DDC0 140520030 140523150 140523380 140600F10 14086E560 14086FB00 1407FEDC0.
Results: recorded.txt (switch on), recorded-changed-main.txt (the 55 that weren't EQUAL, on main).

What changes, by kind:
- `meta_factory::type` functions with two guards (1404E3A60 1404E3F20 1404E4320 14086E560 14086FB00 1407FEDC0): 6 bytes, `mov eax,[rbx]` stands after a store and the original has it before.
- `Registry::Assure` (1404CCCF0 14051DDC0 140520030 140523150 140523380): 13 bytes, other registers.
- 140600F10: tools/pgo.py moves the initialiser and then marks the epoch wrongly; that looks like a fault in the pass, not in the code.
So the switch isn't right for every unit. My suggestion: a line per unit, like `// iblis: eh:sc`, and not a change to the project's flags.
Why both forms occur in one image: probably because the link of an .exe knows the block's number anyway, and folds it late (inferred).

## What it frees
Sources ready, EQUAL with it: the 38 lookup tables in ../static-maps/ (in the repo docs/handoff/lane14/static-maps/), 1400CBE80.cpp and 140111680.cpp here.
Equal bytes, but the source on the board (queue/attempted/VA/best.cpp) must be cleaned first:
- 0x140C3F850: 3 old `iblis: differs` lines, and g_0000000141998D18 has a recorded type (IAllocator_0000000141527E90).
- 0x140EF8770: 1 `iblis: differs` line, and three helpers have other recorded prototypes (0x140EF5DB0, 0x1407854A0, 0x140EF8190).
- 0x140CC94D0: a volatile write in the target (line 117, 0x141DEBBA8), which isn't allowed, and three globals with other recorded types.
- 0x141203340: a barrier in a helper of its own, which isn't allowed (it was taken back for it), and recorded names to use.

## The exact commands
    mkdir -p /home/claude/v/root2/build && cd /home/claude/v/root2
    for f in $(ls -A /home/claude/iblis-2r); do [ $f = tools ] || [ $f = build ] || ln -s /home/claude/iblis-2r/$f $f; done
    cp -r /home/claude/iblis-2r/tools tools
    for f in $(ls -A /home/claude/iblis-2r/build); do ln -s /home/claude/iblis-2r/build/$f build/$f; done
    rm build/config.json
    python3 -c "s=open('/home/claude/iblis-2r/build/config.json').read(); t=s.replace('\"/GS\",','\"/GS\",\n   \"/GA\",',1); assert s!=t; open('build/config.json','w').write(t)"
One function:    env -u TMPDIR python3 tools/match.py 0xVA --src FILE --scratch      (m2 VA does it for work/VA/candidate.cpp)
Several files:   m2all FILE...        A list:   m2va LIST     (lines "VA SOURCE", four at a time)
The list of recorded ones: every caller of _Init_thread_header (0x1414DFC8C) with a queue/matched/VA/candidate.cpp; recorded.txt has the result for each.
