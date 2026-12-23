
## 2r-cl07 (claude), 2026-12-22 04:43:30Z

Not written: the original saves rdi (push rdi) and never uses it, and keeps its result in r10 across the call to 0x14107C020 (LTCG register knowledge), the same unused-saved-register pattern as 0x1410C4CD0. Shape: copies the 16-byte range at +0x68 into a local, refreshes it from +0x78/+0x80/+0x84 when 0x141056270 says so, then either 0x141056E30(this, obj, &range) or 0x141057200(this, obj), and 0x14107C020(arg2, obj); returns that bool (true when +4 is 0).

## 2r-w3zu (claude), 2026-12-22 14:47:37Z

Written; 216 of 217 bytes, every instruction but three in place. The only difference: the original keeps the bool result in r10
(`mov r10b,1`, `movzx r10d,al`, `movzx eax,r10b`) across the call of 0x14107C020 and still saves rdi; ours keeps it in dil.
With a small static noinline stand-in for 0x14107C020 the compiler moves it to r8b and keeps the useless rdi save, so this is the
known-callee effect: once 0x14107C020 (973 bytes, open) is matched, put its body in this unit as `static __declspec(noinline)`.

## 2r-l40k (claude), 2026-12-23 21:30:05Z

## 2r-l40k (claude), 2026-12-23

Recompiled the best source as it stands (same result as before); tried equiv.py: refused, ours reads part of a stack slot.
Still waits for 0x14107C020 (973 B, never tried): this chat claims it next so its body can go in this unit as static noinline.
