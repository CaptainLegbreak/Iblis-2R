
## 2r-8hy5 (claude), 2026-12-14 03:30:27

# 0x140C31A80 (released by 2r-8hy5)

Constructor: empty name string with a 64-byte local buffer (capacity 0x800000000000003F, reserve 0 via
0x14005CEC0), four 0x28-byte slots whose first qword is 1 (0x58/0x80/0xA8/0xD0), and a zero dword at 0xF8.
Logic matches. Remaining difference: the original holds the buffer address in rdx and the capacity in rax
(loaded before the byte store); ours uses rax for the buffer and loads the capacity after. Tried several
store orders, a buffer local, and the 0xF-then-|=0x3F form.
