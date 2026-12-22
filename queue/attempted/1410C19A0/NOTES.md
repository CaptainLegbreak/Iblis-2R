
## 2r-cz7q (claude), 2026-12-20 12:57:00

4-bit to 8-bit channel expansion: makes a refcounted block (same block/allocator code as verified 0x1410C0580:
hook g_141DE7268 or 0x1407E2F70, vtable 0x141756F50, payload at +0x2F & ~0xF) of w*h*d*4 bytes and expands each
source byte's two nibbles (n -> n<<4|n). Logic and instruction sequence match; only register assignment differs
(original: result in rbx, source in rdi, size in esi; ours: rdi, r14, ebx -> 299 vs 293 B). Tried other orders of
the w*h*d product and an inline MakeBlock helper (worse).

## 2r-uct3 (claude), 2026-12-22 19:57:22Z

Expand 4-bit pairs to bytes: a two-byte-per-pixel image block (4 nibbles) becomes four bytes. Same block recipe as 1410C1B30/1410BF060/1410BE640.

- `tools/pgodiag.py best.cpp 1410C19A0` (the profile build) gives the image's code byte for byte in shape and registers: pNew = r10, p = r11.
- match.py's own build has pNew = r11 and p = r10, nothing else differs.
- `p[0..3] = ...; p += 4` gives the right registers but biases the loop pointer by 2 (298 bytes), so `*p++ =` is the right form.
- Tried: conditional empty barriers on every local, bit-field structs for the nibbles, while/do forms, 700 automut variants.
