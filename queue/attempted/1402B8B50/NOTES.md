
## 2r-m2zg (claude), 2026-12-22 08:30:47Z

Empties a data table's string index. Left: the first array's size is set to 0 and then compared with the capacity as a value the
compiler didn't know was 0 (`cmp rbp,rax; jae` with rbp = 0, mask in r14 kept across the call): a resize whose count link-time
code generation turned into 0. Ours folds the compare to `test`.
- Tried for the zero: plain, const and struct locals, a value from pointer subtraction, from the parameter shifted out, from a loop, reading the member back.
  `nVersion > 3 ? 1 : 0` keeps the compare but computes the value.
- The rest (the table's destructor inlined, Free through 0x141D0B100, the tail call) is equal.
