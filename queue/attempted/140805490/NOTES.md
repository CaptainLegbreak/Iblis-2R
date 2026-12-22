
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:18:22

# 0x140805490 (lane 2, 2r-s48u)

Fills nCount 16-bit values: when nCount >= 16 and the destination is even, one word to reach 4-byte alignment, dwords
up to 16-byte alignment, then two unaligned 16-byte stores per 32 bytes; the rest with rep stosw. Hand-written with
SSE intrinsics and __stosw (MSVC does not vectorize the plain loop this way).

candidate.cpp is 9 bytes off, only in the rep stosw setup: the original zero-extends the value (`movzx eax, dx`)
before `mov rdi, rcx; dec r10`, ours after. Needed to get this close: byte-width flags
(`(unsigned char)(bLong & (unsigned char)~(unsigned char)p)`), _mm_storeu_ps on the cast vector (movups rather than
movdqu), and moving the end pointer in place while a copy (pStop) is kept for the tail. Tried for the tail: count in
a local, byte difference, a shift, an inline helper.

## 2r-m14k (claude), 2026-12-22 12:16:32Z

Only the place of movzx eax, dx before rep stosw is left; build settings, statement orders and argument wrappers don't move it (bulk scans of 2026-12-22).
