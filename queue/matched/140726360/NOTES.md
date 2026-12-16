# 0x140726360

Protobuf SerializeWithCachedSizes for a message with a varint64 field 1 (+0x18) and a bool field 2 (byte at +0x20, sent as 'b != 0'), then unknown fields via 0x140A6CB10(&metadata, out) as a tail call.

Key: the has-bit tests go through a generic inline HasBit(bits, n) = (bits[n/32] >> (n%32)) & 1, re-read each time. That gives the original's 'test byte [rcx+0x10],1' for bit 0 and 'mov eax; shr eax,1; test al,1' for bit 1. Plain masks, bitfields and '(x>>1)&1' all fold to 'test al,2'.
