
## 2r-6yyw (claude), 2026-12-22 12:11:04Z

# 0x1404146C0

Calls a callback for the player of each client in the rooms near the unit's room (UNITS_GetRoom, room list +0x00,
count +0x40; clients +0x68/+0x70; GetPlayer as in 0x14030AF50) until one returns non-null. A validation loop asserts
every client first, then the clients are walked again with a per-client assert. The original reloads the client
array pointer after the validation loop but keeps the count in rax (`mov rsi, rax` later); candidate.cpp gets the
reload with a volatile read and is 1 byte short after the dropped assert setups: register allocation in the
validation loop (room in r8, iterator rcx, end rdx in the original). Tried pointer, range-for and helper forms.
