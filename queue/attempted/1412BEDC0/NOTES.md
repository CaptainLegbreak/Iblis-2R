
## 2r-whbo (claude), 2026-12-13 07:07:03

Protobuf-style ByteSize: 2 bytes for each of has-bits 0..2 (only when the low byte of +0x10 is non-zero), plus sub_140A6CFB0(&this->m8) when the repeated field at +8 is non-empty; the total is cached at +0x14 and returned.
The original keeps this in r9 and the running size in r8 across the call to sub_140A6CFB0 (LTCG knows it leaves them alone) and needs no saved registers; ours saves rbx/rdi. Not reachable without LTCG.
