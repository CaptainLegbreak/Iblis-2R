
## 2r-9zy1 (claude), 2026-12-20 01:51:42

# 0x1412BF7B0: Address::GetHost (the formatted address up to the first ':')

Member function returning String_1400357E0 by value (this in rcx, return slot in rdx): if the address has a name
(length at +0x10), String(name, length) (0x14005CDB0 as the string's constructor); otherwise ToString()
(0x1412BF6B0) into a local, a naive find of ':' (the needle a stack byte, passed by address, count 1), and
String(data, min(pos, size)); the local's destructor frees through 0x140B3AC60 when the top bit of its capacity is
clear.

best.cpp: same logic, 221 of 256 B. The original is less optimised than any form tried: it tests the length with
`cmp [rcx+0x10], 0` and reads it again for the call; it stores ':' to the stack and keeps the inner needle loop
(`j < 1`, needle reloaded from memory) where ours folds both. Tried a while-loop find, the char by const
reference: no change. Like 0x140751C10 this looks like the retail build's profile-guided size optimisation of a
cold function.
