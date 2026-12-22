
## 2r-6yyw (claude), 2026-12-22 18:25:36Z

# 0x140805660 (2r-6yyw)

Fills count 3-short elements (src[0..2]) at dst. Fast path, when dst is 16-byte
aligned and count >= 8: build a 32-byte pattern on the stack, copy shorts until
dst is aligned, then 48-byte movups blocks (v, shuffle 0x49 twice), up to two
16-byte stores, movss steps with shuffle 0x39, and a last short. Slow path writes
three shorts per step.

candidate.cpp is 381/402 bytes. Instruction stream is the same apart from
register allocation: the original keeps end in two registers (r11 consumed by
`sub r11,0x30` for the 48-byte limit, rbx copied to rdx and consumed by
`sub rbx,4`), so it also saves rsi. Ours computes both limits with lea from one
end register. Tried: fast path as an inline helper (taking end or count), named
limit variables, condition operand order, a bool temp, slow path as a for loop
over end or over count. None changed the allocation.

The next function (0x140805800) is a sibling with a 2-byte alignment test; it
probably comes from the same template and may show the source shape.
