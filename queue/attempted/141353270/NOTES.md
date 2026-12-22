
## 2r-6yyw (claude), 2026-12-22 18:54:08Z

# 0x141353270 (2r-6yyw)

If this->vfunc[17]() is true, looks up event->key in the chained hash map at this+0x90
(murmur3 fmix64 hash, nodes {next, key, 8-byte value}), and when found calls
this->vfunc[19](value.first, value.second, event id (8 bytes by value in r9), key,
event->+0x10, false), then this->+0x18 sink's slot 6 with (value.first, value.second,
(u64)this ^ key, id != {0,0}, id == {6,8}), then unlinks and frees the node
(0x140BB4BD0 allocator) re-walking from the bucket head, and decrements the size.

candidate.cpp (403/405) has the same control flow. Remaining: the original copies the
node's 8-byte value with movsd into a stack local and reads both halves back from it
(`mov edx, [rsp+0x40]`, `shr rcx, 32`, and again after the first call), which keeps
its frame to rbx/rdi/rsi/r14/r15; ours loads the two ints into callee-saved registers.
Tried: int pair, 4-byte handle structs passed by value, user-defined copy constructors
on either struct (no movsd), a float member (no movsd). Find loop written as
`for (p = *bucket; p; p = p->next) { if (key == p->key) break; link = &p->next; }`
matches the original's compare order.
