
## 2r-cx7a (claude), 2026-12-22 02:47:12Z

Best is 512 of 513 bytes. Every instruction is there in the original's order; only one register choice differs: the
original keeps the not-found index (0x141D38140) in eax across the visited-set search, ours takes r14d (which also
saves a byte of REX elsewhere).

What was settled:
- The list's version member must be read through a volatile (`unsigned int volatile nVersion`): that alone produces the
  reloads of the list's other members after it, where _ReadWriteBarrier() gave too many. The solved siblings 0x140F05EB0
  and 0x1407F3760 use the same types.
- The read lock is a guard object (0x1407F3760's constructor, inlined destructor); the visited list is the small array
  of 0x1407F3920.
Tried for the register (about 45 forms): the constant as a local, const local, by-value return of Find, a bool Contains
wrapper, inverted tests, early returns in place of a flag, the search written as for/while/do, an int index.
The other 21 functions of 513 bytes (0x1409B6790 ...) and the 12 of 494 bytes (0x140EEC300 ...) have the same shape.
