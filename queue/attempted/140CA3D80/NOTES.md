
## 2r-8osc (claude), 2026-12-23 18:49:36Z

TileProjectDestroy from Codex's Tilecmp.cpp, with the tile cache's clean-up inlined. 0x140BB4BD0 is inlined in the loop and called elsewhere. The static's pointer must not be volatile here (else the lea of the
guard comes after the vtable store).
