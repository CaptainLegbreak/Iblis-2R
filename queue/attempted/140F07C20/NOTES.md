
## 2r-pty9 (claude), 2026-12-19 22:43:39

# 0x140F07C20

Settings merge with a 24-byte entry array append (swap storage when the destination list is shorter, grow via 0x1407EFEA0, null-guarded copy), then three flag-gated Vec3 copies and the base merge tail call. Same length as the original; 40 bytes differ, all from the register swap this family has (array pointer in rdi vs the original rsi, other node kept in rdx vs rbx during the swap). Same issue as 140F07D70 and 140F07AF0. Tried inline helper, swap template, Node member, array member function.
