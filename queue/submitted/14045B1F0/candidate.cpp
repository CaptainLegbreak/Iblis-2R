// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x20
    char unk0x28[0x48];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    char unk0x08[0x8];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2DataTablesStrc
{
    char unk0x00[0xF60];
    int nMonStatsTxtRecordCount;                      // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct D2MonStatsTxt
{
    char unk0x00[0x1C4];
    short nSkill1;                          // 0x1C4
    char unk0x1C6[0xE];
    unsigned char nSkill1Mode;              // 0x1D4
};
unsigned char sub_000000014023A290(D2UnitStrc* pUnit, int nX, int nY);   // 0x000000014023A290
extern const signed char g_000000014163C850[];   // 0x000000014163C850
extern const unsigned char g_000000014163C870[];   // 0x000000014163C870
extern const signed char g_000000014163C8F0[];   // 0x000000014163C8F0
int sub_0000000140447D00(unsigned char nVersion, int nMonsterId, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6);   // 0x0000000140447D00
int AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660

__forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

__forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

__forceinline D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->pRoom;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->pRoom;
        return nullptr;
    }
}

inline int DATATBLS_GetMonStatsTxtRecordCount(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;
}

// Looks around the unit for a place to put a monster, beginning on the target's side, and uses its first skill there.
// 0x000000014045B1F0
int AITHINK_SpawnAround(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, const D2MonStatsTxt* pRecord)
{
    const int nTargetY = UNITS_GetYPosition(pTarget);
    const int nTargetX = UNITS_GetXPosition(pTarget);
    const unsigned char nTargetDirection = sub_000000014023A290(pUnit, nTargetX, nTargetY);
    unsigned char nDirection = g_000000014163C870[nTargetDirection];
    const unsigned char nOffsets[8] = { 6, 4, 2, 2, 2, 0, 6, 6 };
    for (int i = 0; i < 8; ++i)
    {
        nDirection &= 7;
        const unsigned char nOffset = nOffsets[nDirection];
        const int nOffsetX = g_000000014163C850[nOffset];
        const int nOffsetY = g_000000014163C8F0[nOffset];
        const int nX = UNITS_GetXPosition(pUnit) + 2 * nOffsetX + nOffsetX;
        const int nY = UNITS_GetYPosition(pUnit) + 2 * nOffsetY + nOffsetY;
        const int nMonsterId = DATATBLS_GetMonStatsTxtRecordCount(pGame->nItemsTxtVersion) <= 298 ? -1 : 298;
        if (pRecord->nSkill1 >= 0 && sub_0000000140447D00(pGame->nItemsTxtVersion, nMonsterId, UNITS_GetRoom(pUnit), nX, nY, 0))
        {
            AITACTICS_UseSkill(pGame, pUnit, pRecord->nSkill1Mode, pRecord->nSkill1, nullptr, nX, nY, 0);
            return 1;
        }
        ++nDirection;
    }
    return 0;
}
