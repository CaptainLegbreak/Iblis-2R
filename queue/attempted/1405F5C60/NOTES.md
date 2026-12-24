
## 2r-8osc (claude), 2026-12-22 00:21:13Z

Constructor of a type description {vtable 0x141651500 (6 slots), szName, p10, pFields (0x30-byte records, the list ends at a null
name), nFields}: counts the fields, then registers `this` in the global string-keyed hash map at 0x1419995B8 (operator[],
nodes of 0x38 bytes: next, 0x28-byte string, value). best.cpp has all of it, helpers taken from 0x1405F6E20 and 0x1405F6F00.

- The field loop is `while (pFieldList && pFieldList[nFields].szName) ++nFields;` (exact).
- The node is filled field by field (`new (p) Node(...)` adds a null check).
- BLOCKER: 0x1405F6F00 (rehash) never reads its first argument and both calls here (its only callers) leave rcx unset, so LTCG
  dropped it. It has no entry in build/ltcg_dropped_args.json (owner); without one our `lea rcx, [map]` also moves the bucket
  count from rdx to rcx.
- `T*& r = map[name]; r = this;` puts the node in rsi as the original has it but moves the store after the string's destructor;
  the original keeps the bucket pointer in r14, ours in rbx (or rsi).
