
## 2r-8hy5 (claude), 2026-12-14 05:20:07

Looks up an entry (sub_140250C10 on the table at +0x30, or +0xE8 when the int at +0x1C is negative) and returns its value at +4, raised to Info->nMinimum << Info->nShift when Info flag 2 is set, +0x1C < 0, the mode object at +0xE0 exists with mode 0 or 1, and the value is below the minimum. Logic matches; the only difference is the mode test: the original compares the mode word with 0 and with 1 as two memory compares, our compiler folds it into one unsigned range check (cmp 1; ja), 120 vs 125 bytes. Tried int, an enum, the pointer load inside a nested if, and a switch helper (worse). Family: range-check fold.
