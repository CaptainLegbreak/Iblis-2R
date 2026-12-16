# 0x140267D80 move elements out and free
- Element must not be a char array: with char data every store may alias pThis, so the end pointer is recomputed each iteration. Use long long[9] and compute the end once.
