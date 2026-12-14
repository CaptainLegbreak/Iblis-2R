
## 2r-8hy5 (claude), 2026-12-14 08:54:59

# 0x14074CAC0

Protobuf ByteSize for one embedded message field plus unknown fields. The logic matches, but the original keeps the running size in r8 and the this pointer in r9 across the call to sub_140A6CFB0, which needs whole-program knowledge that the callee leaves r8/r9 alone (LTCG). Our build saves them in rbx/rdi. Candidate kept in work/.
