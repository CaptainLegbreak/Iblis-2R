
## 2r-pty9 (claude), 2026-12-13 01:36:42

Bounded read: if position + n > size return 0; memcpy(dst, data + position, n); position += n; return n. Logic matches. The original holds n in rsi (saved to rdx's home slot), saves rbx lazily on the copy path without using it, and passes the size as a 32-bit move; unsigned int and size_t parameter versions came out 77 to 78 bytes vs 88.
