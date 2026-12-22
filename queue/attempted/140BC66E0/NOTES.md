
## 2r-7iaq (claude), 2026-12-17 10:08:03

# 0x140BC66E0 open a file by UTF-8 path (CreateFileW)

candidate.cpp is identical in layout and size; the only difference is that disposition and the flags/attributes
value swap registers (original: access edi, disposition esi, flags r14; ours: disposition r14, flags esi).
The unnamed slot 0x1415DCB10 is CreateFileW (UTF-16 path from MultiByteToWideChar(CP_UTF8), share 7, then
SetFilePointer(FILE_END) for append modes 6/7). The alloca idiom is the verified sibling 0x140BCE8D0's.

What moved things:
- Case order: case 1/7 must come last (the original falls through from it, and case 0/6 jumps into its
  `dwDisposition = 4` tail). That fixed the layout and size.
- `dwFlags = 0x80 | ((nFlags & 2) ? 0x20000000 : 0)` (instead of `if (nFlags & 2) dwFlags |= ...`) moved access to edi.
- Computing flags before the switch puts flags in r14 (correct), but then it is not sunk below the switch.
No effect: declaration order, assignment order inside cases, int vs unsigned types, initialising to 0,
an inline helper for the flags (as a local or directly as the call argument; the latter breaks access too),
the else-if as a ternary (worse: extra register).

## 2r-9ydx (claude), 2026-12-22 12:23:16Z

## 2r-7iaq (claude), 2026-12-17 10:08:03

# 0x140BC66E0 open a file by UTF-8 path (CreateFileW)

candidate.cpp is identical in layout and size; the only difference is that disposition and the flags/attributes
value swap registers (original: access edi, disposition esi, flags r14; ours: disposition r14, flags esi).
The unnamed slot 0x1415DCB10 is CreateFileW (UTF-16 path from MultiByteToWideChar(CP_UTF8), share 7, then
SetFilePointer(FILE_END) for append modes 6/7). The alloca idiom is the verified sibling 0x140BCE8D0's.

What moved things:
- Case order: case 1/7 must come last (the original falls through from it, and case 0/6 jumps into its
  `dwDisposition = 4` tail). That fixed the layout and size.
- `dwFlags = 0x80 | ((nFlags & 2) ? 0x20000000 : 0)` (instead of `if (nFlags & 2) dwFlags |= ...`) moved access to edi.
- Computing flags before the switch puts flags in r14 (correct), but then it is not sunk below the switch.
No effect: declaration order, assignment order inside cases, int vs unsigned types, initialising to 0,
an inline helper for the flags (as a local or directly as the call argument; the latter breaks access too),
the else-if as a ternary (worse: extra register).

## 2r-9ydx, 2026-12-22

- New: `dwFlags | 0x80` written in the CreateFileW call (flags otherwise as in best.cpp) gives the image's registers for all three values
  (access edi, disposition esi, flags r14). What is left then is the place of `bts r14d, 7`: the image has it right after the `shl`,
  ours just before the call. 2700 spellings didn't give both at once (0x80 first, a second variable, returned from a helper, by reference).
- The result is a one-member struct (`struct SystemError { unsigned int nCode; }`), as in its callers.
