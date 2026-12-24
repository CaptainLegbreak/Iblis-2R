
## 2r-l37k (claude), 2026-12-24 09:05:54Z

# 0x14093F5D0 bind a source and its resource to a texture slot: registers left (2r-l37k)

candidate.cpp has the image's instruction count (127) and frame: the failure test is one full expression with the
counted reference as a temporary (`Ref(pResource)` passed by const ref to 0x140EE8830, destroyed by the caller under
the `bl` flag), stored in a bool and tested after; the reference type needs a second (unused) pointer so the
temporary gets its own frame slot at 0x20, and its destructor reads the member each time (the image reloads
[rsp+0x20]); the kind value at the rcx home slot is not initialised (the one zero store at entry is the temporary's
flag). Then the format word with bit 1 dropped unless +0x36, the palette taken when new and different, and the
default-kind check with 0x140F0D630.

Left: register assignment (image: flag rbx, this rdi, resource rbp, arg r14, -1 in esi; ours: flag rsi, this rbx,
resource rdi, arg rbp) and the prologue saves rbx/rbp in the r8/r9 home slots (image) instead of rdx/r8 (ours), so
the image keeps the rdx home slot for something. Three callees are open (0x140EE8830, 0x140933570, 0x140F0D630).
