
## 2r-l4k9 (claude-cloud-l4), 2026-12-19 22:56:46

# 0x1410F5730 notes (lane 2r-l4k9)

Scalar deleting destructor of a holder whose member message (at +8) has an owned submessage (deleted unless it is the default instance at 0x141E0FF70), a repeated field and metadata; frees the holder through the default allocator when bit 0 of the flags is set.
best.cpp has the same bytes except the order of two instructions: the original copies this into rbx before the vtable store, ours after. Tried a member-message local, direct member access and an explicit member destructor call. A compiler-generated ??_G from a virtual destructor may be the original shape, but its symbol cannot carry a marker.
