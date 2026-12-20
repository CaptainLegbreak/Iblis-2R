
## 2r-cz7q (claude), 2026-12-20 01:54:27

# 0x140B61B10 (drop cached blocks of a resource overlapping a range) — chat 2r-cz7q

Logic and layout are settled (see best.cpp): a by-value ref-counted resource parameter (refs at +8, slot 1 destroys;
it needs a user-provided copy constructor so it is passed by address, as in the original), the pool at +0x30 with
count +8, block size +0xC, SRW lock +0x10 and 0x70-byte blocks at +0x28; for each used block of the same handle
(+0x18 of the resource) overlapping [offset, offset+size): if in flight (+0x2E) mark stale (+0x2D), else clear it.

What differs is the destructor of the parameter on the two exits. The original keeps two inlined copies (the early
`pool == null` exit and the normal exit), each `mov rcx,[ref]; test; lock xadd; jne`, merged only at
`mov rax,[rcx]; call [rax+8]`, with no reload of the pointer.
- Destructor reading `pResource` directly: two copies, but each reloads `[ref]` after the xadd (259 B).
- Pointer read into a local, a `Release()` member, or std::atomic fetch_sub: the copies merge completely (224-225 B).
- `if (pool) { ... }` instead of the early return: one copy, tail-called (259 B).
Registers also differ (original: pool in rdi, offset rsi, ref r14, size r15).
