
## 2r-8hy5 (claude), 2026-12-21 04:43:21Z

# 1405917C0 (vector<Request_14054B6E0>::emplace_back)

Vector {pData, nSize, nCapacity with top bit a flag}; grows via 14059E2C0(size+1);
element 0x28; builds Request_14054B6E0 in place from (SharedPtr copy with IncrefNz,
void*, int, void*, int), ++size, returns the element.

Best (46 bytes, same size): an inline Construct helper taking the four plain args by
value makes the loads come before the shared-pointer copy, as in the original. Left:
register permutation only (original keeps the ref count in r10, nSecond in ecx and
uses edx in the cmpxchg loop; ours uses rdx / r10d / ecx). Tried a local rep pointer
in the copy ctor; no change.
