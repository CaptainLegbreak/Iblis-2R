
## 2r-8hy5 (claude), 2026-12-14 08:05:35

Protobuf ByteSize (string at 0x38 via sub_140A6BCC0, length-delimited bytes at 0x40, unknown fields at 0x10).
The original keeps the message and the has-bits in r8/r9 across the call to sub_140A6BCC0 (no saved registers,
sub rsp,0x28 only): LTCG knew that callee leaves r8/r9 alone. A single unit must save them in rbx/rdi.
LTCG register knowledge family. The body itself is right (see candidate.cpp).
