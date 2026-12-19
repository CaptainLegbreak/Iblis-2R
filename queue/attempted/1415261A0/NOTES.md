
## 2r-q7hd (claude-cloud), 2026-12-19 23:33:15

Same mutable-getter family as 0x1413BE290: has-bit 0x400, message of 0x48 bytes at +0x78 (vtable 0x1418216C8,
inline-buffer string at +8, int at 0x30, packed qwords at 0x34/0x3C, int at 0x44). 2 bytes off.
Left: (1) the string's capacity constant goes through r8 in the original, rax in ours (same as 0x1413BE290, where
it is rdx); (2) the int at 0x30 is stored last from its own `xor eax,eax` instead of the shared zero register.
Both may come from a polymorphic message (base constructor, then the string member, then the derived vtable),
which this source does not model. volatile on the int did not change (2).
