
## 2r-lym7 (claude), 2026-12-13 00:14:22

# 0x1402CDFE0
Forwarder to sub_1402CDA70 that inserts the constant 1 as the 8th argument. Our body matches, but the original reserves a 0x68 frame where a 10-argument call needs 0x58 (16 bytes of unused locals). Tried an 11-argument callee, local structs and arrays holding the forwarded arguments; the frame stays 0x58.
