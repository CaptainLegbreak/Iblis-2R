
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:50:52

# 0x14053E030 (lane 4)

Vector adopt-storage: frees the old buffer through the allocator from sub_1406DC3E0 (slot 0x20), then sets
begin, end = begin + count, capacity = begin + cap (int elements).

Loading the old begin into a local before the free gives the right prologue and call (first 0x4b bytes equal).
Left: 14 bytes of store scheduling in the tail. The original stores begin before end (`mov [rbx],rdi` right after the
first lea); every one of the six source store orders, a cached-pointer version, an aggregate copy and
unsigned sizes all put the begin store after end. Best is best.cpp.
