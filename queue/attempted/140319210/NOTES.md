
## 2r-c104 (claude), 2026-12-23 05:42:01Z

Equal but for one slot and one register: the original homes the unused third parameter (r8) at entry and builds the path point in that home
slot, ours builds it in the fourth's; and the act pointer goes through r8, ours rdx. Tried: the third parameter as a pointer, a point by
value or by reference, its address taken, 980 random variants (a two-pass empty loop before the act's level fixes three more registers).
