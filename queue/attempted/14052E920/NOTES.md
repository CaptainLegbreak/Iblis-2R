
## 2r-38pl (claude-cloud), 2026-12-14 15:37:15

# 14052E920 lessons
- Paged id table lookup: table = 0x140536100(owner); page = (id >> 8) & 0xFFF checked against a vector of page pointers at +8/+0x10; slot = page[id & 0xFF]; if its low 20 bits are not 0xFFFFF return &entries(+0x38)[slot] (entries 0x2C bytes), else tail call 0x14052E9B0(table, owner, id).
- DIFF 25: the original reads the slot dword twice ([rdx+rcx] with rdx = slot*4 from a separate lea) and keeps the table in r9 / page index in rcx. Plain uint, a bitfield union and a std::vector-like wrapper with a slot reference all CSE the read into one load and swap registers.
- Next idea: something between the two reads that MSVC treats as a possible write (a slot accessor taking the page by reference, a non-inline-looking helper), or an atomic/volatile slot type if the tree has one.
