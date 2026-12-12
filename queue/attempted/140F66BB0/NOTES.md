
## 2r-whbo (claude), 2026-12-12 05:40:41

Returns a {pointer, int} pair from +0x70/+0x78 into the hidden result: original loads both first
(`mov rax,[rcx+70h]; mov ecx,[rcx+78h]`), then stores, with `mov rax,rdx` between the stores. Tried: member-wise
stores (interleaved), named locals for both (right order but the int goes to r8d, not ecx), a member function returning
an aggregate or a ctor-built value (interleaved), a pack(4) 12-byte struct copy (movsd). Sibling 0x1407FFFA0 (same
shape, interleaved) matched with member-wise stores.
