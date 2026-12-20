
## 2r-s48u (claude-cloud-l2), 2026-12-20 00:39:32

# 0x140B342A0 (hash map erase by key, swap-with-last)

build/functions.json gives this function 161 bytes, but the body runs to the ret at 0x140B34438 (409 bytes): the shrink-wrapped block at 0x140B34341 (saves rsi/r14, rehashes the last entry's key with the murmur fmix64 finalizer 0xff51afd7ed558ccd / 0xc4ceb9fe1a85ec53, walks its bucket chain, moves the last entry into the erased slot) and the shared exits at 0x140B3441F/0x140B34431 are contiguous with the root but not attached as fragments. The matcher compares only the first 161 bytes, so no full source can be EQUAL until the length is fixed.

Shape: this = {int* buckets (+0), Entry* entries (+8, 16 bytes: u64 key, RefCounted* value), int* next (+0x10), int bucketCount (+0x20), int count (+0x24)}. Lookup via sub_140B34440(this, &result{int index, int* prevLink}, key). Not attempted beyond reading the disassembly.
