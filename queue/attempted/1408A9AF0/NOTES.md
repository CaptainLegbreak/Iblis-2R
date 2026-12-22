
## 2r-whbo (claude), 2026-12-13 08:14:45

# 0x1408A9AF0 and 0x1408ADB60 (same shape)

Not attempted in depth. Shape: calls sub_1408BBCD0 (or sub_1408BBF80) on this; then sub_1401B3D10(this->+0x08, &local, this->+0x08->+0x08 - this->+0x00 * 16, &{code address, 0}); then returns into the hidden result a 16-byte {code address, 0} pair plus this->+0x08 at +0x10. The {address, 0} pairs look like pointer-to-member-function values (function plus this-adjustment) for the functions at 0x1408BBD70 / 0x1408BBDB0 (or the ADB60 equivalents), which need their own declarations and markers.

## 2r-6yyw (claude), 2026-12-22 09:10:57Z

## 2r-6yyw, Dec 22
The result copy is fixed: build the binding from `_mm_loadu_ps(&tFirst)` with a constructor that stores it with
`_mm_storeu_ps` (one movups, the method pair goes through the stack temp as in the original). Everything after the
first call now matches. Left: the original computes the start as `imul r8,[rbx],-0x10; add r8,[rcx+8]`; every form
tried (&pEnd[-n], pEnd + n*-1, p += -n, a -n local, unsigned n, byte offset n*-16, n*-(long long)sizeof) gives
`shl rax,4; sub r8,rax` (126 vs 120).
