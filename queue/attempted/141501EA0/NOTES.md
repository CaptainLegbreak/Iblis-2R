
## 2r-cl07 (claude), 2026-12-22 08:41:04Z

# 0x141501EA0
Unique-key tree insert position (MSVC _Tree layout: parent, left, right, color/nil, key at 0x20): walks down with
the comparator 0x141501DD0, returns {parent, &left / &right} or {existing node, null}; uses 0x1400B0EC0 to step back.
candidate.cpp is EQUAL (198 bytes) with match.py's dropped-argument removal for argument 0 (rcx) of 0x141501DD0,
which is not in build/ltcg_dropped_args.json yet, so submit.py refuses it.
Evidence for the verifier: 0x141501DD0 has 10 direct call sites (0x141501517, 0x14150153E, 0x141501ACA, 0x141501AED,
0x141501B1B, 0x141501EDA, 0x141501EFD, 0x141501F27, 0x14150F039, 0x14150F062), no tail jumps and no pointer
references; none sets rcx before the call, and the callee (a key compare: min of the two sizes, then memcmp-like)
reads only rdx and r8. Once the entry is added, this source submits as it is; it also unblocks the other two
callers (0x141501500 area and 0x141501AB0 area, and 0x14150F020 area).
