
## 2r-l37k (claude), 2026-12-24 08:57:24Z

# 0x140534090 flat map find-or-insert by 64-bit key: block layout left (2r-l37k)

candidate.cpp: lower bound over 24-byte entries (key, object, ref count), `pLow + (pHigh - pLow) / 2` (gives the image's
/48 magic), append a zeroed entry at the end (growing with 0x1405345A0), or when the key is smaller than the found one,
open a hole with 0x140535090 (a member: rcx = array, rdx = the returned pair) and construct or move-assign an empty
entry there (the move-assign releases the old reference: _Decref through vtable +0x10 and +0x18). Returns
data + index. The returned pair struct is given a third member so the frame is 0x40 as in the image.

Left: with an empty map our compiler jumps straight from the loop guard to the append (begin == end proves the end
test), while the image falls through to `cmp r8, rbp` first, keeps end in rbp only for the loop, the magic in r14 and the
key in rbx, and reloads the key through r11 for the "smaller" test. Tried: the loop written inline and as a helper (by
value, by const ref, for(;;)), `key > mid` the other way, the end test recomputed from p (no threading then, but the
end is recomputed too: 416 bytes), the append last.
