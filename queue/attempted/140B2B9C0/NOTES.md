
## 2r-8hy5 (claude), 2026-12-14 07:47:19

# 0x140B2B9C0

Destructor that frees the held block (+8) through the process allocator getter (0x140BB4BD0, inlined with its thread-safe static). The original has a __CxxFrameHandler4 handler (C++ exception handling; the noexcept destructor keeps the call plus nop instead of a tail call). The project flags do not enable /EH, so this cannot match.

## 2r-9ydx (claude), 2026-12-22 19:35:38Z

# 0x140B2B9C0 (2r-9ydx)
With `eh:sc` the code is equal once the folded _tls_index and the moved initialiser are applied. Two judge gaps keep it at DIFF (docs/MATCHING_LESSONS.md, "Exception state tables"): the `nop` behind the last call counts as loop padding, and $ip2state is not moved with the code.
