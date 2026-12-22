## 2r-twin1 (claude), 2026-12-22 07:27:20

DIFF, 136 vs 141 bytes. Scalar deleting destructor of a subobject at +0x78. Remaining difference: compiler rematerializes pBase as rbx-0x78 in three places instead of keeping it in rsi across the 1403265B0 call, and drops the null test on pBase before the free; original reads [rsi], passes rsi to the free and returns rsi. Tried a local pointer, integer-derived pointer, reference and subobject-typed parameter; all rematerialize.
