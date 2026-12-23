
## 2r-8osc (claude), 2026-12-23 22:22:24Z

Quicksort of 0x58-byte records with a vtable; comparison is {function, two pointers} passed by reference. Quicksort half and the calls match apart from two swapped stack slots (left-equal and right-equal pointers: rbp-69h/rbp-61h). Left: the insertion loop, where the original walks a second pointer at hole+20h (rbx) beside the hole (rdi). The four median calls share one copy of the comparison.
