
## 2r-l41k (claude), 2026-12-30 16:16:32Z

The same function as 0x1400C4B90 for one UTF-16 unit (its callees 0x1400C4D80, 0x1400C4F90, 0x1400C51A0 and 0x1400C5390 are
matched); candidate.cpp holds it. The link knew that the 2nd parameter is 1, the 4th 8 and the 5th null, so the one caller
(0x14061358C) sets none of them; the bodies keep their home slots, and the original puts its own locals there: the count at
the 2nd's, the state at the 4th's, the one-pointer iterators at the 5th's, after storing rdx and r9 to them. Ours has the
locals in the frame (0x60 bytes for 0x50). A struct parameter written into gives the store and the slot for the state, but the
count and the iterators don't move that way yet.

## 2r-l41k (claude), 2026-12-30 16:26:11Z

Complete: candidate.cpp has every instruction of the original in 0x50 bytes of frame. The link knew that the 2nd parameter is 1,
the 4th 8 and the 5th null and gave their home slots to locals; three small structs written into stand for that.
What is left is one order beside the dropped argument 1 of 0x1400C4B90 (passed as 1, the value the Debug build passes): ours
sets `mov edx,ecx`, and with it the `mov r9d,8` and `sub r9,rax` come later than in the original, which sets no edx. The checking
tool takes the edx out but not the order ("takes a later argument on the stack"). With a tool that compiles without the
argument this should be equal as it stands.
