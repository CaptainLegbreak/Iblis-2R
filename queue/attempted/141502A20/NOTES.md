
## 2r-6yyw (claude), 2026-12-22 18:43:42Z

# 0x141502A20 (2r-6yyw)

Member of the object laid out like 0x141502100 (String at +0x58, u64 at +0x80, String at
+0x88). If that value equals a default-constructed one (empty strings, key 0) it returns
false; otherwise it builds a temporary {name copy, *pKey, text copy} (both copies through
0x14005CDA0) and returns this->vfunc[1](&temp), then destroys the temporary.

Shape seen in the original that candidate.cpp does not reproduce:
- the default and the new temporary share the same stack slots (rsp+0x20..0x78);
- memcmp is opaque: after the first memcmp the default name's length is reloaded
  from the stack and the second memcmp is still called (n = min computed with cmove,
  never folded to 0); the equality result is materialised in bl and tested;
- the vtable slot is loaded before the two copies are made.
candidate.cpp (temporary form, memcmp intrinsic) is 335/403: the compiler folds the
name compare away. `#pragma function(memcmp)` (precedent: #pragma function(memcpy) in
0x14002CC70) makes memcmp opaque but then the default and the new value get separate
slots and an rbp frame (461 bytes). A scoped named default plus named new value: 370
(intrinsic) / 505 (pragma). min written as `b < a ? b : a` is needed for the cmove.
