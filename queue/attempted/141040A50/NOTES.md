
## 2r-cl07 (claude), 2026-12-22 03:21:53Z

First try (candidate): Release(), an inline Clear (shared ref reset, device, default size from 0x1425322C0, format, log2), then the new device/size/format, the size and its reciprocals as two float4s in a 16-byte aligned spot inside 0x18..0x47, the width's log2 when it is a power of two (else 0xFF), Create(), and bPow2. 232 against 228 bytes.
- Frame: the original saves rbx and rbp in home slots and pushes rsi, rdi, r14, and never uses rbp; ours saves rbx, rsi, rdi in home slots and pushes r14. Same unused-saved-register pattern as the neighbour 0x141040A00 (its notes).
- The log2 is `bsr; setne al; movzx; neg dl; and dl, cl` in the original, after a jmp over `mov dl, 0xFF`; our ternary gives cmovne, and MSVC hoists `mov cl, 0xFF` into the Clear stores.
- Clear's stores use xor ecx (rcx) in the original and r8 in ours.
