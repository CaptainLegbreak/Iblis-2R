
## 2r-twin4 (claude), 2026-12-21 16:42:25Z

# 0x1413F3A10 notes

Closest source is a make_shared control block (0x1417320F0) holding a 0x40-byte object with vtable 0x141791380.
The original zeroes the 16-byte inline string buffer with two qword stores (`mov qword [rcx+0x30],rdx`, `mov qword [rcx+0x38],rdx`) and still emits the byte terminator `mov byte [rax],dl`.
The object vtable store `mov qword [rcx+0x10],rax` is scheduled late, between the clears of object+0x30 and option+0x38, after the string stores and byte store.
Our closest build is 177 bytes vs 178: compiler schedules the object vtable store early (before the inline-string stores), so the source form does not reproduce the original schedule. Tried Message/SharedCtor, flat Object, Inline16 member, explicit qword clears, volatile byte store, barriers; no source form gives the late vtable store.
