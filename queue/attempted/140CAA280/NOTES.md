
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:34:55

Recursive child search: first child (ppChildren +0x58, count u64 +0x60, int index) whose type chain (vtable slot 11 GetType, base link +0x10) contains the descriptor from sub_140D0F660 (called before the virtual call); otherwise recurse into ppChildren[i] (reloaded). Loop exits as soon as something is found.
Instructions match except register allocation (original: node in r14, index in ebp; ours rbp/r14d) and one branch target: for a null child the original re-reads ppChildren before the recursive call, MSVC reuses the loaded array pointer.
