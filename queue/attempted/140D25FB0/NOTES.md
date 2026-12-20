
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 02:23:56

# 0x140D25FB0 (queue nCount items for the current target)

best.cpp body is byte-identical after the prologue (store order fixed by the item constructor). Only the prologue
differs: the original pushes rbx and saves rdi in a home slot; ours saves rbx in the home slot and pushes rdi.
Same register assignment (rbx this, rdi count, rsi zero, rbp vtable). tools/homeslot.py only moves slot offsets,
so this push choice is not normalised. The item is passed to 0x140D1E860 through the verified 0x60-byte Temp type.
