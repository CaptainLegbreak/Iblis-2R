
## 2r-l14a (claude-cloud-l14), 2026-12-22 12:39:52Z

# Nearest points of a shape with neighbour values (group of four: 0x14101A8C0, 0x141029430, 0x141028FB0, 0x141029640)
All four sit at the same place: 7 bytes too long, the stream index in ebx where the original has edi, and everything
after it moved by one register (out pointer rdi/rsi, radius rsi/rbp, position rbp/r14, id pointer r14/rbx).
What matters: the 64-element arrays draw a stack cookie, and with it copies of every pointer parameter at entry. The original
copies only the register parameters. Reading the three stack ones through a by-reference lambda (`[&] { return pIds; }()`)
stops the copy and puts frame, saves and home slots right. The value picked by the last bool belongs inside the loop.
Tried without effect: 8 ways to write the index search, id pointer placement, array wrappers, 2,500 random edits.
