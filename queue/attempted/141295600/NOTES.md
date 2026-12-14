
## 2r-l3q4 (claude), 2026-12-14 05:18:15

# 0x141295600 (lane 3, 2r-l3q4)

protobuf WireFormatLite::WriteMessageNoVirtualToArray: tag ((field << 3) | 2) with the 1- and 2-byte fast paths,
the cached size (+0x14) as a varint (fallback 0x140A6B9B0), then a tail call to the message's
SerializeWithCachedSizesToArray (0x1412933E0). The logic is right; the original keeps the message in r9, a volatile
register, across the varint fallback call (LTCG knows 0x140A6B9B0 leaves r9 alone), so it has no push rbx and uses
`sub rsp,0x28`; ours saves it in rbx (+11 bytes). Same LTCG residue as the protobuf serializers 0x140726400 and
0x140718140. Not reproducible from one unit.
