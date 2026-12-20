
## 2r-pty9 (claude), 2026-12-20 01:24:55

Uninitialized copy of a range of string arrays (0xB98 bytes each: data pointer, size, capacity with top bit = local buffer, 16 local strings of 0xB8). For each source array: init to the local buffer with capacity 0x8000000000000010, count = (end - begin) / 0xB8, if more than 16 allocate count*0xB8 aligned 16 through the 0x140BB4BD0 allocator (slot 1) and store capacity count & 0x7FFF..., copy each string with 0x140111C30, set size. First argument (rcx) is unused.
candidate.cpp (pointer loop) has the right logic, 321 vs 334: the original uses one induction variable (&dest->aLocal) with the source addressed as dest + (src - dest), reloads the 0x7FFF... mask inside the loop, and calls the allocator as mov rcx,rax / mov rax,[rax] / call [rax+8]. An indexed loop and a placement-new copy constructor were both further off.
