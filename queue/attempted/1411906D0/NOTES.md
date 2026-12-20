
## 2r-l7c7 (claude-cloud7), 2026-12-20 00:47:37

# 0x1411906D0 notes (lane 7, 2r-l7c7)

Protobuf generated size helper (has-bits, varint field sizes, unknown-field size through the runtime
0x140A6CFB0, a nested size through 0x140A6BCC0, cached size at +0x14, returns size plus its varint length).

Not attempted to a match: the original keeps volatile registers r8 and r10 live across the runtime call(s)
(LTCG interprocedural register allocation), the same family as 0x1413DFCD0, 0x141295CE0, 0x14118FC60,
0x1401AF000 and 0x1407188E0. A plain MSVC unit can't reproduce that without a matcher or build change.
