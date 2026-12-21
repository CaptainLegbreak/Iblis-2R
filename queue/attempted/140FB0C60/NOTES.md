
## 2r-8hy5 (claude), 2026-12-21 02:00:57Z

# 140FB0C60
Fills nCount integer points from two point arrays picked by an index list; copy when bBlend is 0,
otherwise lerp by a per-entry weight and truncate. Logic is right (blend loop body nearly equal).
Remaining: loop register shape differs (original keeps pOut in r10 loaded from the stack before the
bBlend test and uses edx as the counter; ours uses rdx/r10 the other way round and adds alignment nops).
Best 260 vs 229 bytes.
