
## 2r-pty9 (claude), 2026-12-19 23:17:07

# 0x0000000141178F40

Protobuf-style serializer: fixed32 fields 2, 3, 4 (has bits 0-2, via sub_0000000140A6C720), repeated sub-messages 7 and 9 (via the matched sub_000000014118E7D0), repeated sub-message 11 written inline (tag 0x5A, cached size varint, then the child's fields 1 and 2 and its unknown fields), fixed32 field 12 inline (has bit 6), then unknown fields. Helpers and layout copied from the matched 141178010 / 14118E7D0.

Best candidate is 488 vs 489 bytes and every instruction matches up to the end except two things. The original ends with `call sub_0000000140A6CCA0; add rsp,0x38; ret` where ours tail-jumps (that is the 1 byte), and the original's frame is 0x38 with rsi/rdi saved inside it and rbx in the r8 home slot, while ours is 0x28 and uses the rcx/rdx/r8 home slots. Both point at something in the original that blocks the parameter home slots and the tail call (an address-taken parameter that was later optimised out, or a different outer signature). Reading field 12 before writing its tag (inline Fixed32 helper) fixed the load order; passing pTarget by reference into the unknown-fields helper made it worse (486).
