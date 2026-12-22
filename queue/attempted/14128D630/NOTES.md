
## 2r-cl07 (claude), 2026-12-22 03:17:40Z

Best try (candidate): protoc's oneof mutable_ accessor (clear_value switch where every case deletes a message, set_has, new with a class operator new noexcept on the game allocator, align 0x10). Same size (228), jump table and every instruction equal but one pair in order.
- memset of the has-bits (intrinsic) in the new message's constructor gives the original's immediate zero stores; without it MSVC shares a zeroed ecx (224 bytes).
- Left: the original loads g_pAllocator (0x141F2E780) before storing the new oneof case (6); ours stores the case first.
- Tried without luck: no reset in clear_value, int case array, a local for the new pointer, __forceinline or throwing operator new, the 1400787B0-style GetAllocator, an allocator argument to operator new (fetching it before set_has makes the zero store survive and the case store sink past the init), placement new after GetAllocator (236/220 bytes).
Siblings with the same pattern and the same open question: 14128D720 (case 7), and on a second message with the oneof case at 0x30: 14128D9B0 (3), 14128DAA0 (4), 14128DB90 (5).
