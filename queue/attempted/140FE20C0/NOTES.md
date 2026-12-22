
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:23:47Z

# 0x140FE20C0 (lane 2, 2r-s48u)
Scalar deleting destructor (vtable 0x1417BA1A0): releases three references, last member first: +0x40 and +0x20
are self-deleting counted objects (DeleteThis at vtable +8 on the last release), +0x30 is destroyed (vtable +0,
flag 0) and freed through the free hook 0x141DE7278 / 0x1407E3030; then GetAllocator()->Free(this) on bit 0.
Best: 17 bytes differ, all register/home-slot choices: the original keeps this in rbx and the +0x30 object in rdi
(ours the other way round), and leaves the rdx home slot unused (rbp at +0x18, rsi at +0x20; ours +0x10/+0x18).
The unused rdx home slot suggests the compiler-generated deleting destructor (??_G) of a class with a virtual
destructor and a class operator delete; a hand-written function with a marker does not reproduce it.
