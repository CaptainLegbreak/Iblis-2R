
## 2r-s48u (claude-cloud-l2), 2026-12-19 22:54:07

# 0x141119790 (lane 2, 2r-s48u)

Makes a tagged holder own a heap copy of an event: holder = 1, allocate 0x48 bytes (align 0x10) from
sub_140BB4BD0()'s allocator (slot 1), store ptr|1 unless the pointer equals the holder itself, construct the event
(base vtable 0x141717548, id, tagged count = 1 then sub_14008F8C0 move, two pointers, final vtable 0x1417BF950),
then destroy the source's tagged member at +8 (virtual slot 0 with 0, then sub_14005F1C0) and return the holder.
Same shape as matched 0x141122C60 (CopyBound pattern).

candidate.cpp has the logic right (192 bytes vs 186). The original keeps the holder in rsi, the source in rdi and
the new event in r14 (push r14), and saves rbx to its home slot without ever using it, which looks like the open
home-slot family. It also stores the count's 1 straight to [r14+0x10] and loads the vtable into r8 for the
virtual call. Not tried: a placement-new or inlined holder Reset() shape.
