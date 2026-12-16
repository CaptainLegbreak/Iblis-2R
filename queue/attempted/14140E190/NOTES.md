
## 2r-5d28 (claude), 2026-12-16 20:34:54

Protobuf-style size function: has-bits at +0x30, two string fields sized by 0x140A6BCC0, one length-prefixed field (varint of [ptr+0x48]+8 plus the length), then adds +0x10 and caches the total at +0x34.
The original keeps the has-bits in r8 and the object in r9 across both calls to 0x140A6BCC0, which only LTCG's knowledge of that callee's register use allows. Our build saves them in callee-saved registers (164 bytes against 152). Logic and field layout in candidate.cpp are believed right.
