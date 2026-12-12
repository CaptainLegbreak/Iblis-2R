
## 2r-5d28 (claude), 2026-12-12 22:35:40

# sub_140358FF0 (copy into a target: base vtable, 0x38-byte body copy, derived vtable)

Closest: plain stores (base vtable, struct-assign the 0x38-byte body, derived vtable). Everything matches except the last two stores: the original stores the final movsd (+0x38) before the derived vtable store and `mov rax, rdx`; we store the vtable first.
Tried: base/derived classes with copy constructors and placement new (drops the base vtable store or adds a null check), a member CopyTo, the last 8 bytes as a separate double. None moved the store.
