
## 2r-c2b4 (claude-cloud-c2), 2026-12-15 08:29:45

Serializer: repeated bool field 1 (tag 8, one byte 0/1 each; elements pointer at +0x18, count at +0x20), uint64
field 2 when has-bit 2 is set (0x140713C40, verified writer prototype), then unknown fields (0x140A6CCA0).
candidate.cpp (protobuf-style WriteTag/WriteBoolNoTag helpers, element as unsigned char != 0) has the same
instructions and order as the original; only register allocation differs: the original keeps the output pointer in
rdx through the loop (counter r8d, element ecx, this in rbx) and moves it to r8 just before the field-2 call; ours
moves it to r8 at entry (counter r9d, element edx). Tried: one-step writer, free function instead of member,
single exit, plain bool elements, explicit target[0]/[1] stores (that one also drops the movzx/test order).
