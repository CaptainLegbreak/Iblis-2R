
## 2r-8hy5 (claude), 2026-12-14 00:41:15

# 0x140167190: function-local static registry (guard g_141F8A140, object g_141F8A118, atexit thunk 0x1415B0D70)

Shape: thread-safe static of a 0x28-byte object (bool + four zeroed pointers) with a destructor, returning its address.
match.py's PGO layout handles the guard, but our compiler drops the zero stores entirely: every form tried
(member-init list, body assignments, two 16-byte member structs, default member initialisers, __forceinline ctor,
volatile bool, memset intrinsic) compiles to header/atexit/footer with no stores, because the object lives in
zero-filled .bss. The original keeps `mov byte [s],0` and two `movdqu` zero stores (LTCG/PGO build).
Ours is 89 bytes after the PGO layout, the original 118; the only difference is the 29 bytes of zero stores.
Candidate source kept in candidate.cpp (memset variant).
