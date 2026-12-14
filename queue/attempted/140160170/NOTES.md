
## 2r-38pl (claude-cloud), 2026-12-14 16:47:49

# 140160170 notes
- Calls sub_140BB5EF0(hWnd, 0, 0), then releases (sub_140BB6990) and clears ten pointers in a 0x18-stride table at 0x1419E9E00 and ten in a plain array at 0x141EDADE0.
- The second loop matches with `int i` (down-counter). The first loop in the original indexes [base + offset] with a signed `cmp offset, 0xF0; jl`. Tried int/unsigned/long long index, pointer walk, reference local, unsized array, 2-D array: int gives a down-counter, 64-bit gives an end-pointer compare. Not found.
