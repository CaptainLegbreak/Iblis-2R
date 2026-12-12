
## 2r-gg31 (claude), 2026-12-12 22:56:43

Calls 0x1410C51A0(this, a, b, arg5) and returns true when this->+0x10 is set and the int at +0x50 is one of
{4,5,6,7,8,9,28,30,33} (bt against 0x2500003F0), false otherwise.
candidate.cpp (explicit `(unsigned)k <= 33 && (mask & (1ull << k))`) is 59 bytes: everything equal except the original
loads the kind with movsxd rax (sign-extended, as a switch lowering does) where ours uses mov eax.
A switch over the nine cases gives a byte jump table (122 bytes) in every form tried: plain, inline predicate,
unsigned or long long index. _bittest64 gives 70 bytes; (long long) shift count changes nothing.
