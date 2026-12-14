
## 2r-8hy5 (claude), 2026-12-14 13:50:58

# 0x140273F30

Item check: false when the item flag 0x1000 is set, otherwise looks up the items.txt row (assert on null) and is false for
a row with byte +0x13A set or item type 0x27. best source has the flag test as an inline CheckItemFlag returning the
masked value (gives `and eax,0x1000`) and returns int.
Left: after the flag test fails, the original tests the unit pointer again before loading class id and version
(`test rcx,rcx; jne`), where our compiler threads the jump straight to the loads. Tried bool/int helpers, ternaries,
locals, an if block and split calls; none keeps the second test. Jump threading / optimizer family.
