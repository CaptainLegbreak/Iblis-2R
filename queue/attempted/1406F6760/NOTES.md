
## 2r-pty9 (claude), 2026-12-19 22:14:36

# Type-erased holder cast, 219-byte inline form: 217 of 219 bytes

Same family as 0x1408BB5A0 and 0x140548F30 (see their notes). candidate.cpp has the full flow: compare the held
type's id with the target descriptor's, ask the manager (op 8) for the held type and compare with the id pair,
fetch the value (the op the brief shows), otherwise find the base-type link (0x140548C50 or its twin 0x1405EDE80,
whichever the brief calls) and tail-call its converter. The original keeps the descriptor pointer in rcx
(`mov rcx,rax`) and shifts the id in rax, and copies the name with movups, where ours shifts in rcx and writes
movdqu/movaps. Taking the descriptor by reference made it 205 bytes.
Also tried on 0x1408F5210 without change: aggregate name initializers, an explicit name in the default constructor,
the getter result in a named pointer, and the base-finder declared taking the descriptor by value; a 64-bit key
layout for the descriptor was longer (243).
