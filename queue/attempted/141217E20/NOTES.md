
## 2r-uct3 (claude), 2026-12-19 23:01:43

# 0x141217E20

A protobuf ByteSize with one optional sub-message (has-bit 0, field at +0x18, default instance's +0x18 when null),
then the unknown-field size from 0x140A6CFB0, cached at +0x14. candidate.cpp is the shape of the verified
0x1411E5140 and is 156 bytes against 153.

The original keeps the running total in r8d across the call to 0x140A6CFB0 (`xor r8d,r8d` ... `call 0x140a6cfb0;
add r8d, eax`): LTCG knew that callee leaves r8 alone. A standalone unit has to keep it in a saved register (we use
rbx and push rdi), the "value kept in a volatile register across a call" case in MATCHING_LESSONS.md. The same holds
for its five siblings in this batch (0x141217E20, 0x141215AC0, 0x1411E2ED0, 0x1411E57A0, 0x1412149B0,
0x1411BE570), which differ only in the sub-message's size function and default instance.
