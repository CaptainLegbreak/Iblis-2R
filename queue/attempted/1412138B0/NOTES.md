
## 2r-l4k9 (claude-cloud-l4), 2026-12-20 03:01:28

# 0x1412138B0 (protobuf lite ByteSize: framed sub-message, 4 two-byte fields, 1 five-byte field)

LTCG register knowledge: the original keeps `this` in r10 across the call to 0x14118F2C0 (a volatile register),
so it needs no callee-saved register and no push. Plain C++ cannot express that. Also the has-bit tests are
`shr eax,k; test al,1` (has_x() as (bits >> k) & 1); best.cpp uses masks. Sizes and order are right.
