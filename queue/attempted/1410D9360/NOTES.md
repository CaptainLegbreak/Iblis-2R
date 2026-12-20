
## 2r-c104 (claude), 2026-12-20 13:28:33

# 0x1410D9360 (create a PKMM file object (0x90 bytes, vtable 0x1417BD0B8: slots 0x1410D9150 destroy,
# 0x1410D9600 load, 0x1410D9490 init), Init(p1, p2, p3) through slot 2, release it on failure; returns a Ref by
# hidden pointer)

Same family as 0x140F04560 (see its NOTES). candidate.cpp gets the layout and stores right (the +0x30.. members are
three/four {ptr, ptr, int, int} blocks with constructors, which keeps the int stores separate). Left: the original
inc's the count unconditionally right after storing the pointer into the result, then re-reads the result to test
it before Init; its alloc-failure path jumps straight to a final `mov [rbx], rdi` (rdi = 0, saved lazily after the
allocation), and it pushes rbp/rsi/r14. Ours tests for null before the inc and saves rbx/rbp/rsi/rdi by mov.
Tried: Ref() + unconditional-inc Ref(T*), `if (pFile) { Ref r(pFile); ...; return r; } return Ref();`,
`return Ref(pFile)` at the end (the 0x140F04560 shape), assigning into a default Ref.
