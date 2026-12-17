#include "D2Assert.h"

struct D2HeightContext;
struct Room_140076480;
struct Unit_140076480;

struct DynamicPath_140075E70
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wX;                      // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wY;                      // 0x06
};

struct StaticPath_140075E70
{
    char pad00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct Unit_140075E70
{
    int nType;                              // 0x00
    char pad04[0x38 - 0x04];
    void* pPath;                            // 0x38
};

Room_140076480* sub_0000000140076480(Unit_140076480* pUnit);   // 0x0000000140076480
void sub_000000014026C6A0(D2HeightContext* pContext, int nX, int nY, int bInitialize);   // 0x000000014026C6A0

__forceinline int PathGetX_140075E70(DynamicPath_140075E70* pPath)
{
    if (!pPath)
        return 0;
    return pPath->wX;
}

__forceinline int PathGetY_140075E70(DynamicPath_140075E70* pPath)
{
    if (!pPath)
        return 0;
    return pPath->wY;
}

// Objects, items and tiles keep a static path; other units a dynamic one, which may be missing.
__forceinline int GetX_140075E70(Unit_140075E70* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_140075E70*)pUnit->pPath)->nX;
    default:
        if (pUnit->pPath)
            return PathGetX_140075E70((DynamicPath_140075E70*)pUnit->pPath);
        return 0;
    }
}

__forceinline int GetY_140075E70(Unit_140075E70* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_140075E70*)pUnit->pPath)->nY;
    default:
        if (pUnit->pPath)
            return PathGetY_140075E70((DynamicPath_140075E70*)pUnit->pPath);
        return 0;
    }
}

// Returns the unit's height context: its path, which a tile never has.
__forceinline D2HeightContext* GetHeightContext_140075E70(Unit_140075E70* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nType != 5);
    D2_ASSERT(pUnit->pPath);
    return (D2HeightContext*)pUnit->pPath;
}

// Updates the unit's height context at the position of the unit that sub_0000000140076480 returns for it, when that
// is another unit.
// 0x0000000140075E70
void sub_0000000140075E70(Unit_140075E70* pUnit, int bInitialize)
{
    Unit_140075E70* pOther = (Unit_140075E70*)sub_0000000140076480((Unit_140076480*)pUnit);
    if (pOther && pOther != pUnit)
    {
        D2HeightContext* pContext = GetHeightContext_140075E70(pUnit);
        sub_000000014026C6A0(pContext, GetX_140075E70(pOther), GetY_140075E70(pOther), bInitialize);
    }
}
