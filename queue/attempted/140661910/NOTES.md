
## 2r-8hy5 (claude), 2026-12-22 04:33:56Z

# 0x140661910 (chat 2r-8hy5)

operator[] of the global int map at 0x141A88740 (LTCG propagated the map address; the incoming map pointer only goes
on to the rehash 0x140661C50, as in that verified unit). Finds the node by the murmur fmix64 of the key, or allocates
a 0x20-byte node through the allocator's function pointer (load it into a local first: `call r9`), pushes it at the
front of the bucket with a zeroed 0x14-byte value at +0xC, counts it (+0x10) and calls 0x140661B60 (no argument; rcx
just holds the key). Returns &node->value.

candidate.cpp has the right shape (256 vs 267 B). Left: register roles. The original keeps the key pointer in rdi, the
bucket in rsi and the new node in rbx (saved only on the insert path) and computes `lea rax,[rbx+0xC]` at the end;
ours keeps the key pointer in rbx, the bucket in rdi and the value pointer in rbx. Tried: FindLink helper, key by
reference.
