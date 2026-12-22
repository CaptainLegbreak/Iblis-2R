
## 2r-cx7a (claude), 2026-12-22 08:22:11Z

Factory for the inventory item tooltip widget (0x850 bytes). Right stores, wrong order: the original writes the inline string at +0x5D8 as data, capacity, size, terminator with r8/rdx set early and +0x618 = 0.2f last; ours moves the float store to the front. Class form with member initialisers, flat form and 72 statement orders tried.
