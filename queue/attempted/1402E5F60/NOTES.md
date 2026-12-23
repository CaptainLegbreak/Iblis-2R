
## 2r-l34k (claude), 2026-12-23 21:28:49Z

# 0x1402E5F60 (find a level's spawn room)

best.cpp is 730 bytes against 728 and the same code but for layout:

- Start: the original loads pDrlg->pLevel (rsi) after the two stack-argument loads and before the two `*pX = *pY = -1`
  stores, and passes the version byte to 0x1402A06A0 in the incoming cl (no movzx). Reading pLevel before the stores
  in the source moves the load too early (above the stack loads).
- The centre-room search: the original lays it out as "loop; on a hit `test rbx; jne found`; when the list was empty
  `test r10 (first room); je assert; jmp random`", and a loop that runs out goes straight to the random pick. Ours
  hoists the assert's test of the first room above the loop. Tried: for/break, while/break, while (p && !inside),
  goto found, a forceinline/inline FindRoomAt helper returning the room, the random pick in its own helper with the
  assert, `if (!pFirst) D2_ASSERT(pFirst)`. None moved it.
- 0x1402E6240's first argument is the version byte (movzx ecx, r14b in the original), not a pointer: declare it
  `uint8_t` with an `iblis: differs` line, as best.cpp does.
