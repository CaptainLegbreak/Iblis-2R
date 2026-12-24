
## 2r-cl07 (claude), 2026-12-21 06:05:38Z

# 0x14130BC20 notes (2r-cl07)

Move constructor of an array of 64-byte entries (a string copied by 0x14005D040, then a variant value zeroed and
assigned by 0x1407AB440), capacity's top bit = storage not owned: takes the other's storage when it owns it,
otherwise allocates count*64 (align 16) and copy-constructs each entry.

candidate.cpp (301; a copy-range helper plus a value copy constructor gets 293, original 295) has the logic. Left:
the original keeps three induction pointers (source, destination, destination+0x28) where MSVC gives us the source
as an offset from the destination. Tried: loop increment order, a while loop, a copy-range helper, a copy
constructor on the value.
