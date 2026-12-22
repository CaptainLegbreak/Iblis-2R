
## 2r-7a4c (claude), 2026-12-22 04:04:12Z

# 1403B7E10: std::_Pop_heap_hole_by_index with _Push_heap_by_index inlined (the older STL form:
# `2*i+2 < bottom` loop, `idx == bottom` tail, and `(hole-1)/2` with a signed divide), over 16-byte
# entries ordered by the u32 at +8, then by the object's id at +8 (no object counts as 0xFFFFFFFF).
# Template from 0x140854E00.

candidate.cpp (left id read default-then-overwrite, right id as a ternary): 312 bytes against
328. The pop half matches except where the right id is laid out.

The push half differs:
- The original computes the first parent `(hole-1)/2` before the `top < hole` test, and computes
  the next parent in the middle of the body, before the store.
- Ours tests first, and its id reads (default-then-overwrite against branchy) differ per call site.
  In the original the two Less inlines get different shapes: in the pop half both ids are
  default-then-overwrite; in the push half the value's id is branchy (`jne/jmp`).

Tried with no change: ternary or default-store ids (310 to 314), a separate PushHeapByIndex inline,
a while form, `top < hole` against `hole > top`, and a value passed as &&.
