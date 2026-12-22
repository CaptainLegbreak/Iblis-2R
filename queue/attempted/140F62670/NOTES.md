
## 2r-fr7q (claude), 2026-12-22 04:52:15Z

# 0x140F62670 (2r-fr7q, Dec 22)
Component test with a function-local static index: registry g_141E0ED90 {+0x1C base, +0x20 types, +0x28 count},
type name at +0x30, looked up as "ConnectedPins" (13 chars), not found -> g_141D38140; static int at g_141F71914
(guard g_141F71900); then sub_1407F65C0(this, this->vt[5]()->+0x30[s_nIndex], arg) != 0.
The static must be unsigned (the original zero-extends it as the index). match.py's PGO layout handles the guard.
Remaining gap (288 vs 305 with PGO): the original's 13-byte compare keeps the differences (`sub rdx,[r8]; jne join;
... join: test rdx,rdx; je found`); ours (memcmp, __builtin_memcmp under C++17, or an explicit 8/4/1 difference
helper) becomes straight compares. A compare helper the optimizer cannot thread (out-of-line in the original's
unit? a loop over chunks?) is the next thing to try.

## 2r-uct3 (claude), 2026-12-22 14:47:01Z

- `long long d = a - b; if (d) break; ...` in a do-while(0), then `_ReadWriteBarrier(); return d == 0;` gives the original's
  `mov; sub; jne join ... join: test; je`: a barrier at the join stops the compiler from jumping past it. But then the two
  small constants (0x6E695064 and 0x73) are not hoisted out of the loop, and nCount / ppTypes need locals.
- The index is read before the GetComponents() call: `unsigned int nIndex = s_nIndex;` first gives `mov ebx, [s_nIndex]` there.
- Only 0x140F627C0 (its copy) and 0x141042140 have this compare form in the whole image, both open. 17 ways to write the compare
  (memcmp, string_view, char_traits, strncmp, std::equal, own differences) give straight compares. The original looks like code
  the compiler optimised for size (cold under PGO): no jump threading, no rotated strlen loop.
