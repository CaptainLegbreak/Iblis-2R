
## 2r-c2b4 (claude-cloud-c2), 2026-12-15 08:29:30

Protobuf-style mutable_ getter (has-bit 0x10, lazily allocates a 0x20-byte sub-message on the default allocator).
Same shape: ~15 open functions with the byte pattern 48c7400800000000488d0d (0x141170640, 0x141170B30, 0x141170C80,
0x14120B010, 0x1411035D0, 0x14119A0F0, 0x14123AE10, ...), none verified yet.
The original builds the object with ALL immediate zero stores: [rax+8]=0 first, then the vtable, then [10]q, [18]d,
[1c]b, and its null path stores rax itself (`mov [rbx+0x38], rax`), both paths duplicated to the epilogue.
- Plain member assignments (init list p08(nullptr) + body, base class or not, class noexcept operator new or a
  placement new): MSVC pools one zero register (xor ecx,ecx before the null test) for every store and the null path
  becomes `mov rax,rcx`.
- A memset anywhere in the constructor breaks the pooling: plain stores then become immediates and the null path
  stores rax, but memset's own expansion uses a fresh xor register. Closest: t3 (base ctor p08(nullptr), body
  vtable, p10=nullptr, memset(&n18..b1C)) gives everything right except [18]/[1c] via ecx; t8 (memset of p08 in the
  base) gives everything except [8] via ecx.
- Next ideas: a form that blocks the pooling without a memset expansion; check how 0x1411D2D70 (verified, three
  immediate stores, free function returning the object) differs from a getter that stores the result.
