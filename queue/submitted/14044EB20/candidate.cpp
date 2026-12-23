#include "D2Assert.h"

struct D2UnitStrc;
struct D2LevelStrc
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char p00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    unsigned int frame;                     // 0x170
    char p174[0x20BC];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
    char p08[0x8];
    unsigned short nAimX;                  // 0x10
    unsigned short nAimY;                  // 0x12
    char p14[0x5C];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nPosY;                              // 0x14
};
struct AiControl_14044EB20
{
    char p00[0x38];
    unsigned short nFlags;                  // 0x38
    char p3A[0xA];
    int nFrame;                             // 0x44
    char p48[0x18];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
    char p70[0x10];
    int nMinion;                            // 0x80
};
struct D2MonsterDataStrc
{
    char p00[0x20];
    unsigned char nUMods[9];                // 0x20
    char p29[0xF];
    AiControl_14044EB20* pAiControl;        // 0x38
};
struct D2MissileDataStrc
{
    char p00[0x30];
    int nTargetX;                           // 0x30
    int nTargetY;                           // 0x34
};
struct D2PlayerDataStrc
{
    char p00[0x94];
    unsigned int nUserId;                   // 0x94
};
struct UnitEvent
{
    unsigned char type;                    // 0x00
    char p01[0x37];
    UnitEvent* pNext;                       // 0x38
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
    union
    {
        D2MonsterDataStrc* pMonsterData;
        D2MissileDataStrc* pMissileData;
        D2PlayerDataStrc* pPlayerData;
    };                                      // 0x010
    char p018[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };                                      // 0x038
    char p040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x14];
    UnitEvent* pEvents;                     // 0x148
    char p150[0x8];
    D2UnitStrc* pListNext;                  // 0x158
    char p160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_1401B7560
{
    char p0000[0x80];
    unsigned int dwAuraLenCalc;             // 0x0080
    char p0084[0x1C];
    short nState;                       // 0x00A0
    char p00A2[0x6E];
    short n110;                             // 0x0110
    unsigned char nPetType;                 // 0x0112
    signed char n113;                       // 0x0113
    int nPetMax;                            // 0x0114
    char p0118[0xB0];
    int nMinimum;                          // 0x01C8
    int nSumLevelPerLevel;                  // 0x01CC
};
struct DataTables_14044EB20
{
    char p0000[0x2D0];
    int nStates;                            // 0x02D0
    char p02D4[0xCC4];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x364];
    int nPetTypeCount;                      // 0x1300
    char p1304[0x1FC];
    int* pLevelLimits;                      // 0x1500
};
struct D2DataTablesSlotStrc
{
    DataTables_14044EB20* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2SummonArgStrc
{
    unsigned long long dwFlags;             // 0x00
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

    D2SummonArgStrc() {}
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
struct AttachExtra
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
};
struct Record_14006CAE0
{
    char p00[0x54];
    short n54;                              // 0x54
    signed char nSpawnX;                    // 0x56
    signed char nSpawnY;                    // 0x57
    signed char nSpawnMode;                 // 0x58
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
D2UnitStrc* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
// iblis: differs it returns the new unit; other units only pass the pointer on
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, AiControl_14044EB20* pAiControl, int nAiState);   // 0x0000000140441530
// iblis: differs the same objects under the type names this unit uses
void sub_00000001403AAEE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x00000001403AAEE0
// iblis: differs the callers in this build clear the whole of r8d
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int n5, int n6, int n7);   // 0x0000000140336780
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
void SUNITDMG_KillMonster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg4);   // 0x0000000140399A60
void sub_0000000140363A00(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pUnit, int nArg4, int nArg5, AttachExtra* pExtra);   // 0x0000000140363A00
static __declspec(noinline) int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);
static __declspec(noinline) int sub_0000000140297F40(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY);
static __declspec(noinline) int sub_00000001403B6880(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY);
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);
static __declspec(noinline) void sub_00000001403B4C30(D2GameStrc* pGame, D2SummonArgStrc* pArgs, D2UnitStrc* pUnit);
static __declspec(noinline) D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg);

__forceinline DataTables_14044EB20* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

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

inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline int GetMonsterCount(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit && pUnit->tableIndex >= 1 && pUnit->tableIndex <= 3);
    return g_aDataTables[pUnit->tableIndex].pTables->nMonsterCount;
}

// 0x0000000140297F40
static int sub_0000000140297F40(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    if (bMonster && pUnit && pUnit->dwUnitType == 1)
    {
        Record_14006CAE0* pMonStats = sub_000000014006CAE0(pUnit->tableIndex, pUnit->dwClassId);
        if (pMonStats)
        {
            const int nSpawn = pMonStats->n54;
            if (pX)
                *pX = GetX(pUnit) + pMonStats->nSpawnX;
            if (pY)
                *pY = GetY(pUnit) + pMonStats->nSpawnY;
            if (pMode)
            {
                *pMode = pMonStats->nSpawnMode;
                if (static_cast<unsigned int>(*pMode) > 15)
                    *pMode = 1;
            }
            return nSpawn;
        }
    }
    else
    {
        Record_1401B7560* pSkillsTxt = sub_000000014006CD90(GetVersion(pUnit), nSkill);
        if (pSkillsTxt && pSkillsTxt->n110 >= 0 && pSkillsTxt->n110 < GetMonsterCount(pUnit))
        {
            if (pX)
                *pX = GetX(pUnit);
            if (pY)
                *pY = GetY(pUnit);
            if (pMode)
            {
                *pMode = pSkillsTxt->n113;
                if (static_cast<unsigned int>(*pMode) > 15)
                    *pMode = 1;
            }
            return pSkillsTxt->n110;
        }
    }
    return -1;
}

