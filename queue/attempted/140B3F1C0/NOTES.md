
## 2r-cl07 (claude), 2026-12-22 13:03:32Z

# 0x140B3F1C0

Result: DIFF (352 vs 354). Is-the-handle-live test: status 6 without an enabled pool (+0xA8, +0xC), 10 when the byte-swapped id's slot ((id >> +0x10) & +0x18) is out of range (+0xA8 count), else take the slot's key ((id >> slot+0x20) & slot+0x30), look it up in the pool's hash chain under its SRW lock (+0xB8; buckets +0xC0, keys +0xC8, next +0xD0, bucket count +0xE0, murmur fmix64), 0 when found and 3 when not; returns status == 0.
Remaining differences: the original copies the 16-byte handle with movups (ours movaps), tests the enabled byte with movzx/test (ours cmp byte), and uses rbp/rsi where ours uses rsi/rdi. These look like an out-of-line status function inlined late (LTCG).
Tried: handle with a user constructor, const& parameter plus named local copy, bool accessor, unsigned char flag, passing the handle by reference to the inline (drops the copy).
