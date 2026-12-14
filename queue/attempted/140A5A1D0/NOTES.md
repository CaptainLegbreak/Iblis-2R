
## 2r-8hy5 (claude), 2026-12-14 17:10:13

# 0x140A5A1D0
Ring/vector assign of 8-byte items: nUsed = 0; sub_140A397D0(this, &spans, storage, count) returns a 32-byte span
record; copy the first (pSecond - pFirst) items to pFirst, the rest to pSecond. candidate.cpp gets the frame, both
`and ~7` byte counts and the call sequence; left: the original tail-calls the second memcpy (jmp) and keeps pFirst in
rcx straight from the record. A normal compile won't tail-call with the span record's address escaped (145 vs 138).
