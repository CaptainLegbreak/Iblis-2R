// Tells whether a unit is one the search looks for, and counts it when it is.
#include "D2Assert.h"

struct Room_1402AB0A0;
struct D2DrlgLevelStrc
{
    char unk000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk00[0x18];
    D2DrlgRoomStrc* data;              // 0x18
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2StaticPathStrc
{
    char unk00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk008[4];
    int mode;                         // 0x00C
    char unk010[0x28];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk040[0xE4];
    unsigned int dwFlags;                   // 0x124
    char unk128[0x95];
    unsigned char nVersion;                 // 0x1BD
};
struct Origin
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
struct D2UnitFindArgStrc
{
    unsigned int nFlags;                    // 0x00
    char unk04[0x0C];
    D2UnitStrc* pUnit;                      // 0x10
    D2UnitStrc* pExcluded;                  // 0x18
    int nX;                                 // 0x20
    int nY;                                 // 0x24
    int nSize;                              // 0x28
    int nMaxArrayEntries;                   // 0x2C
    int nIndex;                             // 0x30
    Origin* pField;                         // 0x38
    int (*pfnUnitTest)(D2UnitStrc* pUnit, D2UnitFindArgStrc* pArgs);   // 0x40
};
struct D2MissilesTxt
{
    char unk00[0x24];
    unsigned char nMissileFlags;            // 0x24
};
struct D2MonStatsTxt
{
    char unk00[0x3D];
    unsigned char nMonStatsFlags;           // 0x3D
};
D2MissilesTxt* sub_00000001400DD730(unsigned char nVersion, int nId);   // 0x00000001400DD730
// iblis: differs the same object, seen through the types this unit names
D2MonStatsTxt* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
// iblis: differs the same object, seen through the types this unit names
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned short sub_00000001402AB0A0(Room_1402AB0A0* pRoom, int nX, int nY, int nMask);   // 0x00000001402AB0A0
extern int g_yOffset;   // 0x0000000141EDB204
extern int g_xOffset;   // 0x0000000141EDBB80
extern unsigned char* g_map;   // 0x0000000141EDBB88
extern const int g_stepY[];   // 0x000000014163D968
extern const int g_stepX[];   // 0x000000014163DB68

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}
inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}
inline int UNITS_TestFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    return pUnit->dwFlags & nFlag;
}
inline int MONSTERS_IsUndead(D2UnitStrc* pUnit)
{
    D2MonStatsTxt* pRecord = sub_000000014006CAE0(pUnit->nVersion, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    if (pRecord->nMonStatsFlags & 8)
        return 1;
    return (pRecord->nMonStatsFlags & 0x10) != 0;
}
inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    switch (pRoom->data->pLevel->nLevelId)
    {
        case 1:
        case 40:
        case 75:
        case 103:
        case 109:
            return 1;
        default:
            return 0;
    }
}
inline unsigned char GridValue(Origin* origin, int x, int y)
{
    return g_map[((g_yOffset - origin->y + y) << 8) - origin->x + g_xOffset + x];
}
inline int DATATBLS_StepFieldPath(Origin* pField, int* pX, int* pY)
{
    D2_ASSERT(pField);
    const unsigned int nDirection = GridValue(pField, *pX, *pY);
    *pY += g_stepY[nDirection];
    *pX += g_stepX[nDirection];
    return GridValue(pField, *pX, *pY) != 8;
}

// 0x00000001402E01F0
int UNITFINDS_TestUnit(D2UnitStrc* pUnit, D2UnitFindArgStrc* pArgs)
{
    if (!pArgs)
        return 0;
    if ((pArgs->nFlags & 0x40) && pArgs->nIndex >= pArgs->nMaxArrayEntries)
        return 0;
    if (pArgs->pExcluded == pUnit)
        return 0;
    int nX = UNITS_GetX(pUnit);
    int nY = UNITS_GetY(pUnit);
    const int nDX = nX - pArgs->nX;
    const int nDY = nY - pArgs->nY;
    if (nDX * nDX + nDY * nDY > pArgs->nSize * pArgs->nSize)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    {
        if (!(pArgs->nFlags & 1))
            return 0;
        const int nMode = pUnit->mode;
        if (pArgs->nFlags & 0x1000)
        {
            if (nMode != 17)
                return 0;
        }
        else if (nMode == 17 || nMode == 0)
            return 0;
        if (pUnit == pArgs->pUnit)
            return 0;
        break;
    }
    case 1:
    {
        if (!(pArgs->nFlags & 2))
            return 0;
        const int nMode = pUnit->mode;
        if (pArgs->nFlags & 0x1000)
        {
            if (nMode != 12)
                return 0;
        }
        else if (nMode == 12 || nMode == 0)
            return 0;
        if ((pArgs->nFlags & 4) && !MONSTERS_IsUndead(pUnit))
            return 0;
        break;
    }
    case 2:
        if (!(pArgs->nFlags & 0x10))
            return 0;
        break;
    case 3:
    {
        if (!(pArgs->nFlags & 8))
            return 0;
        D2MissilesTxt* pRecord = sub_00000001400DD730(pUnit->nVersion, pUnit->dwClassId);
        if (!pRecord || (pRecord->nMissileFlags & 2))
            return 0;
        break;
    }
    case 4:
        if (!(pArgs->nFlags & 0x20))
            return 0;
        break;
    default:
        return 0;
    }
    const unsigned int nFlags = pArgs->nFlags;
    if ((nFlags & 0x80) && !UNITS_TestFlag(pUnit, 4))
        return 0;
    if ((nFlags & 0x400) && !UNITS_TestFlag(pUnit, 8))
        return 0;
    if ((nFlags & 0x100) && DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit)))
        return 0;
    if (pArgs->nFlags & 0x200)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
        if (pRoom)
        {
            while (DATATBLS_StepFieldPath(pArgs->pField, &nX, &nY))
            {
                if (sub_00000001402AB0A0(reinterpret_cast<Room_1402AB0A0*>(pRoom), nX, nY, 4) == 4)
                    return 0;
            }
        }
    }
    if (pArgs->nFlags & 0x800)
    {
        int (*pfnUnitTest)(D2UnitStrc* pUnit, D2UnitFindArgStrc* pArgs) = pArgs->pfnUnitTest;
        if (pfnUnitTest(pUnit, pArgs))
            return 0;
    }
    ++pArgs->nIndex;
    return 1;
}
