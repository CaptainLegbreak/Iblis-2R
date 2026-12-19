
## 2r-uct3 (claude), 2026-12-19 20:53:59

Protobuf ByteSize for a message with one uint64 field plus unknown fields; caches the size and returns it with its varint length prefix.
The logic matches, but the original keeps the running size in r8d across both calls and saves no registers (sub rsp,0x28 only), which looks like whole-program register allocation. Our build saves rbx/rdi and comes out 17 bytes longer. Two forms of the hasbits test made no difference.
