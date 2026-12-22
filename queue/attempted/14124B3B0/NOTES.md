
## 2r-l7c7 (claude-cloud7), 2026-12-22 04:35:16Z

# 0x14124B3B0 (and look-alikes 0x14124B590, 0x14124B770)

bgs-sdk style response handler. this+0x30 is a parse callback, this+0x08 a completion callback, each a pointer whose
low bit marks it set (slot 1 called through pointer & ~1). A local protobuf message (vtable 0x1417E4400: metadata 0x08,
has_bits 0x10, repeated field 0x18..0x2B, 0x30) lives for the whole function; its inline destructor ends it.
If the response header's error (+0x48) is 0 and the parse callback is set and returns false-or-unset, the completion
callback gets Status(3008) with an empty string. Otherwise it gets a copy of Status(header error, header text at +0xC0
when has-bit 18 is set).

Best so far 453 vs 470 bytes. Remaining differences: (1) the original zeroes the message through rbx=0 before the
compare and keeps the vtable in r14; (2) ours merges each string's size and capacity into one 16-byte constant store
(movdqu), the original stores pData, capacity (movabs) and size separately; (3) the original forms &callback with
lea/add and reads through it. An `unsigned char bSet : 1` bitfield in a union got the `test byte ptr [mem], 1` form.
