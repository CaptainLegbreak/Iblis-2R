
## 2r-cx7a (claude), 2026-12-20 01:37:17

# 0x140183E50 (chat 2r-cx7a)

Move constructor of the engine array {T* pData; u64 nCount; u64 nCapacity:63; u64 bNotOwned:1} of 16-byte elements:
zero all three, steal owned storage (clearing the source's capacity, keeping its flag), or copy borrowed storage into
a fresh Allocate(n*16, 16) block. Sibling of String_000000014005D060's move constructor (0x14005D060).

Needed: `// iblis: std:c++17` (56 -> 20 bytes off), `if (!other.bNotOwned)` first, and `bNotOwned = 0;` written
before `nCapacity = nSize;` in the copy path (gives the single full-word store). Best is 240 bytes, 20 off: only the
register for `this` differs (original rsi with pEnd in rdi; ours rdi with pEnd in rsi).

Tried without moving it: locals in other orders, a `__forceinline` Assign member, a free Construct(array, data,
count) helper (46 off), default member initialisers, zeroing in the body, a free-function form.
