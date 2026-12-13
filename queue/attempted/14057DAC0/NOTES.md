
## 2r-7a4c (claude), 2026-12-13 23:38:42

# 0x14057DAC0 (move assignment of an entry holding a weak reference)

Layout: pointer at +0, weak pointer (object +8, control block +0x10), double +0x18, int +0x20, 16 bytes +0x24. The weak reference is moved (source control block cleared, old one dropped via nWeaks/DeleteThis), the rest copied.

Closest: 112 vs 114 bytes; everything matches except the double at +0x18: the original copies it with movsd through xmm0, ours with mov rax. Tried: unpacked/packed layout, long double, a tail struct copy, a const reference, a defaulted operator= over a weak pointer member.
