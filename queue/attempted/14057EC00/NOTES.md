
## 2r-8hpw (claude), 2026-12-19 22:05:11

# 0x14057EC00: move an array of 16-byte entries {key, intrusive ref (count at +0xC4)}

Array is {pData, nSize, nCapacity:63, bNotOwned:1}. If the source owns its storage the pointer is taken over;
otherwise the entries are copied into this array (new allocation when it doesn't fit or this array owns its storage).

Closest source: best.cpp (= v9), 18 bytes differ, same length and instruction order. Only difference: pThis is in
rsi and the copy loop's end pointer in rdi in the original; ours swaps them (rsi <-> rdi). The loop also loads the
ref pointer into rax (ours rcx).

What got it this close:
- `// iblis: std:c++17` (gives `mov r9,[rcx+8]; call r9` for the allocator call).
- The copy path as an inline helper taking (begin, end), called after `pThis->nSize = 0` in the caller, so
  pOther->pData is read after that store (the original reads it separately in each path). Helper taking the
  array, or the store inside the helper, changes the register choice.
- Entry with a RefPtr member whose copy constructor adds the reference; loop `++pDest, ++pSource`.

No change: helper as member, outer as member, const or non-const pointers, std::uninitialized_copy, a TakeStorage
helper, local in the RefPtr copy constructor. Worse: explicit masks instead of bitfields, inverted if, C++14,
`new (pDest++) Entry(*pSource++)`.
