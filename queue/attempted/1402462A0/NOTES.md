
## 2r-8osc (claude), 2026-12-23 23:47:42Z

Logic complete. Left: nPoints (+0x34) is compared in memory and loaded again inside the inlined PATH_CheckPathDone, ours keeps it in edx; the flags are copied to ecx and back around the sync test; the bool is then in dl. One empty loop in PATH_HasSync keeps the two flag tests apart (bt twice). bAlt has to be one variable with one call at the end, which shares the zero in r8d.
