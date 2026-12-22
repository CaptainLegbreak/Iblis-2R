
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
