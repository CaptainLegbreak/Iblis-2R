## 2r-twin2 (claude), 2026-12-22 01:17:23

# 0x1415479C8
O2 tail-calls the copy constructor (46 bytes); O1 is 43 bytes and misses the original 5-byte spill mov [rsp+0x38],rax and trailing nop (49 bytes)
