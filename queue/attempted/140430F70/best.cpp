// Spawns a unique monster's minions: the minion is its monstats minion (or itself), the count is rolled from the
// group's min to max, and each one spawned near it gets its unique mods, its owner set and is linked into the owner's
// minion list and flagged as a minion.
#include "D2Assert.h"

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
extern IAllocator_415AEB00 g_0000000141D0B100;   // 0x0000000141D0B100

struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2MinionListStrc
{
    int dwMinionGUID;                       // 0x00
    char pad04[4];
    D2MinionListStrc* pNext;                // 0x08
};
struct D2AiControlStrc
{
    char pad00[0x38];
    unsigned short nAiFlags;                // 0x38
    char pad3A[2];
    int dwOwnerGUID;                        // 0x3C
    int dwOwnerType;                        // 0x40
    char pad44[0x1C];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
    D2MinionListStrc* pMinionList;          // 0x70
};
struct D2MonsterDataStrc
{
    char p000[0x1A];
    unsigned short nTypeFlags;              // 0x01A
    char p01C[0x1C];
    D2AiControlStrc* pAiControl;            // 0x038
};
struct D2SeedStrc_140430F70 { unsigned int nLow; unsigned int nHigh; };
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x000
    unsigned short nX;                      // 0x002
    unsigned short nOffsetY;                // 0x004
    unsigned short nY;                      // 0x006
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int nX;                                 // 0x010
    int nY;                                 // 0x014
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[4];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10];
    D2SeedStrc_140430F70 tSeed;                   // 0x028
    char p030[0x8];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };   // 0x038
};
struct D2ActiveRoomStrc;
struct D2MonSpawnParams_1404313D0
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* pUnused10;                        // 0x10
    int nMonsterId;                         // 0x18
    int nMode;                              // 0x1C
    int nUnk20;                             // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nUnk2C;                             // 0x2C
    short nFlags;                           // 0x30
    void* pUnused38;                        // 0x38
};
struct D2Offset_140430F70
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
extern const D2Offset_140430F70 g_0000000141733CA0[18];   // 0x0000000141733CA0

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2UnitStrc* sub_000000014042FF30(D2MonSpawnParams_1404313D0* pParams);   // 0x000000014042FF30

__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc_140430F70* pSeed)
{
    unsigned long long nSeed = pSeed->nLow * 1791398085ULL + pSeed->nHigh;
    pSeed->nLow = static_cast<unsigned int>(nSeed);
    pSeed->nHigh = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}
inline D2AiControlStrc* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    return pUnit->pMonsterData ? pUnit->pMonsterData->pAiControl : nullptr;
}

inline void AIGENERAL_SetOwnerData(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerGUID, int nOwnerType)
{
    if (pUnit->dwUnitType != 1)
        return;
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pUnit);
    pAiControl->nAiFlags &= 0xFFFC;
    pAiControl->dwOwnerGUIDEx = nOwnerGUID;
    pAiControl->dwOwnerTypeEx = nOwnerType;
    pAiControl->pGame = pGame;
}

inline void AIGENERAL_AllocMinionList(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMinion)
{
    if (pOwner->dwUnitType != 1)
        return;
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControl(pOwner);
    sub_00000001407D0100();
    D2MinionListStrc* pNode = (D2MinionListStrc*)g_0000000141D0B100.pVtbl->Alloc(&g_0000000141D0B100, 0x10, 0x10);
    *pNode = {};
    pNode->dwMinionGUID = pMinion->id;
    if (pAiControl->pMinionList)
        pNode->pNext = pAiControl->pMinionList;
    pAiControl->pMinionList = pNode;
}
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->nX : 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->nY : 0;
    }
}

// Spawns a group of monsters around a unit as its minions: each takes the next of six spots of the chosen formation
// (0 to 2) around the unit, starting at a random one, and is given the unit as its owner. Returns whether any spawned.
// 0x0000000140430F70
int sub_0000000140430F70(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMonsterId, int nX, int nCount, unsigned int nShape, short nFlags)
{
    if (!pUnit)
        return 0;

    int bSpawned = 0;
    if (nShape > 2)
        nShape = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    const int nOwnerId = pUnit->id;
    nX = UNITS_GetXPosition(pUnit);
    const int nY = UNITS_GetYPosition(pUnit);
    int nSpot = SEED_RollRandomNumber(&pUnit->tSeed) % 6;
    for (int i = 0; i < nCount; ++i)
    {
        D2MonSpawnParams_1404313D0 tParams;
        tParams.pGame = pGame;
        tParams.pRoom = pRoom;
        tParams.pUnused10 = nullptr;
        tParams.nMonsterId = nMonsterId;
        tParams.nMode = 1;
        tParams.nUnk20 = 0;
        tParams.nX = nX + g_0000000141733CA0[nShape * 6 + nSpot].nX;
        tParams.nY = nY + g_0000000141733CA0[nShape * 6 + nSpot].nY;
        tParams.nUnk2C = -1;
        tParams.nFlags = nFlags;
        tParams.pUnused38 = nullptr;
        nSpot = (nSpot + 5) % 6;
        D2UnitStrc* pMinion = sub_000000014042FF30(&tParams);
        if (pMinion)
        {
            bSpawned = 1;
            AIGENERAL_SetOwnerData(pGame, pMinion, nOwnerId, 1);
            AIGENERAL_AllocMinionList(pGame, pUnit, pMinion);
        }
    }
    return bSpawned;
}
