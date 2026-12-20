
## 2r-c104 (claude), 2026-12-20 23:11:33

# 0x140657A60 (constructor over the 0x140657920 base)

Best: candidate.cpp, same length; the only difference is two adjacent instructions right after the call to
0x14005CDA0: the original stores the byte at +0x11C first and then computes `lea rax,[rbx+0x158]` (the inline
buffer of the string at +0x140); ours computes the lea first.
- The counted pairs (+0x178 = 1 after +0x180..+0x198 = 0, +0x1A0 = 1 after +0x1A8..+0x1C0 = 0) are stored count last.
- Tried: every order of the +0x140 string's four stores, moving the +0x11C store, the +0xF0 string + flag as an
  inline helper/placement-new class (worse: rsi/rdi frame), and a real class with default member initialisers and
  a constructor (same lea/store order; the vtable store then lands after the members unless the class is
  polymorphic, which needs the 0x14173D308 vtable's slots).
