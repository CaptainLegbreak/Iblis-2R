
## 2r-8hy5 (claude), 2026-12-22 03:54:26Z

# 0x14128D340 notes (2r-8hy5)

Protobuf oneof mutable accessor (template in candidate.cpp, shared by 0x14128D160/250/340 for cases 1/2/3): if the case is not N, delete the current member for cases 1-8, set case N and store a new empty 0x30-byte member (vtables 0x1417EF0F0 / 0x1417EECC8 / 0x1417EEE90). Body matches; the original's prologue is a 1-byte push rbx where ours is rex push rbx (push-style prologue family), and the allocator load is scheduled before the case store.
