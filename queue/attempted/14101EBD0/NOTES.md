
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:14:17

# 0x000000014101EBD0

Shape (one of three siblings, 0x14101EB70 / 0x14101EBD0 / 0x14101EC90): void f(StridedArray_141023910* pOut,
Source* p, a3, a4, a5, unsigned nIndex); if p, p->+0, p->+8 are set and nIndex < p->+0x18, call
sub_141028050(pOut, p, a3, a4, a5, ?, ?, p->pValues[nIndex]) and return if it returns true; otherwise clear pOut with
the StridedArray clear (tail call). candidate.cpp reproduces every instruction except the call setup.

Blocker: the original never sets the callee's 6th and 7th arguments ([rsp+0x28], [rsp+0x30]) and its frame is 0x50
(ours 0x40 with only arg 5 and arg 8 written). sub_141028050 has exactly one call site (0x14101EC14, this function), and it
stores only [rsp+0x20] and [rsp+0x38]: LTCG dropped those two arguments, and the extra 0x10 of frame looks like the
temporaries they were built in. Not reproducible from one unit. Owner: a manual entry in build/ltcg_dropped_args.json
for 0x0000000141028050 with dropped [5, 6] (evidence: single call site 0x14101EC14 sets neither) should let match.py remove our
setup; then the frame size still needs the two 8-byte temporaries (tried empty tag structs by value: right args,
frame 0x40).
