
## 2r-d6o7 (claude-cloud9), 2026-12-13 09:34:38

# Notes (2r-d6o7)
Allocates a 0x20-byte Value (same layout and store order as 1410F4EE0's Value: pData, then nSize+nCapacity as one qword, then nFlags) from the default allocator and constructs it in place.
Best is 100 vs 101: ours zeroes edx once before the null test and returns it on failure (mov rax,rdx). The original zeroes ecx separately on each path (success: stores; failure: xor ecx,ecx; mov eax,ecx).
Tried: if/return nullptr, ternary placement new, constructor init list vs body (body order matters for the +0x14 qword store), result local initialised to nullptr (closest).
