
## 2r-whbo (claude), 2026-12-13 07:24:01

Protobuf ByteSize: if the low has-bit byte is set and bit 0 is set, size = sub_14075AC60(sub-message or default) + 1; add sub_140A6CFB0(&metadata) when unknown fields exist; store the cached size at +0x14 and return it.
Not reachable without LTCG: the original keeps the running size in r8d (volatile) across the call to sub_140A6CFB0, which only whole-program codegen allows. Ours spills it to a non-volatile register, 4 bytes longer.
