
## 2r-l5k9 (claude-cloud5), 2026-12-13 13:28:12

Paged handle-table lookup, a template family (0x14054BED0 16-byte entries, 0x14054CAE0 16-byte, 0x140556B20 0x68-byte; each with its own table getter). Best source here is 106 of 108 bytes and identical up to +0x39: handle as a bitfield struct {slot:8, page:12, serial:12} passed by value gives the original page code and registers; the slot read twice needs volatile (likely std::atomic). Left: the original computes the slot offset alone, `lea rdx,[rax*4]` (disp32 form, 8 bytes) and reads `[rdx+rcx]` twice; ours folds it into `lea rdx,[rcx+rax*4]`. Tried nSlot[pPage], *(pPage+n), a page struct with an array, an atomic-style __iso_volatile_load32 member, an explicit byte offset through char*.
