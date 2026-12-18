// 0x00000001404150A0  Source/D2Game/Player/PlrMsgCheats.cpp
// The "setheraldtier" cheat handler (D2R-only, Heralds): spawns a herald of the monster class its argument names
// (below the data set's MonStats count, NarrowCast-checked) at the player's position in the player's room
// (0x140498810), outside town (0x1402F0780); when the level is not yet terrorized (0x140489B70) it first runs the
// treasureinfo cheat with the level id. Handler signature as the cheat table's other entries use it: (game,
// player, arguments).
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

typedef unsigned long long Size;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2DataTablesStrc
{
    char _unk0x0000[0xF60];
    unsigned long long nMonStats;                    // +0xF60
};

struct LootFilterString;

void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct LootFilterString
{
    char* pData;                                     // +0x00
    Size nLength;                                    // +0x08
    Size nCapacity;                                  // +0x10
    char aBuffer[0x100];                             // +0x18

    LootFilterString()
    {
        pData = aBuffer;
        nLength = 0;
        nCapacity = 0x80000000000000FF;
        pData[0] = '\0';
        sub_0000000140076210_Reserve(this, 0);
        pData[0] = '\0';
        nLength = 0;
    }

    ~LootFilterString()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pBlock = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pBlock);
        }
    }

    void Format(const char* szFormat, ...);   // 0x00000001400CE510
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
int sub_00000001402F0780(int nLevelId);   // 0x00000001402F0780
bool sub_0000000140489B70(D2GameStrc* pGame, int nLevelId);   // 0x0000000140489B70
int PLRMSGCHEATS_CheatTreasureinfo(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs);   // 0x00000001404138C0
bool sub_0000000140498810(D2GameStrc* pGame, int nX, int nY, unsigned short nMonsterId, D2ActiveRoomStrc* pRoom);   // 0x0000000140498810
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

// 0x00000001404150A0
int PLRMSGCHEATS_CheatSetheraldtier(D2GameStrc* pGame, D2UnitStrc* pPlayer, const char* szArgs)
{
    const int nMonsterId = sub_00000001412DA3A4(szArgs);
    if (nMonsterId <= -1 || nMonsterId >= NarrowCast<int>(DATATBLS_GetDataTables(pGame->nDataSet)->nMonStats))
    {
        return 0;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    if (sub_00000001402F0780(nLevelId))
    {
        return 0;
    }

    if (!sub_0000000140489B70(pGame, nLevelId))
    {
        LootFilterString tArgs;
        tArgs.Format("%d", nLevelId);
        PLRMSGCHEATS_CheatTreasureinfo(pGame, pPlayer, tArgs.pData);
    }

    const int nX = UNITS_GetXPosition(pPlayer);
    const int nY = UNITS_GetYPosition(pPlayer);
    return sub_0000000140498810(pGame, nX, nY, static_cast<unsigned short>(nMonsterId), pRoom);
}
