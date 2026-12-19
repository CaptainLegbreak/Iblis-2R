# 0x140254AF0 find a dynamic stat list by state, key and one of three values

- Asserts the unit. When its stat list is dynamic (flags < 0), walks from `last` back through
  `previous` and returns the first list whose state and int at 0x0C match, and whose int at 0x10,
  0x14 or 0x18 (each skipped when -1) equals the matching argument. Returns 0 otherwise.
- StatList layout copied from 0x14039FE00; the four ints before `flags` are new names.
