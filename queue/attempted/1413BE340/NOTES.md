
## 2r-q7hd (claude-cloud), 2026-12-19 23:18:24

Protobuf-style mutable getter: sets has-bit 1, creates the 0x40-byte message (vtable 0x141805838, one inline-buffer
string at +8, a qword at 0x30 and a word at 0x38) on the default allocator. Sibling 0x1413BE340 (bit 2, +0x40).
Key finding: the word at 0x38 must be two bool fields, or the compiler shares a zero register across all four zero
stores (lesson at line ~942 says the same for unsigned short). With that, only the string's order differs: the
original builds the 0x800000000000000F capacity in rdx and the inline address in rax; ours the other way, and its
first store uses rax as base. Tried every order of the four string stores, with and without a separate string
constructor, and the vtable store at each position.
