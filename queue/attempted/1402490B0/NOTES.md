
## 2r-l34k (claude), 2026-12-23 21:38:08Z

# 0x1402490B0 (parse the .txt into the callback's records, optionally write the .bin)

best.cpp has all of it (D2_ASSERT(*ppReader), callback by reference, 0x1407D21F0, free reader, .bin write with
0x140241290 and two WriteFiles as 0x1402413D0 does). Left: the frame is 0x10 bigger. The original passes the
callback's count from [rsp+0x30] and later reuses that slot for the file handle (nCount at +0x38); ours gives the
count its own slot (+0x40). It also keeps the record count in ebp and the byte count in r15 (ours swaps them).
Tried: the .bin write in a forceinline helper, Invoke taking const Size& with a temporary, swapping declaration
order of the handle and the count.
