// 0x00000001405D3170  Source/D2Game/Ai/AiPet.cpp
// D2R-only (pet AI). Picks how a pet follows its owner and runs it (0x1405D6910): 3 when the owner is farther than
// the parameters' leash (+0x04), 1 when farther than 100 or in another level, 0 when the owner is in a state that
// keeps pets close (0x140490C20), 4 when the pet is within 6 of the owner's saved point (player +0x1C0), 5 when it is
// within 2, else 2 (nothing to do unless the parameters force a move, +0x0C). AiPetParams as in the verified
// 0x1405D83E0; the position reads are CmnAccess.h's inline accessors, as in the verified 0x140501920.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2GameStrc;
struct D2ActiveRoomStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;
    int nY;
};

struct D2UnitStrc
{
    unsigned int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
};

struct D2PlayerDataStrc
{
    unsigned char pad0000[0x1C0];
    int nReturnX;
    int nReturnY;
};

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);           // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct AiPetEntry
{
    unsigned char data[0x10];
};

struct AiPetEntryVector
{
    AiPetEntry* pData;                                 // +0x00
    unsigned long long nSize;                          // +0x08
    unsigned long long nCapacity : 63;                 // +0x10
    unsigned long long bInline : 1;                    // the top bit: inline storage
    AiPetEntry aInline[25];                            // +0x18

    // the stores in this order: with the size and the capacity written next to each other, MSVC merges them
    __forceinline AiPetEntryVector()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 25;
        bInline = 1;
    }

    __forceinline ~AiPetEntryVector()
    {
        if (!bInline)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct AiPetParams
{
    int nValue00 = 784;                                // +0x00
    int nValue04 = 2500;                               // +0x04
    int nValue08 = 60;                                 // +0x08
    int nValue0C = 0;                                  // +0x0C
    int nValue10 = 0;                                  // +0x10
    short nValue14 = 0;                                // +0x14
    int nValue18 = 0;                                  // +0x18
    bool bValue1C = false;                             // +0x1C
    int nValue20 = 0;                                  // +0x20
    int nValue24 = 16;                                 // +0x24
    bool bValue28 = false;                             // +0x28
    int nValue2C = 0;                                  // +0x2C
    int nValue30 = 0;                                  // +0x30
    int nValue34 = 225;                                // +0x34
    int nValue38 = 0;                                  // +0x38
    int nValue3C = 25;                                 // +0x3C
    int nValue40 = 625;                                // +0x40
    int nValue44 = 0;                                  // +0x44
    int nValue48 = 0;                                  // +0x48
    int nValue4C = 0;                                  // +0x4C
    long long nValue50 = 0;                            // +0x50
    int nValue58 = -1;                                 // +0x58
    int nValue5C = 0;                                  // +0x5C
    int nValue60 = 0;                                  // +0x60
    int nValue64 = 0;                                  // +0x64
    int nValue68 = 0;                                  // +0x68
    int nValue6C = 0;                                  // +0x6C
    int nPetCount = 0;                                 // +0x70
    AiPetEntryVector tPets;                            // +0x78

    AiPetParams()
    {
    }

};

int sub_00000001402EFA80(D2ActiveRoomStrc* pRoom, int nX, int nY); // 0x00000001402EFA80
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit); // 0x000000014034B240
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x000000014034B440
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
bool sub_0000000140490C20(D2UnitStrc* pUnit); // 0x0000000140490C20
int sub_00000001405AB610(D2UnitStrc* pUnit, D2UnitStrc* pOther); // 0x00000001405AB610
// iblis: differs the second argument is the unit the distance is measured to (rdx is read)
int sub_00000001405D2970_GetDistanceSquared(D2UnitStrc* pUnit, int nX, int nY); // 0x00000001405D2970
bool sub_00000001405D6910(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pOwner, int nMode, AiPetParams* pParams); // 0x00000001405D6910

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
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

static __forceinline int GetLevelAt(D2UnitStrc* pUnit)
{
    const int nY = UNITS_GetYPosition(pUnit);
    const int nX = UNITS_GetXPosition(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    return sub_00000001402EFA80(pRoom, nX, nY);
}

// 0x00000001405D3170
bool sub_00000001405D3170_FollowOwner(D2GameStrc* pGame, D2UnitStrc* pMonster, D2UnitStrc* pOwner, AiPetParams* pParams)
{
    if (!pMonster)
        return false;

    int nMode = 2;
    if (pOwner)
    {
        const int nDistance = sub_00000001405AB610(pMonster, pOwner);
        const bool bStayClose = sub_0000000140490C20(pOwner);
        const int nOwnerLevel = GetLevelAt(pOwner);
        const int nMonsterLevel = GetLevelAt(pMonster);
        D2PlayerDataStrc* pPlayerData = UNITS_GetUnitType(pOwner) == 0 ? UNITS_GetPlayerData(pOwner) : nullptr;
        if (nDistance > pParams->nValue04)
            nMode = 3;
        else if (nDistance > 100)
            nMode = 1;
        else if (nOwnerLevel != nMonsterLevel)
            nMode = 1;
        else if (bStayClose)
            nMode = 0;
        else if (pPlayerData && sub_00000001405D2970_GetDistanceSquared(pMonster, pPlayerData->nReturnX, pPlayerData->nReturnY) < 36)
            nMode = 4;
        else if (nDistance <= 4)
            nMode = 5;
    }

    if (pParams->nValue0C <= 0 && nMode == 2)
        return false;

    return sub_00000001405D6910(pGame, pMonster, pOwner, nMode, pParams);
}
