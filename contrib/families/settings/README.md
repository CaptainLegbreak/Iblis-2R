# The saved settings and RapidJSON lookups (2r-m14k, 2026-12-22)

About 130 functions call the JSON member lookup 0x140069470, and 68 of them inline the reader of the saved settings (the static document at 0x1420684B0 with its
guard at 0x142068510, the lock 0x141E2A180, the flag 0x141EF7037, the constructor 0x140069180). `settings.inc` is the source that gives the original's registers. Paste it in a unit and call it:

    unsigned int nPercent = 100;
    TryGet("Safe Screen Percent", nPercent);

Matched with it: 0x14009ABA0, 0x140655E30, 0x1400AB450, 0x1400AB650, 0x1402C2AC0, 0x1405FD570. What each part does:

- **`movzx eax, byte [m+0x1E]; shr al, 6; test al, 1`** is `(nFlags >> 6) & 1` on the 16-bit flags (6 = unsigned, 5 = int, 10 = string). `nFlags & 0x40` gives `test byte ptr`.
- **The iterator's user-written copy constructor and `operator!=` that takes it by value** decide eax, rcx and rdx around the end pointer.
- **The found member read back from the stack (`mov rdx, [rsp+30h]`)**: `FindMember` is a member function that returns the iterator by value. **Read through the returned pointer
  (`mov rax, [rax]`)**: the object is const there (the const overload, which makes a const iterator from the other one), as in 0x1402C2AC0.
- **The lookup reads the object's pointer again each time** (`mov r9, [rdi]` twice): the free-function form in 0x1405FD570, with the object as `JsonObject* const&`.
- **One release of the lock with the default already in a register**: `TryGet(name, value)` above. **Two releases, each with its own way on**: a function that returns the value from inside
  the lock (0x14009ABA0).
- **rcx stored in its home slot and never read** (setting handlers, 0x1400AB450): the first parameter is an 8-byte object passed by value and handed on. The same by-value wrapper without
  the copy moves the iterator to the first home slot (0x1405FD570).

Still open for the checker, both with a source that is right otherwise: 0x1401562B0 (an unwind entry written in two ways) and 0x1407CCD80 (edx and rcx of the guard read; the image has them in that
order in 1,220 of 1,300 guard reads).
