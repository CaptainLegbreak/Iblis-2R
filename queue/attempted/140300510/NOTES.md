
## 2r-l38k (claude), 2026-12-23 21:48:23Z

# 0x140300510: does a unit pass the level filter (players) / monster flag test

Arguments (nVersion, pUnit, pOwner); a missile or item (types 3, 4) is replaced by pOwner. Monsters: data tables of the
unit's own version (+0x1BD) count at +0x2D0 > 189, pointer at +0x88 with +0x1C < 0, then +0xB44 & 0x20000000. Players:
level id from UNITS_GetRoom > 0 and below the levels count (+0x1488 of nVersion's tables), then a weak_ptr::lock of one of two
global filter weak pointers (0x141E15428/30 when unit flags +0x128 & 0x4000000, else 0x141E15418/20) and a virtual call,
slot 1, Test(pUnit). The shared_ptr release is the same shape as verified 0x1402C31D0's Ref.

The original inlines the lock separately in each branch of the choice (both copies jump to one test of the pointer; a failed
lock goes straight to the release and false). Plain if/else into two locals gives one copy (394 bytes); a ternary of
temporaries adds copies and destructors; a Lock() helper in a C++17 ternary gets closer in shape but not in size.
Data tables accessor must be inlined (it is called twice).
