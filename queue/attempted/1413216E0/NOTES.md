
## 2r-8osc (claude), 2026-12-22 10:47:49Z

2r-8osc. bool versions (0x141320390, 0x141321040) match by the type alone. This one's value is 4 (0x1413216E0) or 8 bytes (0x1413214B0) in r9, spilled
before the pushes, which is how a small structure by value looks, but every structure tried still gets the /GS copy: one int, four chars, chars array,
two shorts, float, bit fields, union, pointer, double, int[2]; with and without a declared copy constructor; address taken directly or by reference.
Everything after that copy lines up (frame 8 bytes smaller).
