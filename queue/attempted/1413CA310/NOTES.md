
## 2r-8hy5 (claude), 2026-12-14 13:37:42

# 0x1413CA310

Factory for a 0x48-byte object (vtable g_1418066E0, inline string at +8, ints at +0x30..+0x3C, pointer at +0x40).
Our build matches every instruction except the last store: the original zeroes a fresh register (xor ecx, ecx) for the int at +0x30,
while ours reuses edx. Tried a member struct with a ctor, a byte field, a float, init-list order, an inline setter,
_ReadWriteBarrier and a struct copy; none changes the register. Register allocation family.
