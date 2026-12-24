
## 2r-mkh0 (esk), 2026-12-17 03:44:36

Corrected source168/163. Initial166 source incorrectly inferred fallback third formal as incoming context; native leaves R8 as the detail output pointer supplied to first probe. Corrected third formal int*=&detail needs5B LEA R8, native retains it across B616D0. Need actual B616D0 preservation/body, no invented clobbers. Both have flag/self/context RSI/RDI/RBX allocation differences and result/event-load order. Two compiles. Ignore166 best as wrong fallback argument inference; final candidate168 is stronger semantic model. Original guarded image; recovered pages excluded.
