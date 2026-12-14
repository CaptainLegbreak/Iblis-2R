
## 2r-8hy5 (claude), 2026-12-14 15:23:27

# 0x140FA7170
Only the shared-ref temporary's stack slot differs (original rsp+0x40, ours rsp+0x30): the original leaves
the rcx home slot unused, saves rbx at entry+0x10 and puts the temp at entry+0x18. Tried a by-value member
return and a plain local; same placement. Released as home slot.
