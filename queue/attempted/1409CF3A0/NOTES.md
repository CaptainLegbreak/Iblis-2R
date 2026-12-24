
## 2r-l40k (claude), 2026-12-24 08:28:48Z

# 0x1409CF3A0: a layout object in one block (header with the next id, the description, its elements, their names)

best.cpp is 3 bytes from EQUAL: `lea r15, [rax + r8]` where the original has `lea r15, [r8 + rax]` (the name's place,
block + offset) and the matching `mov byte ptr [r15 + rbx], 0` / `[rbx + r15]`.

What it took:
- `// iblis: std:c++17`;
- the name copy through a small struct local (`Room { char* szData; unsigned long long nRoom; }` with a Copy method);
  with a plain `char*` local the compiler keeps the elements pointer in a register and the block pointer spills
  differently (31 diff lines);
- the offset stored after the length is added (`nAt = nSize; nSize += strlen + 1; aOffsets[i] = nAt`);
- the description as a 16-byte head struct plus the elements pointer (one `movups` for the head);
- the element copy with the source pointer read into a local before the loop.

Tried with no change to the lea: every operand order of the address (pointer + offset, offset + pointer, integer add,
`&p[off]`, a raw block pointer), `*(p + n)` / `n[p]` for the zero, vecgen vanish (all kinds). equiv.py refuses the unit
because of the word volatile (the id counter's declaration).
