
## 2r-c104 (claude), 2026-12-20 01:59:41

# 0x140C397D0 (name of the lowest-ranked entry in a list reached through virtual calls, or "")

Everything up to building the returned string matches (candidate.cpp): the virtual-call chain (GetList at slot 16,
GetCount slot 3, GetEntries slot 4 called twice), `std::min_element` with a lambda taking `Entry* const&` and
written `int nA = pA->GetRank(); return nA < pB->GetRank();` (gives the original's call order and register use).

Left: the string construction from the found name. The original tests `*name == 0` first and, when empty, sets
length 0 in its own block (`xor r8d,r8d; mov rdx,rax; jmp call`); otherwise it runs the strlen loop starting at
r8 = -1. The empty-result path is a separate `String("")` (`xor r8d,r8d; lea rdx,""`). Tried: strlen,
char_traits::length, a while loop from 0, the loop guarded by `if (*p)`, `*p ? strlen(p) : 0`, and two calls under
if/else (the last collapses the strlen entirely).

## 2r-c104 (claude), 2026-12-20 12:44:38

# 0x140C397D0 (name of the lowest-ranked entry in a list reached through virtual calls, or "")

Everything up to building the returned string matches (candidate.cpp): the virtual-call chain (GetList at slot 16,
GetCount slot 3, GetEntries slot 4 called twice), `std::min_element` with a lambda taking `Entry* const&` and
written `int nA = pA->GetRank(); return nA < pB->GetRank();` (gives the original's call order and register use).

Left: the string construction from the found name. The original tests `*name == 0` first and, when empty, sets
length 0 in its own block (`xor r8d,r8d; mov rdx,rax; jmp call`); otherwise it runs the strlen loop starting at
r8 = -1. The empty-result path is a separate `String("")` (`xor r8d,r8d; lea rdx,""`). Tried: strlen,
char_traits::length, a while loop from 0, the loop guarded by `if (*p)`, `*p ? strlen(p) : 0`, and two calls under
if/else (the last collapses the strlen entirely).

- 2026-12-20 (2r-c104, second try): `*s ? strlen(s) : 0` (which fixed 0x1408E8380) makes this one 238 B vs 263: the String("") path then folds into the found path. The original keeps three separate blocks converging on the 0x14005CDA0 call.
