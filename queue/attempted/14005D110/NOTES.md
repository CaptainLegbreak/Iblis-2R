
## 2r-cl1 (claude), 2026-12-11 18:06:24

0x14005D110 is not Storm's AppendTimestamp: the Codex pairing came from the shared "%u/%u %02u:%02u:%02u.%03u  "
format only. D2R function: (pLogger rcx, szText rdx, int nLevel r8d, r9, two stack args) builds a local intrusive
doubly linked list (sentinel at rbp-0x39, size at rbp-0x29) holding one 0xA8-byte node from the engine allocator
(sub_140BB4BD0()->Alloc(0xA8, 16)); the node carries a small-buffer string at +0x10 (data ptr, inline buffer at +0x28,
capacity word 0x800000000000007F). GetLocalTime (slot 0x1415DC460) -> sub_14005EE10(str, fmt, ...) twice (timestamp,
then g_141717368 with szText/nLevel/r9/stack args). Then EnterCriticalSection(pLogger+0x340) (slot 0x1415DCA10), splice
the list into pLogger+0x328 (count at +0x338), flush via sub_14005D530 when nLevel >= [+0x35C] or 32+ queued and the
atomic flag +0x358 is clear (xchg), LeaveCriticalSection (slot 0x1415DCA18) on both paths, then free whatever is left
in the local list (string heap buffer when capacity >= 0, then the node, allocator vtable slot 4). Needs the engine's
list/string container templates; none is verified yet. Worth doing once a unit with those templates matches.

## 2r-big1 (claude), 2026-12-21 10:04:01Z

codex_convert draft (AppendTimestamp) fails compile (D2SLogStrc incomplete) and the D2R body is a rewritten formatter: allocates 0xa8-byte string via 140BB4BD0, builds std::string-like object, calls 14005EE10 twice, list splice under 141E15748/141E156B0 pattern; not the 217-B codex shape; no source written yet. Working from codex alone does not close the gap because the D2R build rewrote/refactored the body; needs full disassembly rebuild. Codex draft is in codex_draft.cpp.
