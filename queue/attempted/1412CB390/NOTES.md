
## 2r-k7q9 (claude), 2026-12-16 11:02:45

# 0x1412CB390 — find a view's text in a temporary string copy, return the position or -1

`int f(void* pThis /*unused*/, const char* pText, size_t nLength, const StringView& tFind)`: builds a Blizzard SSO
string (0x28 bytes: pData, nSize, nCapacity with bit 63 = inline storage, 16-byte inline buffer; ctor
0x14005CDA0) in [rsp+0x30], calls find 0x14005F220(pData, nSize, tFind.pData, 0, tFind.nSize), frees the heap
buffer through sub_140BB4BD0()->Free (slot 4) unless bit 63 is set, then `nPos != npos ? (int)nPos : -1` as a branch.

## Where it stands (best.cpp, 146 bytes, 14 bytes differ at +0x28..+0x36)
- Size and return shape solved: the result must be converted after the string is gone (string in an inner `{}`
  scope), and `if (nPos != npos) return (int)nPos; return -1;` gives the original's `mov eax,ebx; cmp; jne; mov eax,-1`
  (a ternary or `if (== npos)` gives cmov / the reversed branch).
- The original frees the pData it loaded BEFORE the find call (kept in rdi), so a plain destructor (which reloads
  [rsp+0x30] after two calls) is 10 bytes short. best.cpp captures pData in a local, frees it by hand and then sets
  nCapacity to the inline flag so the destructor's free folds away. That is a non-original stand-in; the real source
  likely had a normal destructor and LTCG proved the string's fields unchanged across 0x14005F220 and 0x140BB4BD0.
- Remaining diff is only the load order of the find call's arguments: the original loads tFind.nSize, zeroes r9, then
  loads pData into rdi; ours loads rdi first. Statement order, argument-embedded assignment, view locals, C++17:
  no change.

## Tried without effect
`__declspec(noalias)` on both callees with a plain destructor; a static noinline in-unit ctor or find body (no
per-unit mod/ref or escape analysis); const string object; by-value view (SSE copy, worse).
