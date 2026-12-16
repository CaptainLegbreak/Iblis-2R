
## 2r-f08o (claude), 2026-12-16 14:11:01

# 0x140DB1410

Tool blocker first: the function is really 0xF1 (241) bytes, 0x140DB1410..0x140DB1501, in four .pdata entries:
0x1410 root, 0x144D chained to 0x1410, 0x14A3 chained to 0x14DE (a later entry), 0x14DE chained to 0x1410.
`Image.unwind_chain` walks forward and stops at 0x14A3 because its parent (0x14DE) is not yet a member, so
match.py expects 147 bytes and no candidate can ever be EQUAL. `build/functions.json` already lists 0x14A3 and
0x14DE as fragments of 0x140DB1410. Needs an owner-side fix in tools/common.py (collect members to a fixpoint).

Shape (from the image past the listed size): `int f(Node* p, float a, float b, float c, int n)`:
p->f68 = a; p->f64 = clamp b to [0,1]; p->f6C = clamp c to [-1,1]; p->n70 = clamp n to [0,256];
then for i < p->n_E8, p->apChildren[i] (inline array at +0xF0) ->vslot 9 (a, b, c, n) with the unclamped
args; return 0.

Exact forms the image uses (minss/maxss operand order and cmovns): b is `Max(Min(b, 1), 0)`, c is
`Min(Max(c, -1), 1)` with `Min(a,b) = b < a ? b : a`, `Max(a,b) = a < b ? b : a` by value, and the int is
`Min(n >= 0 ? n : 0, 0x100)` (`Max(n,0)` gives cmovs, `Max(0,n)` cmovg). candidate.cpp gets 241 bytes with the
same instructions and registers in the prologue; the remaining diff is scheduling only: the image loads
`mov ecx,0x100` and computes the int clamp early, interleaved with the float clamps, and stores in the order
+0x68, +0x70, +0x6C, +0x64 through rsi; ours computes the int last and stores +0x68, +0x6C, +0x64 through rcx,
then +0x70. Tried all six store orders after fA (only b,c,n keeps 241 bytes and the 4-xmm frame; the others
drop to 226 bytes with a 3-xmm frame), locals computed before the stores, if-statement int clamps, macros
(give comiss branches), const-ref std::min/max (go through memory).
