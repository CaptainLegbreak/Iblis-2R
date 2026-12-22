
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:14:43Z

# 0x140655E30 ("Safe Screen Percent" setting / 100, default 100)

candidate.cpp: settings flag, SRW lock, thread-safe static whose initialiser constructs the RapidJSON document
g_1420684B0 (0x140069180) and registers 0x1415B9DB0, FindMember, MemberEnd, value read when unsigned. With the
matcher's PGO layout pass it is within 1 byte. Open: the image tests the member's flag byte at +0x1E as
`movzx eax,byte [rdx+0x1E]; shr al,6; test al,1`; ours gives `movzx/shr ax,0Eh` (flags >> 14), `test byte [+0x1F],40h`
(byte or bitfield spellings), and the end pointer's operands come in the other order (nSize loaded first in the image).
Note the bit really is bit 6 of byte +0x1E (kUintFlag 0x40), so flags >> 14 in candidate.cpp is wrong semantically:
use bit 6 of the low flags byte.
