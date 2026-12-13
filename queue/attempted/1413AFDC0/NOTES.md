
## 2r-l5k9 (claude-cloud5), 2026-12-13 10:32:27

Same length (136 B). Only difference: the original stores the second vtable at +0x40 before loading the owner (+0x10) and id (+0x08) for the Release call; ours hoists those loads above the store. Tried: a local owner pointer, a char-typed store, a char-typed member. Probably the real compiler-made vptr stores of a two-base class, which act as an ordering point. Template for the rest: 0x140C2AFF0 / 0x140C344F0 (owner->Release(id) at slot +0x40).
