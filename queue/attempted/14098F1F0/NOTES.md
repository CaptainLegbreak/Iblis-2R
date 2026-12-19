
## 2r-uct3 (claude), 2026-12-19 21:19:56

Scales an int pair (read as one qword from r8) by a float (r9), rounds each with roundf, truncates through cvttss2si rax (a 32-bit unsigned conversion), halves with signed division, and writes {x/2, y/2, 1} to the return buffer in rdx. rcx is unused, so this is a member or a free function with an unused first argument.
The logged source has the arithmetic right (113 bytes). Two things are missing: the /GS stack cookie (the original has __GSHandlerCheck and a 0x40 frame with no visible buffer, so some local array was optimised away after triggering /GS), and the scale held in xmm6 for both multiplies (ours reloads it from memory and saves r14 instead).
Tried: an int[3] return struct, a local int[3] copied out, a local copy of the pair, the pair by value. None produced the cookie. Build 93847 has the same code at 0x140FDD9C0 if it is ever matched there.
