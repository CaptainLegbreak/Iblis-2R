
## 2r-8hy5 (claude), 2026-12-14 00:51:58

# 0x140953740: constructor taking a SharedRef_0000000140614050 by value

Body matches byte for byte (base ctor sub_1409538C0, sub_14061D0E0(&this->tRef, src.pShared), then the by-value
ref's destructor: release, Destroy(0), free hook g_141DE7278 or sub_1407E3030). Only the rbx save slot differs:
the original saves rbx at [rsp+0x10], leaving rcx's home free, ours at [rsp+8] (3 bytes at +0x4). Same with the
source as a pointer or as a real by-value class with copy ctor and destructor. Reserved home-slot family (likely
the original's EH bookkeeping for `this` in a constructor; we build without /EH).