inline AiControl_14044EB20* GetControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData)
            return pMonsterData->pAiControl;
    }
    return nullptr;
}

// 0x00000001403B6880
static int sub_00000001403B6880(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    const unsigned char nVersion = GetVersion(pUnit);
    int nMonster = sub_0000000140297F40(pUnit, bMonster, nSkill, nUnused, pMode, pX, pY);
    if (!(nMonster >= 0 && nMonster < GetTables(nVersion)->nMonsterCount))
    {
        nMonster = GetControl(pUnit)->nMinion;
        if (nMonster <= 0 || nMonster >= GetTables(nVersion)->nMonsterCount)
            return -1;
    }
    return nMonster;
}

// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (static_cast<unsigned int>(pUnit->id) == nUnitId)
            return pUnit;
    return nullptr;
}

inline unsigned int GetUserId(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pPlayerData->nUserId;
}

inline void SetUserId(D2UnitStrc* pUnit, unsigned int nId)
{
    D2_ASSERT(pUnit);
    pUnit->pPlayerData->nUserId = nId;
}

inline int GetIdOrNone(D2UnitStrc* pUnit)
{
    return pUnit ? static_cast<unsigned int>(pUnit->id) : -1;
}

inline void Attach(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pUnit, int nArg4, int nArg5)
{
    AttachExtra tExtra;
    tExtra.p00 = nullptr;
    tExtra.n08 = 0;
    sub_0000000140363A00(pGame, pTarget, pUnit, nArg4, nArg5, &tExtra);
}

// 0x00000001403B4C30
static void sub_00000001403B4C30(D2GameStrc* pGame, D2SummonArgStrc* pArgs, D2UnitStrc* pUnit)
{
    if (!(static_cast<unsigned int>(pArgs->dwFlags) & 8) && pUnit)
        pUnit->dwFlagEx |= 0x80000000;
    if (static_cast<unsigned int>(pArgs->dwFlags) & 2)
    {
        D2UnitStrc* pTarget = pArgs->pOwner;
        if (D2UnitStrc* pUser = FindUnit(pGame, 1, GetUserId(pTarget)))
        {
            if (pUser->secondaryFlags & 0x100)
                Remove(pGame, pUser);
            else
            {
                pUser->dwFlagEx |= 0x4000000;
                SUNITDMG_KillMonster(pGame, pUser, pTarget, 1);
            }
        }
        SetUserId(pTarget, -1);
        SetUserId(pArgs->pOwner, GetIdOrNone(pUnit));
    }
    Attach(pGame, pArgs->pOwner, pUnit, pArgs->nPetType, pArgs->nPetMax < 1 ? 1 : pArgs->nPetMax);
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
    if (nState >= GetTables(pUnit->tableIndex)->nStates)
        return 0;
    if (!pUnit->stats || pUnit->stats->nFlags >= 0)
        return 0;
    return (pUnit->stats->aStates[nState >> 5] & (1u << (nState & 31))) != 0;
}

inline AiControl_14044EB20* GetAiControl(D2UnitStrc* pUnit)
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
    AiControl_14044EB20* pAiControl;
    if (!pUnit->pMonsterData)
        pAiControl = nullptr;
    else
        pAiControl = pUnit->pMonsterData->pAiControl;
    pAiControl->nFlags &= 0xFFFC;
    pAiControl->nOwnerId = nOwnerId;
    pAiControl->nOwnerType = nOwnerType;
    pAiControl->pGame = pGame;
}

inline int GetTypeOrNone(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; }
inline unsigned int GetUnitId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->id; }

__forceinline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pEvents; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNext;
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

// 0x00000001403B4DD0
static D2UnitStrc* sub_00000001403B4DD0(D2GameStrc* pGame, D2SummonArgStrc* pArg)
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
    SetOwner(pGame, pPet, nOwnerId, GetTypeOrNone(pOwner));
    D2_ASSERT(!CheckState(pPet, 54));
    sub_0000000140441530(pGame, pPet, GetAiControl(pPet), pArg->nAiState);
    sub_00000001403AAEE0(pGame, pPet, 0);
    EVENT_DeleteEvent(pGame, pPet, 2);
    EVENT_SetEvent(pGame, pPet, 2, pGame->frame + 25, 0, 0, 0);
    return pPet;
}

