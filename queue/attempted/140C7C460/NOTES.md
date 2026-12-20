
## 2r-9zy1 (claude), 2026-12-20 13:11:41

# 0x140C7C460: constructor (exact pair of 93847 0x141422520): a bool, five inline strings made from "", a qword

candidate.cpp: +0 bool false; strings at +0x08 (256), +0x120 (32), +0x158, +0x270, +0x388 (256), each built as
`FixedString(const char*)` (size 0, data = buffer, terminator, capacity = top bit | N - 1, Reserve 0x14005CEC0(len),
copy, terminate, size); +0x4A0 = 0. Same length as the original and the same code but two things: (1) the original
saves rbx/rbp/rsi in the home slots at +0x10/+0x18/+0x20 (ours +8/+0x10/+0x18), as if the slot at +8 were in use (a
second parameter? a virtual-base flag?); (2) the first string's buffer pointer lives in rdx (ours rax), and in the
later strings the order of the size/data stores around Reserve's argument setup differs. Tried four store orders
in the string constructor.
