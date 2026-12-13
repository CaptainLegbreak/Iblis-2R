
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:33:15

# Notes

Id + payload + Message_141211180 (vtbl DECE8: vptr, meta, 5 qwords, copied by 0x141211180) + Message_141175800 (vtbl CBD98, memset of has-bits last, matches) + tail @0x90.
Only diff: in the first message retail stores the vptr before lea rdx,[src+0x28]; ours hoists the lea. Same blocker as the held-value family (see 14110DBB0 NOTES). An inline copy-ctor via placement new, a zero-size memset and memset on the last field were tried (the last fixes the lea but adds a fresh xor eax; retail reuses rbp).
Note: two structs with a method named Assign made the marker check confuse them; give each class's copy method a distinct name.
