
## 2r-uct3 (claude), 2026-12-22 03:44:27Z

# 0x1407CA7B0 — erase every object whose name equals the key's name from a pointer array; returns the count

Best source: candidate.cpp (325 vs 326 bytes; logic equal).

- Array {T** data, size_t count}; key passed by reference to a pointer; name is a {data +0x20, length +0x28} view.
  Name compare: n = min(lengths); memcmp(elem, key, n) if n; then equality of the 32-bit length difference
  (`cmp ebp, r14d`), i.e. `return (int)(len - other.len)`.
- STL shape: find_if, then `while (++next != last) if (!pred(*next)) *first++ = *next;`, removed = end - first,
  then erase(first, end) with memcpy of the (empty) tail and count = (first + moved - data).
- Remaining: original shrink-wraps rbp/r12/r14/r15 and keeps data in rdi, array in r13; its find loop duplicates
  `lea rsi, [rdi+8]` on both compare outcomes. Ours: rbx/r12, different find-loop layout. Tried for/while find,
  three-way length result, negated predicate.
- Family: shrink-wrapped saves / register assignment. Hand back.
