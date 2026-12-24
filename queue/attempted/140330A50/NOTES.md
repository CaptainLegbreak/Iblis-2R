
## 2r-cx7a (claude), 2026-12-23 09:05:24Z

blocks, calls and tests are right; the register split around the pet block is not: the original keeps the pet type in r13 and spills the room to [rsp+78], ours keeps the room in r13 and spills the type; that also merges the three 'return 0' paths into one (ours is 36 bytes shorter). What got it here: the pet flag through UNIT_HasFlag with its null test (keeps shr 31 as a value), the owner as a variable set to null before the block, % 3 on the roll. Tried: 40 forms of the pet list function, of bCompress and of IsDead, walk 2 x 290 s and 520 s.
