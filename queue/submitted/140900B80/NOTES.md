Copies 64 bytes from pHolder+8 into a stack temporary and passes its address to 0x140900360.
Passing a temporary `PairRange(pHolder->tRange)` bound to `const PairRange&` emits `movups` stores to `[rsp+0x20..0x50]`, whereas a named local or by-value parameter emits `movaps`.
