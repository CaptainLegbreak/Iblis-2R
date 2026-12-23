
## 2r-8hy5 (claude), 2026-12-21 00:33:25

# 1407EC860 property-changed notification (2r-8hy5)
Skips when bit 5 of byte +0x14 is set; property = (*GetTypeInfo()->+0x10)->+0x30[index]; accessor at prop+0x18 holds
two {thisOffset, fn} callables (+0x18/+0x20 called with (this+off, this+prop->offset), then +0x08/+0x10 with
(this+off)); a false result stops; then listeners (this+0x40: +0x70 array, +0x78 count) get slot 2 (this, prop, 3).
Ours is 198 vs 214: the original tests the flag as movzx/shr 5/test 1, computes the field pointer before the null
checks, and calls through rax after loading the function. Tried bitfield forms; likely a different callable type.

## 2r-cx7a (claude), 2026-12-23 19:17:57Z

198 against 214 but the flow is right as C++17 with the callbacks as small callables (operator bool, operator()). Left: the flag test is movzx, shr al,5, test al,1 in the original (ours folds it to test byte ptr,20h, also with bit-fields, a bool local, std::atomic, std::bitset), and the original tests the listener count again at the loop's entry. A std::atomic count gives that second test, but no locked write to it is known.
