
## 2r-8hy5 (claude), 2026-12-14 17:15:20

# 0x140CEC390
Factory like 140CBC330 (matched): Alloc(0x1B0, 4) from g_141A87F18, base ctor sub_140190540(p, a, b), derived vtable g_1417944E0, zero +0x1A0 and +0x1A8. Logic is right; the original zeroes the two fields with imm32 stores (mov qword [m], 0) where a normal compile shares one xor register (132 vs 138). Tried field types and statement order; likely the fields come from separate inlined member constructors.
