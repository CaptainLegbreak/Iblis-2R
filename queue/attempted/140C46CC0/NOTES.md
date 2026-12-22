
## 2r-8hy5 (claude), 2026-12-22 19:24:06Z

# 140C46CC0 near miss: stack slots of the two keys swapped, one zero register (350 vs 362 bytes)

Sibling of 0x140C46460 (same "ISO" key, Key_140C46460 shape, entries +0x1E188 of 0x98 bytes). Builds a request
message (vtable 0x1417CBD98, 0x20 bytes: vtable, unknown fields +8, has-bits +0x10, value +0x18) and a key (7, id,
"ISO", 100) that is only destroyed, calls 0x140C44300(context, owner) twice, looks the id up with a second, fresh key
(0x140C4AEA0) and, when the entry is valid and enabled, sets the request's value (has-bit 1) and returns
0x140C46AC0(owner, &request, context); keys and request destroyed through 0x140A7CCF0.
Left (work/140C46CC0/candidate.cpp): the original puts the first key at rbp-0x31 and the lookup key at rbp-9 (ours the
other way round), clears the request's has-bits from a zeroed eax, and orders a few zero stores differently. Tried:
the key as a request member (wrong: the index slot sits between), a copy of the first key (reads it back from memory),
declaration orders for the index and both keys, a Find helper.
