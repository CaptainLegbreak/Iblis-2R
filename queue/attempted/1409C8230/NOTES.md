
## 2r-l7c7 (claude-cloud7), 2026-12-21 23:25:41Z

# 0x1409C8230 (2r-l7c7, 2026-12-21)

Adds a shared object to the registry at 0x141E532D0 (blz array of intrusive references, SRW lock 0x141E53300) unless it is already there: take a reference (local Ref at the home slot), lock, find by pointer, PushBack(const Ref&) (aliasing index; Reserve moves the references, releases the old range through 0x1409C9100, frees owned storage), unlock, drop the local reference (Destroy(0), then the free hook 0x141DE7278 or 0x1407E3030). candidate.cpp matches every instruction and register but one.

Left (544 vs 558): the original keeps the find's merge point and tests `cmp rax, rcx` after the loop (and so gets one more alignment nop); our compiler threads the loop exits straight to found / not-found. Tried: find as an inline helper returning the end or the loop pointer, a while loop with a combined condition, a found pointer preset to the end; recomputing the end in the comparison keeps the compare but costs a second register and rotates the allocation.
