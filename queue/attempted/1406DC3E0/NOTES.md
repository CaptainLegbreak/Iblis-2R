
## 2r-l3q4 (claude), 2026-12-16 15:06:26

Thread-safe function-local static singleton (0x1420649C0, guard 0x1420649F0): ctor stores vtable 0x14173CB78, zeroes +0x8..+0x18
(one movdqu + one qword), InitializeSRWLock(+0x28), stores the same vtable again (derived ctor, vtables folded), atexit thunk
0x1415B9620's sibling stores base vtable 0x14173CBA8 (verified tree declares it as `void sub_000000014173CBA8();`).
Our compile drops the first vtable store and all three zero stores before the import call (the static is known zero-initialised),
125 vs 152 bytes. Tried: ctor-body stores, base class with member-init list. Untried: an opaque base ctor, members with
out-of-line-looking types (blz vector), aligned storage + placement new.
