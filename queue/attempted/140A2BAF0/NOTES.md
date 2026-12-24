
## 2r-l40k (claude), 2026-12-24 03:55:51Z

# 0x140A2BAF0 (2r-l40k): pm_dx12::Device::InitTexture

best.cpp (540 vs 542 bytes): the whole body is in order: pack (0x140A1E870), resource desc (0x140A20740), heap
props, heap flags (0x1000 when +0xA8 is set), initial state (0x140A204E0), optional clear value, then
CreateCommittedResource (slot 27), the error report (0x140A222E0 + 0x140A15620), and when the last argument is set
GetResourceAllocationInfo (slot 25) and 0x140A1F280. Key finds:
- The heap flags stay in r8 across the call to 0x140A204E0: its verified body is in the unit as a
  `static __declspec(noinline)` copy (MATCHING_LESSONS), which fixes that.
- The clear colour is a 16-byte struct copy (movups), so the info's clear field is a union of Float4 and depth/stencil.
- Scoping the Extra local in a block and not naming the allocation info removed the frame pointer and the extra 16 bytes.
Left: the stack slots. The original has extra 0x48, heap 0x58, clear 0x70, desc 0x88; ours has clear 0x48, heap 0x60,
extra 0x78. Declaration order did not move them. Also `test dl` vs our `test cl` for the first result.
