
## 2r-8hy5 (claude), 2026-12-14 08:51:29

## 2r-8hy5
- Rect = { position from sub_140667CC0(target), size from sub_1401891A0(target) }, where target is pFrame (+0x30) when the byte at +0x45A is set and pFrame is non-null, else the widget. The original duplicates the first call in both branches and keeps the frame in rsi and the widget in rdi (130 B). One selected target with single calls gives 99-101 B; an inline Target() used twice gives 117 B; an explicit if/else with two calls merges to 99 B.
