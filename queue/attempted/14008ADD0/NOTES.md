
## 2r-5d28 (claude), 2026-12-22 03:36:27Z

# 0x14008ADD0 notes

Hash-map emplace on an unsigned-int key: builds a 0x40 node first (key plus an empty callback slot, an int and a
bool, value-initialised), looks the key up with fmix64, frees the new node if the key exists, otherwise links it and
grows the table when the load factor is passed. Returns {node, bucket, end, inserted}.

best.cpp: 549 vs 553 bytes; every instruction is right except register choice. Retail reads the key into ecx before
it loads the second hash constant, so the key pointer's register (r14) is reused for 0xff51afd7ed558ccd and the frame
saves 7 registers (rdi goes to the home slot). Ours loads both constants first, needs r13 as well, and pushes rdi.

Things that set the slot/value stores right: Slot ctor sets only nValue = 1, Value has NSDMIs int = 0 and
bool = false, and the Node ctor value-initialises the Value with tValue(). Result and iterator need constructors
(as in 0x140097B70) for the result stores to come out in retail order.

Tried with no change: C++17, by-value key in the Node ctor, an inline BuyNode helper, hash by const reference, full
fmix64 with the leading shift, a while-loop lookup, a pointer key parameter. tValue{} and assigning pNext in the
ctor body are worse.
