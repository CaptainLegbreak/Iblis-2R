Complete: candidate.cpp has every instruction of the original in 0x50 bytes of frame. The link knew that the 2nd parameter is 1,
the 4th 8 and the 5th null and gave their home slots to locals; three small structs written into stand for that.
What is left is one order beside the dropped argument 1 of 0x1400C4B90 (passed as 1, the value the Debug build passes): ours
sets `mov edx,ecx`, and with it the `mov r9d,8` and `sub r9,rax` come later than in the original, which sets no edx. The checking
tool takes the edx out but not the order ("takes a later argument on the stack"). With a tool that compiles without the
argument this should be equal as it stands.
