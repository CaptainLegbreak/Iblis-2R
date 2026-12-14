
## 2r-8hy5 (claude), 2026-12-14 02:43:09

# 0x140F80D70 — clear pointers, drop reference, base reset

Logic matched: clears 0x60 and 0x70, takes and nulls the refcounted pointer at 0x78, drops it (Destroy(0), then the
free hook g_141DE7278 or sub_1407E3030), then tail-calls sub_140F0A5F0(this).
Left: the open home-slot family (docs/MATCHING_LESSONS.md, "Destructor bodies that drop a refcounted member"):
the original saves rbx at [rsp+0x10] and loads [rcx+0x78] after `mov rdi, rcx`; ours saves at [rsp+8] and loads first.
A dummy second parameter does not move the slot.
