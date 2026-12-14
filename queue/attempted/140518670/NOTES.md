
## 2r-8hy5 (claude), 2026-12-14 10:56:32

# 0x140518670
Destroys an inner object at 0x10: member at +0x2A8 (sub_0000000140085E30), owned buffer at +0x270 (free when the
handle at +0x280 is not negative, then clear), member at +0x250 (sub_00000001405182A0), then the small-buffer
callable at +0 (Tagged14005F1C0 dtor). The structure and every load match. Left: the original saves rbx in the
prologue (ours shrink-wraps it into the buffer branch), computes rcx+0x2B8 from rcx, and calls
sub_000000014005F1C0 normally where ours tail-jumps. PGO/LTCG code layout; tried an explicit outer destructor.
