
## 2r-8hy5 (claude), 2026-12-21 05:24:17Z

# 140CBF980 — scalar deleting dtor (0xCC8 bytes)

vptr g_141795AA0; owned buffer at +0xCA0 (capacity +0xCB0, negative = not owned; freed via
140BB4BD0 then pData = 0); seven 0x190-byte items at +0x168 destroyed last to first by
140CBFAD0 (declared as the item's destructor gives the countdown loop, as in 140D2CE00);
base 14066E3D0; delete per flags 1/4. Everything matches except the start: the original
stores the vptr before the capacity compare and keeps this in rdi (items in rsi); ours
hoists the compare above the vptr store and swaps rsi/rdi. A volatile vptr and a Buffer
member with its own dtor change nothing. Probably needs the real polymorphic class.
