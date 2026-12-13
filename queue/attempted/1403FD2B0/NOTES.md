
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:50:14

Entry lookup by the owner's type (byte 0x106) and the unit's class id (-1 without a unit), then sub_1403F3F50 unless
there is a third argument, or the unit is a missile (type 3) whose data flag at 0x30 is set.
best.cpp (ms_3) has the same size and shape; only the rsi/rdi choice differs (original: pOwner in rsi, third argument in rdi).
`pUnit ? pUnit->nClassId : -1` gives the mov edx,-1; the `!pUnit ? -1 : ...` form gives lea edx,[rbx-1].
Tried: third argument as long long or bool, early return on the entry, comparing the flag to the argument. No change.
