
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 11:48:55

# 1411A1F30 (lane 4)
Clear: release +0x18 when has-bit 1 set (0x14073EF30), clear has-bits, then the unknown-field style set at +8: Delete each 16-byte field (runtime 0x140A7D770), count = 0.
best.cpp is 113 bytes and differs in ONE byte only (twice): rdi is shrink-wrap saved at [rsp+0x30] (rcx home) in ours, [rsp+0x38] (rdx home) in the original.
Keys that got it this close: memset of the has-bits array (gives xor eax,eax; mov [rbx+0x10],eax and the shared zero), the runtime callee needs its // 0x marker, the field set as an embedded object with Clear()/ClearFallback().
Tried for the slot: unused 2nd param (no change), 4 params (moves differently), loop in a free inline helper, do-while. Unsolved: likely LTCG inlining of an out-of-line ClearFallback.