void sub_0000000140281150(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140281150
// iblis: differs the same objects under the type names this unit uses
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pCallback, int nArg1, int nArg2, int nArg3);   // 0x0000000140336310
void sub_00000001404367B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001404367B0
void SKILLS_ScaleSummonedPetStats(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, Record_1401B7560* pSkillsTxt, int nSkill, int nLevel);   // 0x000000014044E7B0
// Argument 3 of 0x14044E510 is never read, so the link dropped it, and what the original passed is not known: the 0 stands for it.
void SKILLS_EquipMonsterFromTable(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nSkill, int nLevel, int nMonLevel, int nUnused);   // 0x000000014044E510
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0

struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
// iblis: differs the same objects under the type names this unit uses

inline int GetStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, (nStat << 16) + nLayer, pRecord);
}

typedef void (*UModFunction)(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique);
extern UModFunction const g_pfn_1419F2AF8;   // 0x00000001419F2AF8

inline unsigned char* GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
        return nullptr;
    return pMonsterData->nUMods;
}

inline void AddUMod(D2UnitStrc* pUnit, unsigned char nUMod)
{
    if (pUnit->dwUnitType != 1)
        return;
    unsigned char* pUMods = GetUMods(pUnit);
    if (!pUMods)
        return;
    int i = 0;
    for (unsigned char* pUMod = pUMods; i < 9; pUMod++, i++)
    {
        if (!*pUMod)
        {
            pUMods[i] = nUMod;
            if (g_pfn_1419F2AF8)
                g_pfn_1419F2AF8(pUnit, nUMod, 0);
            return;
        }
    }
}

inline int GetNode(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nNode;
}

inline void SetFlagEx(D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
}

inline int GetPetType(DataTables_14044EB20* pTables, int nType)
{
    if (nType >= pTables->nPetTypeCount)
        return 0;
    return nType;
}

inline int GetSummonLevel(unsigned char nVersion, int nSkill, int nLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(nVersion, nSkill);
    if (!pSkillsTxt)
        return 0;
    if (nLevel <= 0)
        return 0;
    return pSkillsTxt->nMinimum + (nLevel - 1) * pSkillsTxt->nSumLevelPerLevel;
}

inline int GetMaxLevel(unsigned char nVersion)
{
    return GetTables(nVersion)->pLevelLimits[0];
}

// The highest and lowest level as 1.14d's macros give them, which take each value twice.
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
inline int CapLevel(unsigned char nVersion, int nLevel)
{
    return D2_MAX(nLevel, 1) < GetMaxLevel(nVersion) ? D2_MAX(nLevel, 1) : GetMaxLevel(nVersion);
}

inline void RemoveEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pEvents; pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}

// SKILLS_SrvDo049_ShadowWarrior_Master (1.14d 0x005D6E70, body from Iblis-Codex): makes the assassin's shadow beside the unit, equips
// it for its level and ends it when the skill's time is over.
// 0x000000014044EB20
int sub_000000014044EB20(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    SetFlagEx(pUnit);
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (!pSkillsTxt)
        return 0;
    int nMode;
    // the fourth argument is never read and the link removed it, so its value here is not known
    const int nMonster = sub_00000001403B6880(pUnit, 0, nSkill, 0, &nMode, nullptr, nullptr);
    if (nMonster < 0)
        return 0;
    unsigned int nType = pSkillsTxt->nPetType;
    DataTables_14044EB20* pTables = GetTables(pGame->nItemsTxtVersion);
    D2SummonArgStrc tArg;
    if (pSkillsTxt)
        tArg.dwFlags = 0;
    tArg.n12 = 0;
    tArg.nX = 0;
    tArg.nY = 0;
    tArg.n2C = 0;
    tArg.pOwner = pUnit;
    tArg.nMonster = nMonster;
    tArg.nAiState = 0;
    tArg.nMode = nMode;
    nType = GetPetType(pTables, nType);
    tArg.nPetType = static_cast<unsigned char>(nType);
    tArg.nPetMax = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
    D2UnitStrc* pPet = sub_00000001403B4DD0(pGame, &tArg);
    if (!pPet)
        return 0;
    STATLIST_SetUnitStat(pPet, 12, GetStat(pUnit, 12, 0), 0);
    SKILLS_ScaleSummonedPetStats(pGame, pUnit, pPet, pSkillsTxt, nSkill, nLevel);
    const int nMonLevel = CapLevel(pGame->nItemsTxtVersion, GetSummonLevel(pGame->nItemsTxtVersion, nSkill, nLevel));
    SKILLS_EquipMonsterFromTable(pGame, pUnit, pPet, 0, nLevel, nMonLevel, 0);
    RemoveEvents(pGame, pPet, 2);
    Event(pGame, pPet, 2, pGame->frame + 20, nullptr, 0, 0, 0);
    const short nState = pSkillsTxt->nState;
    if (nState > 0 && nState < GetTables(pGame->nItemsTxtVersion)->nStates)
        sub_000000014029D1C0(pPet, nState, 1);
    sub_0000000140281150(pPet, pUnit);
    const int nDuration = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwAuraLenCalc, nSkill, nLevel);
    if (nDuration > 0)
    {
        Event(pGame, pPet, 7, pGame->frame + nDuration, nullptr, 21, 0, 0);
        AddUMod(pPet, 21);
    }
    sub_00000001404367B0(pGame, pPet, nullptr, GetNode(pUnit));
    return 1;
}
