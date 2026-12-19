
## 2r-pty9 (claude), 2026-12-19 23:55:50

Adaptive Huffman weight update (Storm TSLink list, terminator at +0x50A0, swap count at +4). Best source has the same size and instruction sequence; only register allocation differs.
Original keeps this in rdi, the node in rdx (parameter register), zero in rsi, list head in rbx, the unlink's prev link in r11 (3 callee-saved regs). Ours moves the node to r8 and needs rbp as a fourth callee-saved reg.
Needed: cache existing->m_prevlink in LinkBefore, and the node's parent before the child fix-ups.
Tried without effect: scan loop shapes (for/while/pre-read/infinite), weight pre-increment or re-read, while vs for outer loop, three NextLink forms.
