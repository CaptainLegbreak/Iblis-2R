
## 2r-cl07 (claude), 2026-12-22 06:29:05Z

# 0x140EE2610 notes (2r-cl07, Dec 22)

An index buffer filled from a source stream. Starting at the request's first index (+0x20):
- groups = min((size - first) / stride, the request limit's max (+0x10 of the object at +0x10));
- available = the base (+0x1C) is past the buffer's source size (+0x1C) ? 0 : (source size - base) / source stride;
- read = groups, or available when the source size is not -1 and available is smaller.
Then it calls the source's virtual Read32 (+0x18) or Read16 (+0x10, base as u16) by the buffer's format byte (+0x20), and zeroes the groups it couldn't read (memset of (groups - read) * stride indices).

candidate.cpp is 271 bytes against 273, with the logic, calls and memsets in place. The original reads the limit's max into r8d at the very top (before the size check) and keeps it for the cmovae; ours sinks that load into the branch, which changes the register roles (this/request in rbp/r14) and the saves. My first version kept the original's register roles but used the other min form (268 bytes).
