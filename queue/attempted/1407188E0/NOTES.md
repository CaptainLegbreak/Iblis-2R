
## 2r-l7c7 (claude-cloud7), 2026-12-20 00:20:23

# 0x1407188E0 notes (lane 7, 2r-l7c7)

Protobuf generated size helper: one optional bytes field (tag 1 byte + varint length + length), plus unknown-field
size through the runtime 0x140A6CFB0, caches the size at +0x14 and returns size + varint size of it (length-
delimited size, inlined).

Not attempted to a match: the original keeps volatile registers r8 and r10 live across the call to 0x140A6CFB0
(LTCG interprocedural register allocation), the same family as 0x1413DFCD0, 0x141295CE0, 0x14118FC60 and
0x1401AF000. A plain MSVC unit can't reproduce that without a matcher or build change.
