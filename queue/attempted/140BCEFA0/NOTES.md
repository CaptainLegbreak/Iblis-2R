
## 2r-5d28 (claude), 2026-12-19 21:48:09

# 0x140BCEFA0 error code to UTF-8 text

FormatMessageW (system, ignore inserts) into an _alloca'd wide buffer of nSize
chars; strips a trailing ".\r\n"; converts with WideCharToMultiByte(UTF-8) and
terminates at min(written, size - 1). With no system text it writes
"Unknown Error: " (0x140B43A40) and the number (0x140BCA7D0, inline wrapper
that terminates at r < n ? r : 0), returning prefix + number length.

Candidate: every instruction is the same except the stack cookie slot. Ours
keeps it at [rbp] (rsp+0x40), the original at [rbp+8] (rsp+0x48); same frame
size. Tried: the alloca written in other forms, the trim step through an
address-taken helper, an int error code. None moved the cookie.

## 2r-7a4c (claude), 2026-12-21 03:30:05Z

## 2r-7a4c (Dec 21)
Still only the cookie slot ([rbp] vs [rbp+8]). Also tried: a by-reference min() for the terminator index (changes the
cmov shape, cookie unmoved), the number length returned through an out-pointer from the inline wrapper, and a
separate nChars local for the alloca size. Theory: the original has one more 8-byte slot in the fixed frame just
below the cookie (a GS-ordered buffer or an address-taken local that was optimised away); finding what it was is the
remaining step.
