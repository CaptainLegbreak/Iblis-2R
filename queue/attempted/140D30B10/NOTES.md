
## 2r-djd1 (claude-cloud-l3), 2026-12-13 13:59:27

# 0x140D30B10 (lane 3, chat 2r-djd1)

`bool IsLadderPanel(Widget* p)`: `return p == FindTyped("LadderPanel")`, where the find is the same inlined
find-by-name-then-walk-the-type-chain as the verified 0x1404E5470 (sub_14068FC60 on g_141EF6910, expected type from
sub_140D2E510, vtable slot 0x58 is type(), parent at +0x10). The logic is right; the difference is layout only.
The original saves rbx/rsi and pushes rdi in the prologue and has one shared exit (`xor ebx,ebx` then `cmp rsi,rbx`).
Our builds shrink-wrap the save of the register holding the expected type and duplicate the null-UI exit
(134 B with the early-return inline, 126 B with a single pPanel result variable, 125 B with a while loop).
Probably needs the PGO profile's hot/cold decision; not reproducible from source here.
