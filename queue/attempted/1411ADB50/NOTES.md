
## 2r-l7c7 (claude-cloud7), 2026-12-21 23:46:50Z

# 0x1411ADB50 (2r-l7c7, 2026-12-21)

WriteMessageNoVirtualToArray for field 110 (LTCG folded the field number: the tag is written as the constant word 0x06F2 and rcx is never read) with the sub-message's serializer inlined: string field 1 (+0x18, 0x140713C40), fixed32 field 2 (+0x50, 0x140A6C720), repeated message field 3 (+0x20/+0x28, 0x1411ACBE0), repeated message field 6 (+0x38/+0x40, 0x14118E480), then unknown fields. candidate.cpp has all of it, built from the verified 0x14118E480 and 0x1411D7950 sources.

Left: only the cached-size varint after the tag. The original keeps the target in r8 and writes `[r8+2]` / `add r8,3`, passing r8+2 to the varint fallback only on the slow path; ours materialises r8+2 in rdx first. Tried the size read before the tag and the tag bytes written directly; no change.
