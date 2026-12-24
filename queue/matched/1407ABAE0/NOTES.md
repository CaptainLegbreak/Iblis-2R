# 0x1407ABAE0 pool alloc (392 B)

EQUAL. Counterpart of the pool free 0x1407ABC70 (released; same owner/block/cache layout, here with the verified BlockPool_1407B2A10 type). Partial block first; otherwise a cached block (re-set up through 0x1407B2A10 when its multiple differs, with the cache's byte total adjusted around it) or a new 0x60-byte one from GetAllocator, inserted into the tree with 0x1407AF7E0 (open). The pop must read the next free item and store it before `--nBlocks` (the other order keeps the count in a register).
