
## 2r-uct3 (claude), 2026-12-19 22:33:03

# 0x140F78910 notes (2r-uct3)

Best source: work/140F78910/candidate.cpp. It differs from the original by 2 bytes: only the rbx save slot, `[rsp+0x10]` in the original against `[rsp+8]` in ours. This is the open home-slot family that MATCHING_LESSONS describes for destructors that drop a refcounted member.

Layout of the source:
- A refcounted smart member at +0x50 whose destructor runs the virtual destructor and then frees through the hook.
- Four 0x10-byte members at +0x60 to +0x90 with out-of-line destructors (0x1407E9A20).
- The base from 0x140F78140, with the vtable and the member at +0x18.
