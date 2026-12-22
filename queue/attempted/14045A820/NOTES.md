
## 2r-lanes0709-esk (esk), 2026-12-18 21:18:56

# Revive startup
Previous attempt was expired0compile/no source. Full modern560470 proves Revive helper actual3formals g,u,target. Full target source/asserts retained. Three probes: Win64 identity169raw/155norm; raw pointer164raw/150norm/native152; actual separate UnitPath assertion boundary inert164/150. Native leaves RDX=unit across real Validate while ours opaque call may restore it; source-level compare/CMOV orientation also differs. No invented clobber, no target omission/dropmap/tool changes. Need actual source-complete Validate callee-first or new honest phase; all source retained.

## 2r-5fe7 (claude), 2026-12-22 12:39:54Z

# 0x14045A820

EQUAL with a proposed entry in build/ltcg_dropped_args.json: 0x000000014045A750, argument 1 (counted from 0, rdx).
Evidence: the callee writes edx before it ever reads it (already proved by ltcg_prove.py); the only new thing is the tail call in this caller, which takes reviewed entries only.
Checked with a private copy of the table; submit this source as it is once the entry is reviewed:

```cpp
#include "D2Assert.h"

struct Unit_14045A820;

struct Link_14045A820
{
    unsigned char aUnknown00[0x70];
    Unit_14045A820* pUnit;      // 0x70
};

struct Unit_14045A820
{
    int dwUnitType;                     // 0x00
    unsigned char aUnknown04[0x34];
    Link_14045A820* pLink;              // 0x38
};

inline Unit_14045A820* GetOther_14045A820(Unit_14045A820* pUnit)
{
    Link_14045A820* pLink = pUnit->pLink;
    if (!pLink)
        return 0;
    Unit_14045A820* pOther = pLink->pUnit;
    return pOther != pUnit ? pOther : 0;
}

void sub_0000000140378760(void* pGame);   // 0x0000000140378760
// iblis: differs this unit's own view of the types; same registers and sizes
int sub_000000014045A750(void* pGame, Unit_14045A820* pUnit, Unit_14045A820* pOther);   // 0x000000014045A750
// iblis: differs this unit's own view of the types; same registers and sizes

// Asserts the unit is present and not of type 5, then passes on the check of the other unit its link at 0x38 names.
// 0x000000014045A820
int sub_000000014045A820(void* pGame, Unit_14045A820* pUnit)
{
    sub_0000000140378760(pGame);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    Unit_14045A820* pOther = GetOther_14045A820(pUnit);
    if (pOther)
        return sub_000000014045A750(pGame, pUnit, pOther);
    return 0;
}
```
