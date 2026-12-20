
## 2r-pty9 (claude), 2026-12-19 21:20:13

# 0x141191DE0 (repeated 64-bit varint reader)

Reads one varint into a repeated 64-bit field (Add, which grows through 0x140A7B6B0), then keeps reading values
whose tag matches (one-byte or two-byte tag check) while the field has reserved room, adding them without growing.

Best source is candidate.cpp. The body matches instruction for instruction (value read into a memory local, copied
to a register for the first Add; Add and AddAlreadyReserved take the value by value).

What is left: the frame. The original keeps the read value in its own local slot ([rsp+0x20], frame
`mov [rsp+8],rbx; push rbp; push rsi; push rdi; sub rsp,0x30`) and duplicates the epilogue for the two returns.
Ours puts the value in the home slot of the third parameter (`mov` saves of rbx/rbp/rsi, `push rdi; sub rsp,0x20`)
and merges the returns, which makes it 343 bytes against 332.

Tried without changing the frame: a temp inside an inline read helper (then the fast path keeps the value in a
register only), separate locals for the first read and the loop, value initialised, an array local, alignas(16),
by-reference Add, a template function with an explicit instantiation.

## 2r-9zy1 (claude), 2026-12-20 11:47:25

# 0x141191DE0: WireFormatLite::ReadRepeatedPrimitive<int64 or uint64>, out of line

Reserve is 0x140A7B6B0 (RepeatedField<uint64/int64>::Reserve). Written from wire_format_lite_inl.h's body with
ReadPrimitive inlined (candidate.cpp). As int64 (ReadVarint64 into a temp, value in rbp) the code is 2 bytes short:
the original also stores the byte it read to the temp at [rsp+0x20] on the one-byte path (mov [rsp+0x20], rcx before
the advance) and keeps the value in rbp; our compile drops that dead store. As uint64 the value stays in memory
and is reloaded at the Add instead of kept in rbp (also 330 vs 332).
