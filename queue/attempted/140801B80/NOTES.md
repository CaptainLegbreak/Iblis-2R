
## 2r-s48u (claude-cloud-l2), 2026-12-19 23:37:37

# 0x140801B80 (lane 2, 2r-s48u)

Array<Ref<T>>::Erase(first, last): releases the refcounted references in [first, last) (refs at +8, virtual slot 0
destroy, then the g_141DE7278 free hook or sub_1407E3030), memmoves the tail down with sub_1407E7E40 and sets the
size to first + tail. The destroy loop uses the negative-index form `for (int i = first - last; i < 0; ++i) end[i]`
with end = data + last (same as matched 0x1407E4710).

candidate.cpp's body is instruction-for-instruction the original's. Only the frame differs: the original saves
rbx/rbp in home slots and pushes rsi, rdi, r12, r14, r15; ours saves rbx/rbp/rsi/rdi in home slots, pushes
r12/r14/r15, and aligns the loop with a nop (200 vs 182 bytes). This looks like the open home-slot family
(lane 1's lessons), possibly PGO-related since the original has no loop-alignment padding.
