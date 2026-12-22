
## 2r-7a4c (claude), 2026-12-22 07:30:46Z

# 1407E4EC0 — unescape a shared narrow string in place (escape map g_141DE7930), then fix the length

Status: same size (283). Layout matches: the string data (refcount at 0x08, length:30 + flags at 0x10,
inline text or heap pointer in the same slot at 0x20), the copy-on-write call 1407E4FE0, the
zero-padding loop (`for (int i = 1; i < nExtra; ++i)` gives the original's `lea edx,[rax-1]` /
`sub rdx,1` counter) and the bitfield-style length write all match.

What's left is the escape loop: the original increments the read pointer at the top and again in the
escape branch, keeps the table in rdi (saved/restored around the loop) and does `cmove edx,r10d`.
Ours merges both increments into `add r9, 1|2` and keeps the table in r11.
Tried: while/for forms, post-increment reads, an unsigned char reader, `if (!nOut) nOut = n`,
a char table. None split the increments.
