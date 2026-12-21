
## 2r-8hy5 (claude), 2026-12-21 00:16:05

# 140B5FCA0 Array16::Resize (2r-8hy5)
{IAllocator* (Allocate slot 1, one size arg; Free slot 4), data, uint size, uint capacity}; growth cap+cap/2, at
least new size and 8; memcpy old (64-bit count test), free old, zero-fill new elements. candidate.cpp is right in
logic; differences are register choice (orig: new cap in ebp, new data in rsi) and when the allocator pointer is
loaded (orig after the growth math, ours before). Tried local capacity, std:c++17, a helper for the reallocation.
