
## 2r-cl07 (claude), 2026-12-22 12:35:47Z

# 0x14042A9E0

Result: DIFF, 13 bytes; register swap only. The original keeps the state in rbx and the args in rdi; ours is the reverse.
Body: call 0x14036B1F0(state, args), then remove the unit's id (or -1) from the three 32-entry id lists at +0x20, +0xA4 and +0x128 (List::Remove as in verified 0x140424F60, inlined three times).
0x14036B1F0 really reads both arguments (rcx+0x8, rdx+0x18 at 0x14036B200); declaring it void() as 0x140424F60 does gives 49+ differing bytes, so this unit declares (state, args) with an iblis: differs line.
Tried: free and member forms, break vs return in Remove, unit pointer local, one-argument callee.
