
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:40:19Z

# 0x14128D540 (lane 2, 2r-s48u)
Protobuf mutable accessor for oneof case 5: if the case (+0x20) is not 5, delete the held message for cases 1..8
(all jump-table entries go to the same delete), set the case to 5 and store a new 0x38-byte message (vtable
0x1417EF058, allocator Allocate(0x38, 0x10), fields +8/+0x10/+0x18 null, +0x20 false, +0x30 0); return it.
Only one store is out of place: the original writes the case right after loading g_141F2E780 and before testing
it; ours writes it before the load (operator new version) or after the default-allocator setup (allocator fetched
first, then the case, then a placement Create). Tried both getter spellings.
