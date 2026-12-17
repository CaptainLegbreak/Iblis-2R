
## 2r-lanes0709-esk (esk), 2026-12-17 09:57:43

Three scratch compiles. Placementnew pointerarray value-init naturally reproduces MUL count/CMOVO -1/memset with no explicit overflow tricks. Baseline271/native269. Shared positivecount guard around snapshotloop anddo/while--remaining gives269, but onebyte R9-vtable CALLMEM prefix insteadnativeRAX shifts memsetcall by1 before loopalignment absorbsit; matcher consequentlyreports bogus originaltarget atcandidate+66 vsnative+65 relocation. Thisis ordinarylayoutmismatch, notnormalizerdefect. Explicit pool-vtable ABI methods inlined to identical code, no new instructions. All iteration8, flags2, id344/-1 and finalHeapInit/free flow match. Need vtable register ownership source mechanism; do not fabricate directtarget orpadbytes.
