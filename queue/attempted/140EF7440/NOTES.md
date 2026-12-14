
## 2r-8hy5 (claude), 2026-12-14 13:10:07

140EF7440: constructor with two inlined base constructors (vtable pairs B3F0/20E0, AFCB8/AE598, AF590/AE598),
same shape as 140EE62A0. Volatile members give the store order. Open: the original loads 0x1417AE598 twice
(two lea), because two different vtables were folded to that address at link time; our single symbol is CSE'd
into rdx, which moves the zero register from edx to r8d. Same folded vtable alias as 140EE62A0.
