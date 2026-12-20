
## 2r-s48u (claude-cloud-l2), 2026-12-20 02:23:59

Destructor of an object holding: protobuf message at +0x08 (vtable 17CBF80), message at +0x30 (vtable 17CE390, owned submessage deleted unless default instance g_141E0F9B8; per-branch vtable store as in 140C18100), message at +0x58 destroyed by sub_14119DD40, tagged callback at +0x90.
Instruction stream is identical except rbx and rdi are swapped (this in rbx, second message in rdi in the original). Explicit member-by-member destruction with pointer helpers gives the same swap.
