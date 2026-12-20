
## 2r-8osc (claude), 2026-12-20 14:23:21

Under the owner's SRW lock (+0x24F58), removes the shared pointer whose object matches *pHandle from the owner's
vector of 16-byte shared pointers (+0x24F60 data, +0x24F68 count): the last entry is moved into its slot (old
reference released inline), count decremented, the last slot destroyed by 0x1408B51B0; then 0x140954F20(object)
and the handle reset. Best: 25 bytes, register naming only (original keeps the end pointer in rdx and the key in rax;
ours rax/rcx). Tried: for/while/std::find_if forms, swap-style and direct move-assign, C++17, a begin local.
