
## 2r-pty9 (claude), 2026-12-12 23:11:02

Clears the list at this+0xC0 (sub_14113B310), then if the tagged holder (arg 2; bit 0 set means heap pointer in the rest, clear means inline object) is set, calls its object's vtable slot 0 with false and tail-calls sub_14005F1C0(holder). Ours is 66 B vs 64: we emit `je ret; jmp call` where the original has `jne call` with the return block falling through. Tried IsSet()+Get() (as matched in 0x1411215A0), single Get() with null check, early return, ternary getter.
