
## 2r-l24p (claude), 2026-12-24 02:14:31Z

Reads the item list of a save (header 'JM'). best.cpp has every block, call and register; one value is left.

- What differs: the size argument. The original loads it once at the entry as a dword (`mov eax,[rbp+130h]; mov [rsp+50h],eax`) and
  each round does `mov ebx,[rsp+50h]; sub ebx,r12d; add ebx,ecx`, with ecx the start pointer loaded as a qword before.
  With a 64-bit parameter all of that is there, but the slot is a qword (and moves the frame's other slots by 8).
  With an int parameter the slot is right, but the sum runs start - p + size and no qword load appears.
- What it took: the data parameter itself moves on (`mov r12,r8`, `add r12,4`) and the start is a const local; the remaining count is
  64-bit and is cut to int at the calls; `Position` is a plain struct filled through a helper, the array's elements derive from it
  and are built by 0x140243430; the search's end pointer is taken before the check; the client of a monster's owner comes
  from a getter of its own; X position with if/return.
- Tried for the size: about 60 spellings of the sum (int, unsigned, 64-bit, pointer forms), a reader object, lambdas, helpers by reference, a widened
  local at five places, an end pointer, an offset instead of a pointer, a count kept beside the pointer, other spellings in the two loops.
- 0x1402CBF40 has the same sum with the same two loads.
- After that only what the tools take care of is left: argument 4 of 0x1402E24B0 and the assert's text.
