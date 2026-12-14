
## 2r-8hy5 (claude), 2026-12-14 19:21:06

# 1411D5C10
Protobuf-style ByteSize: optional string (bit 0, sub_140A6BCC0 + 1), optional uint32 at 0x20 (bit 1, 1 + inline
varint size), unknown fields (sub_140A6CFB0), caches at 0x14. Source shape is right.
Not matchable here: the original keeps nHasBits in edx and the running size in r8d/this in r9 *across* the call to
sub_140A6BCC0 (a volatile register surviving a call), which only LTCG's knowledge of the callee's register use allows.
Ours must save in rbx/rdi, so the prologue and every register differ. LTCG cross-call register allocation.
