
## 2r-cl16 (claude), 2026-12-22 08:27:30Z

Everything is there but one register pair: -1 is in esi and the resource in r14, the image has r14d and rsi (593 against 574 bytes: REX prefixes and one
reload). 0x14064B380 (the array's Add, solved by the same chat) in the unit as a noinline helper changes nothing. Tried: the guards as nested ifs, a bool result
held in a local, the tail as an inline function (by value, by reference), the resource in a local or through a reference, the entry built from a moved
handle or as a temporary, both sets of contrib/automut.py.
