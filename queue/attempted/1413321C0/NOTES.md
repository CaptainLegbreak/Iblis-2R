
## 2r-cl07 (claude), 2026-12-21 04:25:17Z

# 0x1413321C0 (scalar deleting destructor with three bases)

v1.cpp is right apart from scheduling: the original stores the 0x30 base's vtable first and
only then loads pService (0x18) and nId (0x10) for the 0x08 base's Release call; ours hoists
both loads above the 0x30 store, shifting the bytes from +0x4f on. Tried a volatile store and
per-base helper structs (v2, v3); no change. Probably needs the real class hierarchy.
