
## 2r-cx7a (claude), 2026-12-23 23:22:22Z

549 of 573 bytes: the node of the hash map walk is in r14, the original reuses rsi; the has-bits are one 8-byte zero store, then dword 1; two saved registers and 0x10 of frame differ with it. The iterator's shape is right (see NOTES): Next() { if (pNode) pNode = pNode->pNext; Skip(); } and Skip() as a for over the buckets with a break. Walk 300 s: no help
