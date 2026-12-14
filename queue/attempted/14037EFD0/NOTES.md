
## 2r-8hy5 (claude), 2026-12-14 13:54:24

# 0x14037EFD0

Sends packet 0x8C (byte id, first unit id, second unit id, the link node's word at +4; packed, 11 bytes) through
sub_140378EF0 with the callback sub_14035EB80 when sub_14037EA50(first, second) finds a link.
best source matches every instruction except the callee-saved register roles: the original keeps the first unit in rdi
and the second in rbx; ours swaps them (7 bytes). Tried getter order, packet store order, locals, and a helper
(the helper is not inlined because of the /GS buffer). Register allocation family.
The tree declares sub_140378EF0's third argument as Unit_14041B130*; it is passed through to the callback, here a packet.
