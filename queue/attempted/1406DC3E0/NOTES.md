
## 2r-l3q4 (claude), 2026-12-16 15:06:26

Thread-safe function-local static singleton (0x1420649C0, guard 0x1420649F0): ctor stores vtable 0x14173CB78, zeroes +0x8..+0x18
(one movdqu + one qword), InitializeSRWLock(+0x28), stores the same vtable again (derived ctor, vtables folded), atexit thunk
0x1415B9620's sibling stores base vtable 0x14173CBA8 (verified tree declares it as `void sub_000000014173CBA8();`).
Our compile drops the first vtable store and all three zero stores before the import call (the static is known zero-initialised),
125 vs 152 bytes. Tried: ctor-body stores, base class with member-init list. Untried: an opaque base ctor, members with
out-of-line-looking types (blz vector), aligned storage + placement new.

## 2r-uct3 (claude), 2026-12-19 23:37:53

## 2r-uct3, Dec 19
Not compiled again. This is a thread-safe function-local static: its guard reads _Init_thread_epoch through a SECREL relocation, which match.py cannot compare yet (see the lessons on thread-safe statics). Park it with the other thread-local and guard functions until SECREL support lands.
