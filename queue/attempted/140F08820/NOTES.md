
## 2r-lym7 (claude), 2026-12-13 00:03:36

Reads a 3-float row from a 16-byte table and maps each through sub_1400C7050. The original keeps rcx, rdx and rax live across the three calls, so the build knew that callee preserves them (whole-program optimization). This toolchain must assume they are clobbered, so ours saves and reloads them.
