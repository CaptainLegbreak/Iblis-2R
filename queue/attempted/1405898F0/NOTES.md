
## 2r-lym7 (claude), 2026-12-12 23:52:05

Handler registration: key {Id(), Id()} built in a stack slot, entry {key.second, handler} built from a qword reload of the key and a shift by 32, then sub_1406E84E0(&g_141E29410, &key, &entry). The shift points at the key being passed by value into an inlined helper. Closest source (in candidate.cpp) differs only in frame size: ours is 0x38 with the key in the caller home slot, the original is 0x58 with the key at rsp+0x30. Tried: plain fields, braced and temporary keys, a key constructor, an entry constructor taking the key by value, the entry passed by value, an inline Register(Key, handler) wrapper, a 16-aligned key, and unused parameters. Same pattern in 1408ADB10, 1408ADA70 and 1408A9AA0, so one fix likely solves all four.
