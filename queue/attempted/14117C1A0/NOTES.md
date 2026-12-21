
## 2r-8hy5 (claude), 2026-12-21 01:16:31

# 14117C1A0 notes (2r-8hy5)
Protobuf packed repeated uint64 (field 1): elements ptr @0x18, count @0x20, cached size @0x28. If count > 0 write
tag 10 and the cached size (140A6BA30), then WriteVarint64 (140A6BC10) per element (count reloaded each pass),
then unknown fields (140A6CB10 tail call). Same instructions; 29 bytes differ by register permutation
(original: this in rsi, index in ebx, offset in rdi, frame 0x30 with rdi saved in the local area). Tried index
forms and a while loop.
