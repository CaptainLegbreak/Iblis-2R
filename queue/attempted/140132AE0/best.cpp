#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2MissileDataStrc { char unknown[6]; short nLevel; };
struct D2UnitStrc
{
    int dwUnitType;                                 // 0x00
    char unknown04[0x10 - 4];
    D2MissileDataStrc* pMissileData;                // 0x10
    char unknown18[0x38 - 0x18];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };   // 0x38
};

inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }

struct Unit;
Unit* sub_000000014006EC60(D2UnitStrc* pUnit);   // 0x000000014006EC60

struct Search_1401D53E0
{
    void* pFound;       // 0x00
    int nIndex;         // 0x08
    void* pFallback;    // 0x10
    int nKeyA;          // 0x18
    int nKeyB;          // 0x1C
    int nCount;         // 0x20
};
int sub_00000001401B8EC0(void* pItem, Search_1401D53E0* pSearch);   // 0x00000001401B8EC0
void sub_00000001401B82C0(void* pRoot, int nA, int nB, int nMode, int nTag, int (*pfnVisit)(void*, Search_1401D53E0*), Search_1401D53E0* pSearch, int nFlags);   // 0x00000001401B82C0

struct Args_140132AE0
{
    D2UnitStrc* pUnit;
};

// Searches around the unit's position, from its target, for any key; returns the exact hit or else the fallback.
// 0x0000000140132AE0
void* sub_0000000140132AE0(void* pGame, Args_140132AE0* pArgs)
{
    D2UnitStrc* pUnit = pArgs->pUnit;
    Unit* pTarget = sub_000000014006EC60(pUnit);
    int nLevel = 0;
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 3:
            if (pUnit->pMissileData)
                nLevel = pUnit->pMissileData->nLevel;
            break;
        }
    }
    int nX = UNITS_GetX(pUnit);
    int nY = UNITS_GetY(pUnit);
    Search_1401D53E0 tSearch;
    tSearch.pFound = nullptr;
    tSearch.nIndex = -1;
    tSearch.pFallback = nullptr;
    tSearch.nKeyA = -1;
    tSearch.nKeyB = -1;
    tSearch.nCount = 0;
    sub_00000001401B82C0(pTarget, nX, nY, nLevel, 0xA283, sub_00000001401B8EC0, &tSearch, 0);
    return !tSearch.pFound ? tSearch.pFallback : tSearch.pFound;
}
