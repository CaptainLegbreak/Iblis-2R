
## 2r-c104 (claude), 2026-12-24 05:05:39Z

0x1402D5F10: whether a unit (player or mercenary) may wear an item. Every instruction and block is there; only saved registers differ.
Original: item rdi, wearer r14, zero and second item type rsi, -1 and first item type rbp, class flag and two-hand flag r15, class and its result rbx.
Two sources to start from: M11t300 (this one; both types start as -1 at the top of the function: second type in r12, class result in sil) and the form with `int nType1 = -1; int nType2 = 0;` after the class flag and no
else branch (720 bytes: -1 in r15 and class flag in rbp). First values given early moved the registers most: 68 differences to 35.
Settled: the null test of the item type's record with an early return and an int result; the monster test as an int helper with an early return; the 0x20 flag returned as a masked int.
Tried: 2,500 combinations of helper forms, walk.py twice (290 s).
