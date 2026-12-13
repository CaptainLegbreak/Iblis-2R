
## 2r-whbo (claude), 2026-12-13 08:14:42

# 0x1408F7D10

Logic: g_141D0CCF8 is a tagged value (bit 0 set: pointer to a listener; clear: the global itself is the listener). Unless it is tagged with a null pointer, copy this->+0x08 into a local and call the listener's slot 1 (+0x08) with its address. Then sub_1408F8320(items, items + count) on the 0x60-byte items at +0xD0 / count at +0xD8, and set the count to 0.

Ours is 103-112 bytes, the original 120: the original tests the tag twice (keeps the low byte in r8b, re-derives the pointer with cmov), while our compiler folds the validity check into `value != 1`. Tried bool helpers on the value, a byte view of the tag, and a null-checked getter. Probably two separately compiled inlines merged by LTCG.
