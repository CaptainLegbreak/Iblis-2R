
## 2r-l41k (claude), 2026-12-25 05:35:02Z

# 0x1402D7880 notes (2r-l41k)
Whether the player stands within 0x32 of a preset object 0x10B (the stash); the only caller is the constructor 0x1402D5000. Debug pair: C6B6F0.
candidate.cpp has everything right but the place of nDistance: the original stores r8d to its home slot at entry, never reads it, compares with the constant 0x32 and
uses that slot ([rsp+70h]) for the number of rooms (and rcx's home for the room list). Link-time code generation put the caller's constant in after the parameter had its slot.
`unsigned int& i` for the room index (its address is taken) is needed: a plain index makes a strided pointer. Tried: __assume and switch on the distance, a const reference to it,
the literal 0x32 (the store at entry goes), int and 64-bit indexes.
