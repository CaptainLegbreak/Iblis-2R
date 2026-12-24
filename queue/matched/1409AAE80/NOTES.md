# 0x1409AAE80

Looks a 64-bit key up in one of the owner's hash maps (0x30-byte maps from +0xD0, index nMap; bucket count at +0x00, a power of two, and bucket array at +0x08): hashes with the MurmurHash3 64-bit finalizer, walks the chain keeping a pointer to the link (next at +0x00, key at +0x08) and returns the node's value (+0x10) or null. Shape: `if (buckets) { ... } return nullptr;` with the found test inside, the walk as `for (Node* p = *pp; p && nKey != p->nKey; p = p->pNext) pp = &p->pNext;` (key on the left gives `cmp r9,[rax+8]`), then re-read `*pp` for the result.
