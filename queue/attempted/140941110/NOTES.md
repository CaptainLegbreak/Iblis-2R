
## 2r-oahk (claude), 2026-12-22 08:04:41Z

# 0x140940BD0 / 0x140941110 (2r-oahk, 2026-12-22)

Same source for both (the pass object's fields sit 0x2C0 further in 0x140941110). Same length; every instruction agrees except
that the original holds the command pointer in rdx and loads each {pointer, count} pair with both loads first
(`mov rax,[pass+270]; mov ecx,[pass+278]; mov [rsp+20],rax; mov [rsp+28],ecx`), where ours loads and stores one member at a
time through eax and so keeps the command in rcx. 35 bytes, all from that. About 25 ways to build the pair (constructor
forms, setters, by-value and by-reference helpers, conversion operators, locals for one or both, copy constructors, C++14/17) all
give the same code. The same pair copy is likely in the other callers of 0x14093F9D0 (0x140945330 and its neighbours).
