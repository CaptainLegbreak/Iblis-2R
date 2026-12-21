
## 2r-8hy5 (claude), 2026-12-21 05:13:36Z

# 14140F720 — make_shared of a 0x48-byte object (memset-then-construct, like matched 1413FA200)

Object: vptr g_1418000F0 (set after construction), short string at +8, int at +0x30, then
two {int,int} pairs at +0x34 / +0x3C (the original stores them as unaligned qwords at
block +0x44 / +0x4C, then the int as a dword from a second zero register). Best (185 vs
195): pairs + body int + non-volatile vptr gets the ctor stores right. Left: the original
keeps all five memset qwords (block +0x30..+0x50) and has no zero store to the vptr; ours
drops the two that the pairs overwrite. Tried a volatile vptr, memset from the string,
init-list int.
