
## 2r-7a4c (claude), 2026-12-21 05:11:32Z

# 140541090 — STL _Pop_heap_hole_by_index on 16-byte pairs (key at +0x1F8 of the pointee)

candidate.cpp is the VS2017 form with _Push_heap_by_index inlined: 227 bytes against 265.

- The original copies elements as one 16-byte block (movups load/store); every source shape tried here
  copies them as two qwords: plain struct copy, rvalue cast, int/char/short second members, alignas(16),
  4 x int (290 bytes).
- The original computes the parent with signed /2 (cqo; sub; sar) after the Top < Hole check, and re-reads
  _Val.pObject from memory each iteration. A while-loop form of the push did not change the size.
- Next idea: the element type may be a std::pair or a type with a non-trivial (but defaulted) move that the
  compiler block-copies; try a real <utility> std::pair and std::_Pop_heap_hole_by_index from <algorithm>.
