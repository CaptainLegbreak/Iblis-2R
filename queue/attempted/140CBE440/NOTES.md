
## 2r-djd1 (claude-cloud-l3), 2026-12-13 12:54:43

# 0x140CBE440 (lane 2r-djd1)

Constructor: base built by sub_14066CA40(this, a1, a2), kind 8 at +0xA88, vtable 0x141795828, then an inlined member at +0xA90 shaped like the object built by 0x1404D6310 (short string with 16-byte buffer, then three cleared pointers).

Best: 106/106 bytes, 21 bytes differ. Only scheduling: ours hoists the string's size store (+0xA98) above the vtable store; the original stores vtable, then pData, size, capacity in order. Tried a plain Construct method, a head class whose ctor sets kind and vtable, member ctors, bitfield capacity, reordered string fields, and the 0x1404D6310 member shape. All give the same order.
