Twin indexed record op: 1403DA0A0 uses bounds 0x36/0x37/0x38 and +0x14; 1403DA410 uses 0x39/0x3a/0x3b and +0x1e and doubles r8d before 14020E6B0; same callees 1400DD5D0/14020BB70/140210850/140265E50/140377340.

## 2r-l26c (claude), 2026-12-23 19:18:25Z

Twin indexed record op: 1403DA0A0 uses bounds 0x36/0x37/0x38 and +0x14; 1403DA410 uses 0x39/0x3a/0x3b and +0x1e and doubles r8d before 14020E6B0; same callees 1400DD5D0/14020BB70/140210850/140265E50/140377340.

2r-l26c, Dec 23: equal but for two registers. The image keeps the unit level in r8d and the version in r9d, ours in edx and r8d (12 lines). Same shape as the equal 0x1403D9D60, with the clamped level as a local that is also used for the length stat (5 * (level + 20)). 0x1403DA410 (poison) is its twin: 10 * (level + 30). About 130 forms tried.
