
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:29:15Z

# 0x140BCF210 (lane 2, chat 2r-s48u)
SSO string insert (bit 0 of word 0 = inline form; 23-byte buffer at +8, room byte at +0x1F; long form ptr/size/cap at +8/+0x10/+0x14).
candidate.cpp (v0) is instruction-for-instruction the same as the image except register choice:
image keeps 23 in ebp, size in esi, new size in r14 and leaves rdi unused; ours keeps 23 in esi, size in edi, new size in ebp
and leaves r14 unused (same pushes). 214 vs 218 bytes from the REX prefixes only.
Tried: member accessors (Data/Size/Capacity/SetSize), inline SetSize helper, reordered branch assignments, named tail length: none moved the allocation.
Register-only blocker, released.
