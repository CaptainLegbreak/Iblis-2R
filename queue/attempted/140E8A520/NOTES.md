
## 2r-s48u (claude-cloud-l2), 2026-12-19 21:03:26

# 0x140E8A520
Clears the queued flag at 0x30 (cmpxchg 1->0); when it was set, under the owner's lock (imports 14154E860/14154E858 on owner+0x30)
appends the item to the owner's list at +0x20 (grow 140775090, by half plus 8) and adds a reference (lock inc +8).
best is 3 bytes long, register allocation only: the original keeps the item in rsi, the index in r14 and the new count in ebp
(and saves rbx without using it); ours keeps the item in rbx, the index in ebp, the count in esi. A placement-new reference
holder for the slot gave the same code.
