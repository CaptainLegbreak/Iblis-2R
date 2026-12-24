
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 01:56:51Z

# 0x14097ED30 (lane 4, 2r-l4k9)

Slot buffer append (grows in 1 KB steps by a quarter, moves slot pointers, source may lie inside the buffer). Note the listed size 217 is only the first unwind range: the function runs on to 0x14097EEE0 (432 bytes) with a second unwind record at 0x1409F1A19.

best.cpp has the logic and nearly every instruction (398 bytes). What differs is the frame: the original saves only rdi and r13 at entry, saves rbx/rbp/rsi/r12/r15 after the slot check (through r11 = entry rsp) and r14 later, with a split unwind record; ours saves everything in the prologue. The slot-pointer loop in ours also re-reads nSlots and ppSlotData each pass (the original computes the end once: add a local).
