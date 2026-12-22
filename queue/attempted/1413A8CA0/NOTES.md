
## 2r-m19c (claude), 2026-12-22 10:58:18Z

Emplace(key, owned object) of the unsigned-int hash map; twin of 0x140B1B430 with the owner's out-of-line destructor (0x1413A7D40).
Everything equal but the register that holds the zero for the three pointer clears: r8 in the image, r9 in ours (4 bytes).
Settled: C++14, the allocator's slot read into a local before the call, FindLink with the key by value. No effect on the zero: node built by
constructor, by member stores, through a swap; explicit destructor call on the node or the member; automut sets 1-8.
