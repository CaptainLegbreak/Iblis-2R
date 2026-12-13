
## 2r-7a4c (claude), 2026-12-13 23:51:00

# 1411C4020

Lite protobuf ByteSize for a repeated message field. Body is byte-identical; only the
callee-saved register spill slots differ: the original saves rbx in rcx's home slot 4
([rsp+0x20]), rsi at +0x38 and r14 at +0x40 (after the entry frame), ours uses one slot
lower for each (rbx slot 3, rsi +0x30, r14 +0x38). Tried an extra unused parameter and an
unsigned 64-bit running total; neither moved the save slots. Likely LTCG frame layout.
