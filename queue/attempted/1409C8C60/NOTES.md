
## 2r-l40k (claude), 2026-12-24 08:07:43Z

# 0x1409C8C60: swap of the global 0x58-byte array g_0000000141E532A0 with another

best.cpp is the whole function, 6 diff lines from EQUAL, all scheduling:
- the original materialises `lea rax, &g` once before the `cmp` and builds both cmova picks (small, large) from rax;
  ours puts `lea r15` straight in and the `mov rax, [rsi+0x10]` load moves up. A `nop` padding differs once.

What it took to get here:
- pointer parameters for the inline swap (`SwapArrays(&g, pOther)`), which fixed the capacity bit-field swap order;
- the capacity word read through a union as `long long` for the owned tests (`test rdx,rdx; js` / `cmp [..],0; jl`);
- the allocator slot read into a local function pointer (`call r9` form);
- small/large picked with two reference ternaries on `b.nCount > a.nCount` (if/swap forms are far worse).

Tried with no gain: bool for the condition, `<` form, order of the two ternaries, if-swap, asmclimb (420 s),
vecgen vanish (all kinds).
