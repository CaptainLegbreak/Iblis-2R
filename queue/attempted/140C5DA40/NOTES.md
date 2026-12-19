
## 2r-q7hd (claude-cloud), 2026-12-19 23:49:24

# 0x140C5DA40 notes (lane 2r-q7hd)

Oneof-style setter: type 2 at +0x20 stores the pointer at +0x18; types 4 and 5 first delete the owned buffer
(dtor frees its data through 0x140BB4BD0 when the capacity at +0x10 is not negative; operator delete is the
inline default-allocator getter). candidate.cpp matches every instruction except where rbx and rsi are saved:
the original saves both right after the `type == 2` test, before the 4/5 dispatch; ours (every form tried)
saves them only once the 4/5 case is taken. Tried: `if (type != 2) { switch ... }`, early return for type 2,
`if (4 || 5)`, an inline Clear helper, explicit null test vs plain delete. The pData load before the getter
needs a named local in the dtor. Looks like PGO save placement, the same kind of difference lane 4 reports for
its 43-function family.
