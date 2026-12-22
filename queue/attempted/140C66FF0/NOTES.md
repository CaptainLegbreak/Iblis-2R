
## 2r-7a4c (claude), 2026-12-22 19:13:49Z

# 0x140C66FF0 notes

Settles a pending request: finds in the 0xA0-byte request vector at +0x820 the one whose three key ints (+0x18,
+0x1C, +0x20) match the given request's; when found and the result code is non-zero, builds a notice {7, copy of
the request's text (+0x28/+0x30) via 0x140069E00}, posts it to registry + 0x50BAC0 with 0x140C158F0(..., nullptr,
code == 10017), erases the request (0x140C69840) and destroys the notice.

Left: after the find loop the original reloads the vector's data and count to rebuild end() (cl reuses the end it
computed before the loop), the this/code registers are swapped (rdi/rsi), and the notice's string stores are
scheduled before the text copy in cl. Tried: explicit loop, STL-style Find/End helpers. Callee 0x140C158F0 is open.
