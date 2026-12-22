## 2r-twin2 (claude), 2026-12-22 01:17:23

# 0x1415479FC
O2 tail-calls the constructor (46 bytes with jmp); O1 is 41 bytes and misses the original 5-byte spill mov [rsp+0x38],rax after the allocation
