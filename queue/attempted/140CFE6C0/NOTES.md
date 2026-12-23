
## 2r-c104 (claude), 2026-12-23 00:03:26Z

Two instructions in another order (+0x7A): in the "TopRightCorner" block the original stores the point's y after loading the width, ours before the subtraction's start.
- noalias on 0x140655F20 and 0x140667E10 stands in for the rectangle not escaping (without it the four numbers are read again after every call).
- 0x1401891A0's body (noinline) in the unit keeps the corner in r10. Braced points `D2UIPointStrc t{ x, y }` give both sizes a slot of their own in the last block.
- Second block: with y set after x the order is right but the size takes the point's slot (+0x60, not +0x68); with y first the slot is right and the store early.
  Tried: setters by value and by reference, defaults, += forms, a reference or pointer to the point, an empty loop between, walk.py 150 s.
