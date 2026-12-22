
## 2r-uct3 (claude), 2026-12-22 04:01:30Z

# 0x140C58B50 — std adjust-heap (pop-heap hole) over 0x58-byte protobuf messages, min-heap on the u64 at +0x40

Best source: candidate.cpp (339 bytes, same length; 60 diff lines, all register choice).

- Signature (first, hole, bottom, value&): idx = 2*hole+2 loop with --idx when first[idx].key > first[idx-1].key,
  then the idx == bottom fix-up, then push-heap: while top < hole && first[parent].key > value.key.
- Assignment is protobuf CopyFrom inlined: if (&from != this) { Clear() via vtable slot 3; MergeFrom
  (0x1411DB9A0, declared with Message_140C587F0* to match the verified prototype) }.
- Remaining: original keeps idx in rbx (shared with &first[hole]) and bottom in r14; ours idx in r11, bottom in rsi,
  child pointer in r14. Tried for/while forms, PushHeap helper, const bottom, pointer arithmetic, real virtual Clear.
- Family: register assignment. The swap function 0x140C587F0 next to it matched.
