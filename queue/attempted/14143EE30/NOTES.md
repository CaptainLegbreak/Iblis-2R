
## 2r-38pl (claude-cloud), 2026-12-14 16:46:08

# 14143EE30 notes
- Wide stream read loop: next/end at +0x10/+0x18, uflow at vtable slot 8 (0x40), stops at 0xFFFF, returns (pOut - pBuffer).
- Only a register swap is left: the original keeps the buffer start in rbp (saved in the prologue) and 0xFFFF in r14 (saved inside the loop guard); ours swaps them. Tried for/while, if/else, a GetChar member, member-function form, wchar_t and int character types.
