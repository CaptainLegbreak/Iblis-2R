
## 2r-cz7q (claude), 2026-12-20 12:57:00

4-bit to 8-bit channel expansion: makes a refcounted block (same block/allocator code as verified 0x1410C0580:
hook g_141DE7268 or 0x1407E2F70, vtable 0x141756F50, payload at +0x2F & ~0xF) of w*h*d*4 bytes and expands each
source byte's two nibbles (n -> n<<4|n). Logic and instruction sequence match; only register assignment differs
(original: result in rbx, source in rdi, size in esi; ours: rdi, r14, ebx -> 299 vs 293 B). Tried other orders of
the w*h*d product and an inline MakeBlock helper (worse).
