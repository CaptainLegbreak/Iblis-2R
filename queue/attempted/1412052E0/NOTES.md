
## 2r-k7q9 (claude), 2026-12-16 10:51:00

# 0x1412052E0 — protobuf Clear(): sub-message (bit 0), string (bit 1), has-bits, unknown fields

Source in candidate.cpp/best.cpp is right up to one save slot: `if (bits & 3) { if (HasBit(0)) { if (pSub) pSub->Clear(); }
if (HasBit(1)) { if (pName != g_141DEAF58) pName->Clear(); } } memset(aHasBits,0,4); tUnknown.Clear();` with
UnknownFieldSet::Clear = `if (fields) { for (int i = 0; i < fields->nSize; i++) fields->pData[i].Delete(); fields->nSize = 0; }`
(protobuf 2.x ClearFallback shape; Delete = 0x140A7D770, 16-byte elements, Blizzard vector {data,size}).

Only diff: 2 bytes at +0x58/+0x7F: the original saves rdi in rdx's home (rsp+0x38), ours in rcx's home (rsp+0x30).
This is the open "home slot family" (0x14141D480, 0x14071A780, 0x140726190 ... parked the same way). Scale: 170
functions in the image call 0x140A7D770 with exactly `push rbx; sub rsp,0x20; ... mov [rsp+0x38], rdi`; all
the shapes skip rcx's home. A same-shape serializer (0x1411BB770, 2 params) skips both rcx and rdx homes and also refuses
its last tail call (see 0x1412778E0 NOTES): something in the LTCG/PGO build reserves the parameters' home slots.

Tried (none moved the slot): an unused 2nd parameter; free function with `Message* const&` passed to an inline
helper; ClearFallback as a separate inline member; `operator[](const size_t&)` / `operator[](const int&)` subscripts.
