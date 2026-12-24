# The saved settings and RapidJSON lookups (2r-m14k, 2026-12-22)

About 130 functions call the JSON member lookup 0x140066420, and 68 of them inline the reader of the saved settings (the static document at 0x141F78EC0 with its
guard at 0x141F78F20, the lock 0x141D3AED0, the flag 0x141E07BCF, the constructor 0x140063E90). `settings.inc` is the source that gives the original's registers. Paste it in a unit and call it:

    unsigned int nPercent = 100;
    TryGet("Safe Screen Percent", nPercent);

Matched with it: 0x14008A4A0, 0x1405E6500, 0x14009A6F0, 0x14009A8E0, 0x1402799E0, 0x14058E730. What each part does:

- **`movzx eax, byte [m+0x1E]; shr al, 6; test al, 1`** is `(nFlags >> 6) & 1` on the 16-bit flags (6 = unsigned, 5 = int, 10 = string). `nFlags & 0x40` gives `test byte ptr`.
- **The iterator's user-written copy constructor and `operator!=` that takes it by value** decide eax, rcx and rdx around the end pointer.
- **The found member read back from the stack (`mov rdx, [rsp+30h]`)**: `FindMember` is a member function that returns the iterator by value. **Read through the returned pointer
  (`mov rax, [rax]`)**: the object is const there (the const overload, which makes a const iterator from the other one), as in 0x1402799E0.
- **The lookup reads the object's pointer again each time** (`mov r9, [rdi]` twice): the free-function form in 0x14058E730, with the object as `JsonObject* const&`.
- **One release of the lock with the default already in a register**: `TryGet(name, value)` above. **Two releases, each with its own way on**: a function that returns the value from inside
  the lock (0x14008A4A0).
- **rcx stored in its home slot and never read** (setting handlers, 0x14009A6F0): the first parameter is an 8-byte object passed by value and handed on. The same by-value wrapper without
  the copy moves the iterator to the first home slot (0x14058E730).
- **One stack slot for every lookup in a function, and `add rbx, 10h` kept in rbx** (0x1400C4090, 0x1400C4270, 0x1400C4450, 0x140496EE0): one iterator variable passed by reference to a
  free `Find(object, name, it)`, and the found value held in a one-member struct (`EntryRef`). An iterator per lookup or an inline `Read` helper gives a slot each.
- **An unused parameter stored in its home slot, which is also the lookups' slot** (0x1400C4450): the member pointer the lookups fill is that parameter itself.
- **Number in a value**: put `nInt`/`nUint` in a nested union `n`, or the name clashes with JsonValue's `nCount` in the verified tree.
- **Home slots under a /GS cookie** (0x140C04C40, 0x14057EA40, 0x140497390, open): our build keeps the home slots of all used parameters for their copies, the original saves rbx and
  rsi there. No parameter type changed it.
- **`if (!(tMember == MemberEnd(p)))` against `!=`** (0x140757EE0): the two give the end pointer different registers when the member comes back through the returned pointer. Try both for
  each lookup.
- **A reader of "parameterName" and "value" that makes a shared parameter** (0x14090B000, 0x14090B530): the value's reader is the only part that changes.
