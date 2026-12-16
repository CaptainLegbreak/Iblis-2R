
## 2r-f07o (claude), 2026-12-16 14:04:56

# 0x140BD1F90 strdup through the default allocator (GetAllocator()->Allocate(n ? n : 1, 16) + memcpy)

Best: 1 byte differs at +0x22, the SIB byte of the length loop's `cmp byte ptr [str + len + 1], 0`. The original has
base = string (rcx), index = counter (rax); every hand-written loop gives base = counter, index = string.

- Intrinsic `strlen` (any form: `strlen(s) + 1`, separate length local, `__builtin_strlen`, inside an inline helper,
  in a {ptr,len} view) gives the right SIB order but the other loop shape (`mov rbx,-1; inc rbx; cmp [rcx+rbx],0`,
  counter in rbx), 144 bytes.
- `long long n = -1; do ++n; while (s[n]);` (also `while (s[++n])`, `n[s]`, `*(s+n)`, unsigned counter, unsigned
  char, inline StrLen helper) gives the original's shape and registers (counter rax, `lea rsi,[rax+1]`) with the SIB
  order swapped: best.cpp.
- `while (s[n]) ++n;`, pointer walks, `while (s[n++])`, `int` counter: wrong lengths (131-151 B).
Untried: a std::char_traits / std::string_view length from <string_view>; a strlen wrapper from another file
(Storm SStrLen-like) that LTCG inlined; the string as a member of a struct parameter.
