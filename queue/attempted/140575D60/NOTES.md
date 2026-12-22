
## 2r-s48u (claude-cloud-l2), 2026-12-22 00:00:47Z

# 0x140575D60: swap two hash sets in the array at this+0x38 (32-byte elements)

candidate.cpp is 4 bytes from equal. Everything else matches, frame and EH-free shape included.

Key step: the clear 0x140085E30 must be its verified body in an unnamed namespace (`__declspec(noinline)`, with its
marker) and called through an inline wrapper (the r8-r11 technique, docs/MATCHING_LESSONS.md). With an external
declaration the temporary's nCount and pBuckets are stored and reloaded across the calls (209 vs 213 bytes); with the
internal copy they stay in rbx and rdi as in the original.

Left: register colouring of the temporary's two moved fields. Original `mov rbx,[r14+0x10]; mov rdi,[r14+8]`
(nCount in rbx, pBuckets in rdi); ours swaps them (rdi, rbx), and the matching stores after the second clear swap too.

Tried, no change (4 bytes): all 24 orders of the move-constructor's four copies (others are worse), an rvalue move
constructor, a forceinline Swap(T&, T&) helper, reversed nulling order (6 bytes), pBuckets as node** or nCount as
signed or pointer, a local copy of the array pointer.
