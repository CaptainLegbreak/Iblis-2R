Twin indexed record op: 1403D68E0 uses bounds 0x36/0x37/0x38 and +0x14; 1403D6BF0 uses 0x39/0x3a/0x3b and +0x1e and doubles r8d before 1402544F0; same callees 1400F94C0/140250F10/1402571B0/1402ADBC0/140377340.

## 2r-l26c (claude), 2026-12-23 19:18:37Z

Twin indexed record op: 1403D68E0 uses bounds 0x36/0x37/0x38 and +0x14; 1403D6BF0 uses 0x39/0x3a/0x3b and +0x1e and doubles r8d before 1402544F0; same callees 1400F94C0/140250F10/1402571B0/1402ADBC0/140377340.

2r-l26c, Dec 23: equal but for two registers. The image keeps the unit level in r8d and the version in r9d, ours in edx and r8d (12 lines). Same shape as the equal 0x1403D6600, with the clamped level as a local that is also used for the length stat (5 * (level + 20)). 0x1403D6BF0 (poison) is its twin: 10 * (level + 30). About 130 forms tried.
