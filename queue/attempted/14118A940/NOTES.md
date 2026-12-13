
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:56:13

# 0x14118A940 notes (lane 2r-s48u)

Protobuf SerializeWithCachedSizesToArray: field 1 string (0x140713C40), field 2 int32 (0x140719C70), then
unknown fields (0x140A6CCA0, tail call). candidate.cpp is byte-for-byte the same shape and length (102 B);
the only difference is register allocation: the original keeps the output pointer in r8 (copied from rdx at
entry, `mov r8, rax` after each call), ours keeps it in rdx (`mov rdx, rax`). Needed: first has-bit test as
`static_cast<unsigned char>(nHasBits) & 1` (gives `test byte ptr [rcx+0x10],1`), second as
`bool b = (nHasBits >> 1) & 1; if (b)`. Tried: member vs free function, local copy of the output pointer,
inverted unknown-fields test, unsigned value type.
