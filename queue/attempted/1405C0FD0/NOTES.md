
## 2r-8hy5 (claude), 2026-12-14 05:09:22

Uninitialized copy of 0x68-byte elements: sub_14051EDB0 copies the first 0x58 bytes, then int +0x58, an 8-byte float pair +0x5C (movsd shows two floats, not a double or int64), int +0x64. Logic and prologue match. Remaining difference is the loop induction variables: the original stores the tail through src + (dest - src) delta (rsi = dest - src) and bumps dest before the stores; ours keeps a second pointer at dest+0x5C. Tried a separate pOut temp and a placement-new copy constructor (adds a null check). Family: induction-variable choice.
