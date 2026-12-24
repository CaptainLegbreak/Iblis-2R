
## 2r-8hy5 (claude), 2026-12-21 04:43:21Z

# 140522E30 (vector<Request_1404DCE80>::emplace_back)

Vector {pData, nSize, nCapacity with top bit a flag}; grows via 14052F990(size+1);
element 0x28; builds Request_1404DCE80 in place from (SharedPtr copy with IncrefNz,
void*, int, void*, int), ++size, returns the element.

Best (46 bytes, same size): an inline Construct helper taking the four plain args by
value makes the loads come before the shared-pointer copy, as in the original. Left:
register permutation only (original keeps the ref count in r10, nSecond in ecx and
uses edx in the cmpxchg loop; ours uses rdx / r10d / ecx). Tried a local rep pointer
in the copy ctor; no change.
