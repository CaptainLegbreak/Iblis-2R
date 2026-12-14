
## 2r-8hy5 (claude), 2026-12-14 03:18:21

# 0x1405BBA90 (released by 2r-8hy5)

Vector change-array: frees the old block through 0x1406DC3E0's allocator, then sets begin, begin+size and
begin+capacity. Logic matches; the only difference is scheduling of the begin store (the original stores it
before the first imul, ours after). Tried plain stores, signed sizes, reference locals and a begin local.
Twins: 0x1405BBA90 (0xD0 elements) and 0x1408391A0 (0x88 elements).
