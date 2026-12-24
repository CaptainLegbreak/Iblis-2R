#include "D2Assert.h"

struct D2HeightContext;
struct Room_14006C8A0;
struct Unit_14006C8A0;

struct DynamicPath_14006C370
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wX;                      // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wY;                      // 0x06
};

struct StaticPath_14006C370
{
    char pad00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct Unit_14006C370
{
    int nType;                              // 0x00
    char pad04[0x38 - 0x04];
    void* pPath;                            // 0x38
};

Room_14006C8A0* sub_000000014006C8A0(Unit_14006C8A0* pUnit);   // 0x000000014006C8A0
void sub_0000000140225820(D2HeightContext* pContext, int nX, int nY, int bInitialize);   // 0x0000000140225820

__forceinline int PathGetX_14006C370(DynamicPath_14006C370* pPath)
{
    if (!pPath)
        return 0;
    return pPath->wX;
}

__forceinline int PathGetY_14006C370(DynamicPath_14006C370* pPath)
{
    if (!pPath)
        return 0;
    return pPath->wY;
}

// Objects, items and tiles keep a static path; other units a dynamic one, which may be missing.
__forceinline int GetX_14006C370(Unit_14006C370* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_14006C370*)pUnit->pPath)->nX;
    default:
        if (pUnit->pPath)
            return PathGetX_14006C370((DynamicPath_14006C370*)pUnit->pPath);
        return 0;
    }
}

__forceinline int GetY_14006C370(Unit_14006C370* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return ((StaticPath_14006C370*)pUnit->pPath)->nY;
    default:
        if (pUnit->pPath)
            return PathGetY_14006C370((DynamicPath_14006C370*)pUnit->pPath);
        return 0;
    }
}

// Returns the unit's height context: its path, which a tile never has.
__forceinline D2HeightContext* GetHeightContext_14006C370(Unit_14006C370* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nType != 5);
    D2_ASSERT(pUnit->pPath);
    return (D2HeightContext*)pUnit->pPath;
}

// Updates the unit's height context at the position of the unit that sub_000000014006C8A0 returns for it, when that
// is another unit.
// 0x000000014006C370
void sub_000000014006C370(Unit_14006C370* pUnit, int bInitialize)
{
    Unit_14006C370* pOther = (Unit_14006C370*)sub_000000014006C8A0((Unit_14006C8A0*)pUnit);
    if (pOther && pOther != pUnit)
    {
        D2HeightContext* pContext = GetHeightContext_14006C370(pUnit);
        sub_0000000140225820(pContext, GetX_14006C370(pOther), GetY_14006C370(pOther), bInitialize);
    }
}
