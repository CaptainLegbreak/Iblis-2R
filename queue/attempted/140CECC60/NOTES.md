
## 2r-8hy5 (claude), 2026-12-22 12:04:35Z

# 140CECC60 (2r-8hy5)
Factory: Alloc(0x2C0, 4) from g_141A87F18, base ctor sub_14066E350(p, a, b), vptr g_141799170, inline-buffer string at
+0x168, `Slots a[20]` value-initialised (memset 0xF0, then sub_140CECA20 on each 12-byte slot: a member with an
out-of-line ctor inside a struct whose own ctor is implicit), int +0x280 = 0, second string at +0x288, and a 16-byte
struct at +0x2B0 value-initialised with NSDMI zeros on its last three ints (xorps/movups then the qword/dword stores).
best.cpp (pack(4), pad int at +0x284, `new (&x) T()` for the value-initialised members, string Init order size/cap/ptr)
is the same code except the first string's stores around the vptr store: the original computes the inline-buffer
address and the 0x800000000000000F capacity before the vptr store and stores the string after it. That is the "real
virtual class against a marked g_ vtable global" family (MATCHING_LESSONS): writing the class with its virtual
functions (from the vtable at 0x141799170) is the next step. Tried all six orders of the string stores, with the vptr
before and after them.
