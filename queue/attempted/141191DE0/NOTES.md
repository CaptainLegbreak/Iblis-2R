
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
