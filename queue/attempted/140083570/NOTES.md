
## 2r-djd1 (claude-cloud-l3), 2026-12-13 17:59:10

# 0x140083570 (lane 2r-djd1)
Returns a function-local static of three qwords (0x141F71C10..0x141F71C20, guard 0x141F71C28) that the guard's
initialiser zeroes with xor eax,eax and three stores, then registers an atexit thunk (0x1415AD920) that tail-calls
0x14005E5C0 with &s (a destructor: if bit 0 of the first qword is set it frees through an allocator's vtable slot 4,
then stores 1 to the first qword).
Ours (`static Holder s;` with an inline ctor zeroing the three fields, in the init list or the body) is 89 vs 112
after match.py's PGO layout: the compiler turns the all-zero ctor into constant initialisation and drops the three
stores and the xor. The original kept them, so its ctor was probably not visible as constant in this unit (defined in
another unit and inlined by LTCG, or the type has a member that blocks constant init). Next try: a member type
whose ctor the compiler cannot fold.
