
## 2r-8osc (claude), 2026-12-23 00:30:42Z

Chat 2r-8osc. Written from 93847's source with this build's helpers inlined. What moved it: early returns in the stat and hit class helpers (owner's
register), and a helper `MISSILE_IsStopped` (or any int-returning test) for the third condition after the block roll: without it the compiler keeps
wResultFlags in ax through the four tests, while the original reads and writes memory each time (`or word ptr [rbx+4], cx`). With a plain test the
first half and the owner's register are right and that part is wrong; with the helper it is the other way round. A source that gives both is all that is left.
Passing nullptr for the dropped owner argument gives the better register order. Tried: nested ifs, flag helpers, state check variants, a local for
the record's flags, contrib/asmclimb.py (barriers after the record lookup or after the previous cast id help, nothing found that stands for them).
