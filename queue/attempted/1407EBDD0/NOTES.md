
## 2r-8hy5 (claude), 2026-12-14 08:57:15

# 0x1407EBDD0

Tears down a global state (buffer, critical section, the state itself, each freed through the free hook at 0x141DE7278 or sub_1407E3030). Logic and every instruction match except that the original saves and restores rsi in the shrink-wrapped block without ever using it (an extra spill left by whole-program optimization). Local-copy and forceinline variants did not bring it back. Candidate kept in work/.
