
## 2r-7a4c (claude), 2026-12-22 10:46:39Z

# 0x140576310 notes

Swap-remove of a 0x30-byte entry {key whose moved-from value is g_141658BC0, handle array with one inline
slot} from the vector at +0x38/+0x40: move the last entry into a temporary, move-assign it into slot nIndex,
destroy and pop the last, destroy the temporary (0x14057EC00 moves arrays, 0x14057EB70 destroys them).
candidate.cpp gets the calls, the self-checks and the /GS cookie (char inline buffer); 238 vs 242 bytes.
Still different: the original addresses the frame through r11 (mov r11,rsp; lea rcx,[r11-0x40]) and stores the
temporary's size (0) and capacity (0x8000000000000001) as two qword stores; ours uses rsp and merges both into
one movdqu of a constant. A bitfield capacity did not split the stores.
