
## 2r-7iaq (claude), 2026-12-17 10:21:02

# 0x1400D7D30 create an object from a description and append it to an owner's blz::vector<unique_ptr>

candidate.cpp is the same size (540) and identical except for one commuted operand in the capacity bitfield store
inside the inlined reserve: original `mov rax,r10 (old word) ... xor rax,rbx (new)`, ours `mov rax,rbx; xor rax,r10`.

What it took (each step verified by compiling):
- `// iblis: std:c++17` (the allocator's virtual call loads its vtable into rax after the arguments only under C++17).
- The description's fields read into scalar locals before `new` (a struct copy or by-value struct stays in memory;
  `new Object(pDesc->...)` loads after the allocation); the body inside `if (fValue0 > 0.0f) { ... } return false;`.
- Object built by an inline constructor with an explicit vtable store (g_000000014171B3D8), class operator new
  noexcept through the lazily installed default allocator (as 0x14005D740). Two ints at +0x0C/+0x10 (one qword store).
- push_back: the index of &value in the buffer first (self-insertion guard), `if (nSize == nCapacity)
  Reserve(nCapacity + 1)` (written with nCapacity, so the compiler folds `required - capacity` to 1), the grow
  `newcap = cap/2 + cap, at least required`, MoveTo (0x1407CFF30), clear the inline bit, set pData; then the slot
  address is taken first (as placement new does), the source moved with unique_ptr::release() in each arm.
Tried for the last xor: a local copy of the capacity (worse), an STL-style max (worse), a ternary (worse),
the bitfield masked explicitly, `cap + cap/2`, the capacity re-read for the allocation size (worse).
