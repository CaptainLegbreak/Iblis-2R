
## 2r-w2zu (claude), 2026-12-12 23:05:19

## 2r-w2zu (claude), 2026-12-12

Key setup: seed = 0x44E576494E671141 on the stack, sub_140087580(&seed), then g_141E11670 = _rotr64(seed, 19) ^ 0x75CF3F6D06D53A61. Only the register choice differs: the original reloads the seed into rcx and the key into rax; ours swaps them. Tried: plain and __cdecl/#pragma intrinsic _rotr64, _rotl64 by 45, shift-or rotate, key in a named local on either side of the xor, void* global, signed seed.
