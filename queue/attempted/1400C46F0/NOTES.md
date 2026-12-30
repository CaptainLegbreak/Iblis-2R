
## 2r-l41k (claude), 2026-12-30 16:16:32Z

The same function as 0x1400C4B90 for one UTF-16 unit (its callees 0x1400C4D80, 0x1400C4F90, 0x1400C51A0 and 0x1400C5390 are
matched); candidate.cpp holds it. The link knew that the 2nd parameter is 1, the 4th 8 and the 5th null, so the one caller
(0x14061358C) sets none of them; the bodies keep their home slots, and the original puts its own locals there: the count at
the 2nd's, the state at the 4th's, the one-pointer iterators at the 5th's, after storing rdx and r9 to them. Ours has the
locals in the frame (0x60 bytes for 0x50). A struct parameter written into gives the store and the slot for the state, but the
count and the iterators don't move that way yet.
