
## 2r-cl07 (claude), 2026-12-22 11:37:15Z

# 0x140296820

Builds a 0x118-byte text message from a C string: null for an empty string; length capped at 254; allocates from 0x141C1BEE0 (align 16) after 0x14075F1C0, zeroes it, stores length*8+0x7D and that plus the second argument at +0/+4, copies up to length+1 characters into the 0x100 buffer at +0x18 (cut to 255 and terminated), clears the byte after the text and stores 0x140477F20() at +8.

Logic matches. Two differences remain: our compiler trims the memset to start at +8 because the two header stores cover the first 8 bytes, while the original zeroes all 0x118 bytes (tried the memset intrinsic on and off, #pragma function, placement value-init, a computed size); and registers differ (the original keeps the length in rbx and 0xFF in rsi, shrink-wrapping rsi/r14 after the early return).
