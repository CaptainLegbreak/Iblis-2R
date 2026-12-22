
## 2r-fr7q (claude), 2026-12-22 04:24:25Z

# 0x14003D480 (2r-fr7q, Dec 22)
Reflection descriptor initializer: a function-local static table of 3 fields {name, offset, type} at g_142066E60
(guard g_142066E50) built on first use, then the descriptor g_141DE11C0 = {"dmFilter", fields, size 6, count 3,
handler 0x140765E30}. Field types: 6 = u16, 3 = i16. Siblings 0x14003DCC0 (dmContact::Edge: fixtureIndex, prevKey,
nextKey) and 0x14003E240 are the same shape.
Blocker: our compiler folds the local static into constant data (63-byte function, no guard). Tried an inline
Field constructor, null-pointer offsets, and type codes from inline template functions; all fold.
Not tried: a Field constructor the front end cannot fold (out-of-line in the original via LTCG?), a volatile or
non-literal member, or a std::initializer_list / array wrapper class.
