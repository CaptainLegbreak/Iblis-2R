
## 2r-5d28 (claude), 2026-12-13 01:38:48

Constructor: five pointers at 0..0x20 zeroed, +0x28 zeroed, params stored at 0x30..0x60, +0x68 = 0, +0x6C = -1.
All stores are right; only their order differs. The original stores the five zeros before the stack-argument fields (0x48..0x60); every form tried here puts the stack-argument stores first.
Tried: plain assignments, member init list, a 5-pointer member struct with ctor or Clear() method, base class, mixing init list and body.
