
## 2r-7a4c (claude), 2026-12-22 09:16:04Z

# 140568890 EnTT view<A, B>.each(visitor) with a weak-pointer lock in the visitor

best.cpp (candidate.cpp) is 14 bytes off: only rdx/r8 swap inside the smallest-pool loop (orig: found size in rdx, current pointer in r8).
Solved: view = {pool B (1405A... 140594A90), pool A (140548960), filter byte, leading}; leading picked with `(std::max)({A, B}, greater-by-size)`, which gives the original's load order (found first). std::min with less loads the current element first. The visitor {registry, owner, ptr, refcount} locks the weak pointer with MSVC's _Incref_nz loop and keeps the refcount pointer even on failure (only the object pointer is cleared).
Tried for the register swap: comparator spellings (>, <, !(<=), size in a local), reference params, std::vector packed array, explicit unsigned cast.
