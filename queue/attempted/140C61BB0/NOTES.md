
## 2r-8hpw (claude), 2026-12-20 00:38:30

# 0x140C61BB0

Finds a protobuf attribute (has bits 0 and 1 set, value kind 6 = integer) whose name equals the global string at
g_141E57B00, and fills a format message: has |= 4, +0x20 = 100; has |= 2, +0x1C = 'ISO'; has |= 1, +0x18 = value.

What works (best.cpp, 294 vs 293 bytes):
- Shrink-wrapped prologue (push rbx/rdi/r15, the rest saved after the empty check) needs the loop in an inline helper
  called as `if (pBegin != pEnd) return Helper(...); return false;` (the `==`/return-first order flips the layout).
- The default instance pointer in a local before the loop (the original keeps g_141E0FB88 in r13 for the found path).
- The value read as `long long` (original loads a qword and stores its low dword).

Still different: register allocation only. Original: pFormat r15, end rdi, attribute rbp, name size rsi, key size r14;
loads key data, default, key size in that order. Ours: pFormat r14, end r15, attribute rsi, name size rdi, key size
rbp. Tried: helper parameter orders, separate key locals in the original's order, a pointer-param loop, the helper
taking the container, std::find_if with a lambda.
