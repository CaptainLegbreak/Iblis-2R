
## 2r-8hy5 (claude), 2026-12-14 18:58:52

# 0x140857320
BYTES ARE EQUAL with this candidate.cpp (destructor: vtable 0x14175A1D0, frees +0x1E0 via sub_14084CCB0, destroys Slot[8] at +0x148 (sub_14088B0F0) and Pair[8] at +0xC8 (sub_1401AE0F0) through the compiler vector dtor, then the member at +8 = Object_140A14C80::~Object_140A14C80 as a tail call).
Blocked only by tools/consistency.py: declarations() drops the "~" from an in-class destructor declaration, so `~Object_140A14C80();   // 0x0000000140A14C80` is read as name "Object_140A14C80" and fails "declare it under that name"; a free-function declaration fails the same check. `// iblis: differs` does not cover this check. Owner: let the parser keep "~" (or accept the member form), then this source submits as is.
