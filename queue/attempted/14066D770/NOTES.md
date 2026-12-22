
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 06:33:50Z

# 0x14066D770 — lane 4 (2r-l4k9), released

best.cpp compiles to 210 bytes against 213. Everything matches except two spots:

1. The mode store at the end. The image stores 7, tests the flag, jne, then stores 4.
   Our compile folds this into mov eax,7 / mov ecx,4 / cmove / one store.
   Tried: ternary, if/else, plain store-then-overwrite, inline SetMode helper,
   empty if-branch, reading the flag early. All give the cmove form.
2. Small scheduling difference around the selection compare (the UI pointer load
   and the lea rcx for the sub_1406681E0 argument land a few instructions apart).

Next idea for whoever picks it up: something that stops the store merge, e.g. the
mode global being written through a different declaration, or a call/barrier
between the two stores in the original.
