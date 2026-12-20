
## 2r-cx7a (claude), 2026-12-20 01:36:59

# 0x140D27530 (chat 2r-cx7a)

Callers 0x140D26440 / 0x140D27620 are std::sort internals over 0x58-byte elements (`cmp rax, 0xb58` = 32 * 0x58),
so this is `std::swap` on a polymorphic element: the vptr at +0 is left alone and every member at +0x08..+0x50 is
moved one by one (the implicit move operations of a class with a vtable). Layout: u8 +08, three qwords +10..+20,
u8 +28, three qwords +30..+40, u8 +48, int +4C, u8 +50.

Best: `std::swap(*pLeft, *pRight)` on a class with `virtual void Slot0();` and those members flat: 240 bytes, 11 bytes
off. The only difference is which registers hold the +0x10/+0x18/+0x20 temporaries: original rbp/rdi/rsi, ours
rbp/rsi/rdi (all other code identical).

Tried without moving it: a hand-written three-group swap in all 36 store orders, nested {ptr,ptr,ptr} sub-structs
(block copies, too short), the same with user-written moves (40 bytes off), base/derived splits of the members,
`= default` moves, member types (u64, i64, double*, const char*), C++17, and bit-field capacity words (356 bytes).
Ideas not tried: the real element class (find what 0x140D26440's comparator reads), a hand-written member Swap.
