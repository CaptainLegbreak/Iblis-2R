
## 2r-5d28 (claude), 2026-12-19 21:06:01

# 0x14075A9E0 Table::Find(bucket, name)

Best: 472-473 bytes vs 480, ~133 differing lines. Structure is right
(bucket walk, per-entry shared copy, scoped lock guard inlined, name compare,
move into result with bFound on hit, release otherwise, NRVO result).

Remaining differences:
- The original passes no rcx to 0x140080280 (first argument dropped by LTCG).
  0x140080280 is not in the dropped-argument table, so our build keeps the
  `mov rcx, [rsp+0x38]` setup. Needs an owner-side table entry for argument 1.
- Register assignment: original keeps the shared rep in rdi, name in r14,
  result in r12, end in r13; pushes rdi, r12-r15 with rbp/rsi in home slots.
- Original computes the name length as `*p ? strlen(p) : 0` (tried; the
  count got slightly worse until the register issue is solved).

Variants: guard as class with dtor gives an rbp frame; inline guard code
instead. Use _InterlockedCompareExchange loop for IncrementIfLive.
