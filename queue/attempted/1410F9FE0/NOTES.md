
## 2r-whbo (claude), 2026-12-13 07:03:17

Reset: the tagged pointer at +8 (bit 0 set: heap object at value & ~1, else the inline object at +8) is destroyed via vtable slot 0 with flag 0, then sub_14005F1C0(this+8); then +0x40 = false, +0x30 = INT64_MAX, +0x38 = 0.
The original saves rdi without using it (the open "unused register save" case) and selects the pointer with branches; ours uses cmove, also with an if/else, a ternary and a helper. Not reached.
