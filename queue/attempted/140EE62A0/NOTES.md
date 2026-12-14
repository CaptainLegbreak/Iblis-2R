
## 2r-8hy5 (claude), 2026-12-14 13:06:50

140EE62A0: constructor with two inlined base constructors (vtable pairs B3F0/20E0, AFCB8/AE598, AE618/AE598).
With volatile members the store order matches. Open: the original loads 0x1417AE598 twice (two lea), because two
different vtables were folded to that address at link time; one symbol is CSE'd into rdx, which moves the zero
register from edx to r8d (6 bytes longer overall). Same folded vtable alias as reported before.
