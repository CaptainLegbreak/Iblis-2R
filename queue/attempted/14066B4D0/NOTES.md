
## 2r-8hpw (claude), 2026-12-16 20:36:00

Function-local static (thread-safe guard g_0000000141F753E8) of the object at 0x141F75300 whose atexit destructor is the verified 0x14152AE60: a table (0x00..0x88: 0x60 zero bytes, +0x60 = 0xFFFFF, +0x68/+0x70 = its own address, +0x78/+0x80 = 0; destroyed by 0x14066B430), a list at +0x88 (three zero qwords; destroyed by 0x14066C260), a 0x40-byte optional value at +0xA0 and its flag at +0xE0.
The original runs the constructor's stores inside the guard (constructor inlined across files by LTCG, so the compiler never saw it as constant).
In one unit MSVC turns the inlined constructor into static data (no stores at all), whether written with member initialisers, body assignments, memset or __forceinline: our guard body is only atexit + footer.
Needs a way to keep the constructor's stores dynamic without changing them.
