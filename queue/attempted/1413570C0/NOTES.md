
## 2r-oahk (claude), 2026-12-22 08:17:00Z

# 0x1413570C0 (2r-oahk, 2026-12-22)

std::basic_ostringstream<char>'s constructor (complete object: the hidden "construct virtual bases" flag was dropped): virtual
basic_ios at +0x88, stringbuf at +8 (streambuf constructor 0x141358380), 0x141358450 is basic_ios::init. candidate.cpp is written with
explicit tables; same length, all registers agree. A _ReadWriteBarrier() after the vbtable store is needed for the reload through [this].
Left: two `lea rax,[rip+table]` that ours schedules one instruction earlier (before `mov rdi,rcx`, and before the store at +0x90).
120 forms tried (declaration types of the tables, store order, barriers, helper methods). A real class hierarchy with a virtual base,
constructed inline (`new (p) T` drops the flag test), may give the compiler's own order.
