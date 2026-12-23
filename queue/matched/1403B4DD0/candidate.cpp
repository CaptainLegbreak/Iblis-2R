#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2GameStrc
{
    char p00[0x170];
    int dwGameFrame;                        // 0x170
};
struct AiControl_1403B4DD0
{
    char p00[0x38];
    unsigned short nFlags;                  // 0x38
    char p3A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
};
struct D2MonsterDataStrc
{
    char p00[0x38];
    AiControl_1403B4DD0* pAiControl;        // 0x38
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char p01[0x37];
    UnitEvent* next;                        // 0x38
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
    char p08[0x8];
    unsigned short nAimX;                   // 0x10
    unsigned short nAimY;                   // 0x12
    char p14[0x5C];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nPosY;                              // 0x14
};
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
    char p20[0xB10];
    unsigned int aStates[8];                // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };                                      // 0x038
    char p40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x20];
    UnitEvent* pLinkedUnits;                // 0x148
    char p150[0x6D];
    unsigned char nTableIndex;              // 0x1BD
};
struct D2DataTables
{
    char p00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
struct D2SummonArgStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    short nMonster;                         // 0x10
    short n12;                              // 0x12
    int nAiState;                           // 0x14
    int nMode;                              // 0x18
    int nX;                                 // 0x1C
    int nY;                                 // 0x20
    int nPetType;                           // 0x24
    int nPetMax;                            // 0x28
    int n2C;                                // 0x2C
};
struct SpawnArgs_140430680
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    unsigned short n32;                     // 0x32
    int n34;                                // 0x34
    void* pExtra = nullptr;                 // 0x38
};
D2UnitStrc* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
// iblis: differs the same object under the type this unit uses
static __declspec(noinline) int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void sub_00000001403B4C30(D2GameStrc* pGame, D2SummonArgStrc* pArgs, D2UnitStrc* pUnit);   // 0x00000001403B4C30
// iblis: differs the same object under the type this unit uses
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, AiControl_1403B4DD0* pAiControl, int nAiState);   // 0x0000000140441530
// iblis: differs the same object under the type this unit uses
void sub_00000001403AAEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x00000001403AAEE0
// iblis: differs the same object under the type this unit uses
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int n5, int n6, int n7);   // 0x0000000140336780

__forceinline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

__forceinline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline D2DynamicPathStrc* GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline D2UnitStrc* GetPathTarget(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit)
{
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

// The verified bodies of the callees that get the address of a local, kept here so the compiler sees that they do not
// keep it, as the original's whole-program build did.
// 0x00000001403B4750
static int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY)
{
    sub_0000000140378760(pGame, pUnit);
    D2DynamicPathStrc* pPath = GetPath(pUnit);
    D2UnitStrc* pTarget = GetPathTarget(pPath, pUnit);
    int nY = 0;
    if (pTarget)
    {
        *pX = GetX(pTarget);
        nY = GetY(pTarget);
    }
    else
    {
        *pX = pPath->nAimX;
        nY = pPath->nAimY;
    }
    *pY = nY;
    if (*pX && nY)
        return 1;
    return 0;
}

__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nTableIndex)->nStatesTxtRecordCount)
        return 0;
    if (!pUnit->stats || pUnit->stats->nFlags >= 0)
        return 0;
    return (pUnit->stats->aStates[nState >> 5] & (1u << (nState & 31))) != 0;
}
inline AiControl_1403B4DD0* GetAiControl(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pData = pUnit->pMonsterData;
    return pData ? pData->pAiControl : nullptr;

}
inline void SetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerId, int nOwnerType)
{
    if (pUnit->dwUnitType != 1)
        return;
    AiControl_1403B4DD0* pAiControl;
    if (!pUnit->pMonsterData)
        pAiControl = nullptr;
    else
        pAiControl = pUnit->pMonsterData->pAiControl;
    pAiControl->nFlags &= 0xFFFC;
    pAiControl->nOwnerId = nOwnerId;
    pAiControl->nOwnerType = nOwnerType;
    pAiControl->pGame = pGame;
}
inline int GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
inline unsigned int GetUnitId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->id; }
__forceinline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->next;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}
inline D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nClassId, int nMode, int n2C, unsigned short nFlags)
{
    SpawnArgs_140430680 tArgs;
    tArgs.n18 = nClassId;
    tArgs.n1C = nMode;
    tArgs.n20 = 0;
    tArgs.pRoom = pRoom;
    tArgs.n2C = n2C;
    tArgs.pGame = pGame;
    tArgs.p10 = nullptr;
    tArgs.n30 = nFlags;
    tArgs.nX = nX;
    tArgs.nY = nY;
    return Spawn(&tArgs);
}

// Makes a pet from the call's arguments near its owner and starts its behaviour a second later.
// 0x00000001403B4DD0
D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg)
{
    int nX;
    int nY;
    if (pArg->dwFlags & 1)
    {
        nX = pArg->nX;
        nY = pArg->nY;
    }
    else
        sub_00000001403B4750(pGame, pArg->pOwner, &nX, &nY);
    D2ActiveRoomStrc* pOwnerRoom = UNITS_GetRoom(pArg->pOwner);
    D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(pOwnerRoom, nX, nY);
    if (!pRoom)
        return nullptr;
    D2UnitStrc* pPet = SpawnMonster(pGame, pRoom, nX, nY, pArg->nMonster, pArg->nMode, -1, 66);
    if (!pPet)
    {
        if (pArg->dwFlags & 4)
            return nullptr;
        pPet = SpawnMonster(pGame, pRoom, nX, nY, pArg->nMonster, pArg->nMode, 4, 66);
        if (!pPet)
            return nullptr;
    }
    sub_00000001403B4C30(pGame, pArg, pPet);
    pPet->dwFlagEx |= 0x20000;
    D2UnitStrc* pOwner = pArg->pOwner;
    const int nOwnerId = GetUnitId(pOwner);
    SetOwner(pGame, pPet, nOwnerId, GetUnitType(pOwner));
    D2_ASSERT(!CheckState(pPet, 54));
    sub_0000000140441530(pGame, pPet, GetAiControl(pPet), pArg->nAiState);
    sub_00000001403AAEE0(pGame, pPet, 0);
    EVENT_DeleteEvent(pGame, pPet, 2);
    EVENT_SetEvent(pGame, pPet, 2, pGame->dwGameFrame + 25, 0, 0, 0);
    return pPet;
}
