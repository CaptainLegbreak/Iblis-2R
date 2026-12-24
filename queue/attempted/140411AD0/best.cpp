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
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char p14[0x5C];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nPosY;                              // 0x14
};
struct AiControl_140411AD0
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
    AiControl_140411AD0* pAiControl;        // 0x38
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
    unsigned char nType;                    // 0x00
    char p01[0x37];
    UnitEvent* pNext;                       // 0x38
};
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
    int nState;                             // 0x20
    char p24[0x44];
    D2StatListStrc* pNext;                  // 0x68
    char p70[0x60];
    D2StatListStrc* pFirstList;             // 0xD0
    D2StatListStrc* pSecondList;            // 0xD8
    char pE0[0xA50];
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
    char p0000[0x110];
    short n110;                             // 0x0110
    signed char nPetType;                   // 0x0112
    signed char n113;                       // 0x0113
    int nPetMax;                            // 0x0114
};
struct D2DataTablesStrc
{
    char p0000[0x2D0];
    int nStates;                            // 0x02D0
    char p02D4[0xCC4];
    int nMonsterCount;                      // 0x0F98
    char p0F9C[0x364];
    int nPetTypeCount;                      // 0x1300
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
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
struct SpawnArgs_1403E4640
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
struct Record_1400670E0
{
    char p00[0x50];
    short n50;                              // 0x50
    char p52[0x2];
    short n54;                              // 0x54
    signed char nSpawnX;                    // 0x56
    signed char nSpawnY;                    // 0x57
    signed char nSpawnMode;                 // 0x58
    char p59[0xF];
    short n68;                              // 0x68
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
D2UnitStrc* Spawn(SpawnArgs_1403E4640* pArgs);   // 0x00000001403E3D80
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
void sub_00000001403F5EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiControl_140411AD0* pAiControl, int nAiState);   // 0x00000001403F5EB0
void sub_000000014035F140(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x000000014035F140
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int n5, int n6, int n7);   // 0x00000001402EC310
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
void Kill(void* pGame, void* pUnit, D2UnitStrc* pTarget, int nArg4);   // 0x000000014034E540
void sub_0000000140318680(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pUnit, int nArg4, int nArg5, AttachExtra* pExtra);   // 0x0000000140318680
static __declspec(noinline) int sub_0000000140368A20(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);
static __declspec(noinline) int sub_00000001402502E0(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY);
static __declspec(noinline) int sub_000000014036AB50(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY);
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);
static __declspec(noinline) void sub_0000000140368F00(D2GameStrc* pGame, D2SummonArgStrc* pArgs, D2UnitStrc* pUnit);
static __declspec(noinline) D2UnitStrc* sub_00000001403690A0(D2GameStrc* pGame, D2SummonArgStrc* pArg);

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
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
// 0x0000000140368A20
static int sub_0000000140368A20(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY)
{
    sub_000000014032D070(pGame, pUnit);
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
        *pX = pPath->nTargetX;
        nY = pPath->nTargetY;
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

// 0x00000001402502E0
static int sub_00000001402502E0(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    if (bMonster && pUnit && pUnit->dwUnitType == 1)
    {
        Record_1400670E0* pMonStats = sub_00000001400670E0(pUnit->tableIndex, pUnit->dwClassId);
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
        Record_1401B7560* pSkillsTxt = sub_0000000140067390(GetVersion(pUnit), nSkill);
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

inline AiControl_140411AD0* GetControl(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData)
            return pMonsterData->pAiControl;
    }
    return nullptr;
}

// 0x000000014036AB50
static int sub_000000014036AB50(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    const unsigned char nVersion = GetVersion(pUnit);
    int nMonster = sub_00000001402502E0(pUnit, bMonster, nSkill, nUnused, pMode, pX, pY);
    if (!(nMonster >= 0 && nMonster < GetTables(nVersion)->nMonsterCount))
    {
        nMonster = GetControl(pUnit)->nMinion;
        if (nMonster <= 0 || nMonster >= GetTables(nVersion)->nMonsterCount)
            return -1;
    }
    return nMonster;
}

// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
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
    sub_0000000140318680(pGame, pTarget, pUnit, nArg4, nArg5, &tExtra);
}

// 0x0000000140368F00
static void sub_0000000140368F00(D2GameStrc* pGame, D2SummonArgStrc* pArgs, D2UnitStrc* pUnit)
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
                Kill(pGame, pUser, pTarget, 1);
            }
        }
        SetUserId(pTarget, -1);
        SetUserId(pArgs->pOwner, GetIdOrNone(pUnit));
    }
    Attach(pGame, pArgs->pOwner, pUnit, pArgs->nPetType, pArgs->nPetMax < 1 ? 1 : pArgs->nPetMax);
}

__forceinline int CheckState(D2UnitStrc* pUnit, int nState)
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

inline AiControl_140411AD0* GetAiControl(D2UnitStrc* pUnit)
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
    AiControl_140411AD0* pAiControl;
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
        if (pEvent->nType == nType)
            sub_00000001402EB5B0(pGame, pEvent);
    }
}

inline D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nClassId, int nMode, int n2C, unsigned short nFlags)
{
    SpawnArgs_1403E4640 tArgs;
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

// 0x00000001403690A0
static D2UnitStrc* sub_00000001403690A0(D2GameStrc* pGame, D2SummonArgStrc* pArg)
{
    int nX;
    int nY;
    if (pArg->dwFlags & 1)
    {
        nX = pArg->nX;
        nY = pArg->nY;
    }
    else
        sub_0000000140368A20(pGame, pArg->pOwner, &nX, &nY);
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
    sub_0000000140368F00(pGame, pArg, pPet);
    pPet->dwFlagEx |= 0x20000;
    D2UnitStrc* pOwner = pArg->pOwner;
    const int nOwnerId = GetUnitId(pOwner);
    SetOwner(pGame, pPet, nOwnerId, GetTypeOrNone(pOwner));
    D2_ASSERT(!CheckState(pPet, 54));
    sub_00000001403F5EB0(pGame, pPet, GetAiControl(pPet), pArg->nAiState);
    sub_000000014035F140(pGame, pPet, 0);
    EVENT_DeleteEvent(pGame, pPet, 2);
    EVENT_SetEvent(pGame, pPet, 2, pGame->frame + 25, 0, 0, 0);
    return pPet;
}

// The verified bodies of two callees without side effects: the original's whole-program build saw that the value of stat 350 isn't
// used and left out the call that reads it.
struct Entry_14020B870
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};

struct Table_14020B870
{
    Entry_14020B870* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

inline Entry_14020B870* LowerBound_14020B870(Entry_14020B870* pFirst, Entry_14020B870* pLast, int nKey)
{
    while (pFirst != pLast)
    {
        Entry_14020B870* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

// Non-original index-return lookup boundary models the observed signed-index result check.
inline int FindIndex(Table_14020B870* table,int key) {
 auto* first=LowerBound_14020B870(table->pEntries,table->pEntries+table->nCount,key);
 if(first!=table->pEntries+table->nCount && first->nKey==key)return (int)(first-table->pEntries);
 return -1;
}
// 0x000000014020B870
Entry_14020B870* sub_000000014020B870(Table_14020B870* table,int key) {
 int i=FindIndex(table,key);
 return i>=0?table->pEntries+i:nullptr;
}

struct Table_14020BB00
{
    char _unk0x00[0xB8];
};

struct Entry_14020BB00
{
    int n00;
    int nValue;                     // 0x04
};

enum Mode_14020BB00_Kind
{
    MODE_14020BB00_0 = 0,
    MODE_14020BB00_1 = 1,
};

struct Mode_14020BB00
{
    Mode_14020BB00_Kind nMode;      // 0x00
};

struct StatList
{
    char _unk0x00[0x1C];
    int flags;                      // 0x1C
    char _unk0x20[0x10];
    Table_14020BB00 tPrimary;       // 0x30
    Table_14020BB00 tSecondary;     // 0xE8
};

struct StatRecord
{
    char _unk0x00[5];
    unsigned char nFlags;           // 0x05
    char _unk0x06[0x0E];
    unsigned char nShift;           // 0x14
    char _unk0x15[0x13];
    int nMinimum;                   // 0x28
};

// Null-safe unit-type accessor; type 6 is the game's absent-unit sentinel.
static inline int GetType(const Mode_14020BB00* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->nMode;
}

// 0x000000014020BB00
int sub_000000014020BB00(StatList* pStatList, int nKey, StatRecord* pRecord)
{
    Entry_14020BB00* pEntry = ((Entry_14020BB00*)sub_000000014020B870((Table_14020B870*)&pStatList->tPrimary, nKey));
    if (!pEntry)
        return 0;
    int nValue = pEntry->nValue;
    if (pRecord && (pRecord->nFlags & 2) && pStatList->flags < 0)
    {
        Mode_14020BB00* pModeLocal = *(Mode_14020BB00**)((char*)pStatList + 0xE0);
    Mode_14020BB00*& pMode = pModeLocal;
        if ((GetType(pMode) == 0 || GetType(pMode) == 1))
        {
            if (nValue < pRecord->nMinimum)
                nValue = pRecord->nMinimum << pRecord->nShift;
        }
    }
    return nValue;
}

D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nId);   // 0x000000014032BC80
struct D2SkeletonGearStrc
{
    char p00[0xA];
    unsigned char nWeapon;                  // 0x0A
};
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
int sub_000000014024D2D0(D2UnitStrc* pUnit, int includeDead);   // 0x000000014024D2D0
void sub_000000014040E500(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014040E500
D2SkeletonGearStrc* sub_00000001401E6B50(unsigned char nSlot, int nId);   // 0x00000001401E6B50
void sub_00000001402EF360(D2UnitStrc* pUnit);   // 0x00000001402EF360
void sub_00000001402EF1F0(D2UnitStrc* pUnit);   // 0x00000001402EF1F0
void sub_00000001401F79B0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001401F79B0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
void sub_0000000140410F10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pPet, int nWeapon, int nSkill, int nLevel);   // 0x0000000140410F10
void sub_0000000140410CC0(D2UnitStrc* pSeedUnit, D2UnitStrc* pUnit, int nWeapon, int nLevel, int bShield, int bWeapon);   // 0x0000000140410CC0
int sub_00000001404118E0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pPet, int nLevel, int nBonus);   // 0x00000001404118E0
void sub_0000000140411140(void* pGame, void* pUnit, void* pPet, int nSkill, int nLevel, int nArg6, int nArg7);   // 0x0000000140411140
void sub_0000000140410AC0(D2UnitStrc* pCaster, D2UnitStrc* pUnit);   // 0x0000000140410AC0
void sub_00000001403EAB20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x00000001403EAB20
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0

inline bool HasCorpse(unsigned char nVersion, short nClass)
{
    return sub_00000001400670E0(nVersion, nClass)->n68 != 0;
}

inline int GetSummonId(D2UnitStrc* pUnit, int bMonster, int nSkill, int nUnused, int* pMode, int* pX, int* pY)
{
    const unsigned char nVersion = GetVersion(pUnit);
    int nMonster = sub_00000001402502E0(pUnit, bMonster, nSkill, nUnused, pMode, pX, pY);
    if (!(nMonster >= 0 && nMonster < GetTables(nVersion)->nMonsterCount))
    {
        nMonster = GetControl(pUnit)->nMinion;
        if (nMonster <= 0 || nMonster >= GetTables(nVersion)->nMonsterCount)
            return -1;
    }
    return nMonster;
}

inline void LeaveOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return;
    AiControl_140411AD0* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return;
    D2UnitStrc* pOwner = sub_000000014032BC80(pAiControl->pGame, pAiControl->nOwnerType, pAiControl->nOwnerId);
    if (!pOwner || pOwner->dwUnitType != 1)
        return;
    if (pOwner == pUnit)
        sub_00000001402EF360(pUnit);
    else
        sub_00000001402EF1F0(pUnit);
}

inline D2StatListStrc* FindStatList(D2UnitStrc* pUnit, int nState)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pStats = pUnit->stats;
    if (pStats && pStats->nFlags < 0 && nState)
    {
        for (D2StatListStrc* pList = pStats->pFirstList; pList; pList = pList->pNext)
        {
            if (pList->nState == nState)
                return pList;
        }
        for (D2StatListStrc* pList = pStats->pSecondList; pList; pList = pList->pNext)
        {
            if (pList->nState == nState)
                return pList;
        }
    }
    return nullptr;
}

inline int GetListStat(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB00(reinterpret_cast<StatList*>(pStatList), (nStat << 16) + nLayer, pRecord);
}

inline int GetMasteryLevel(D2UnitStrc* pUnit)
{
    int nSkill = 0;
    int nLevel = 1;
    if (CheckState(pUnit, 97))
    {
        D2StatListStrc* pStatList = FindStatList(pUnit, 97);
        if (pStatList)
        {
            nSkill = GetListStat(pUnit->tableIndex, pStatList, 350, 0);
            nLevel = GetListStat(pUnit->tableIndex, pStatList, 351, 0);
        }
    }
    return nLevel;
}

inline int GetNodeOf(D2UnitStrc* pUnit) { return pUnit->nNode; }

// SKILLS_SrvDo031_RaiseSkeleton_Mage (1.14d 0x005C4B00, body from Iblis-Codex): a skeleton rises from the corpse the caster aims at.
// 0x0000000140411AD0
int sub_0000000140411AD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    sub_000000014032D070(pGame, pUnit);
    D2UnitStrc* pTarget = GetPathTarget(GetPath(pUnit), pUnit);
    if (!pTarget || !sub_000000014024D2D0(pTarget, 0) || !HasCorpse(pTarget->tableIndex, pTarget->dwClassId))
        return 0;
    sub_000000014040E500(pGame, pUnit);
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkill);
    if (!pSkillsTxt)
        return 0;
    int nMode;
    // the fourth argument is never read and the link removed it, so its value here is not known
    const int nMonster = GetSummonId(pUnit, 0, nSkill, 0, &nMode, nullptr, nullptr);
    if (nMonster < 0)
        return 0;
    const int nPetType = pSkillsTxt->nPetType;
    if (nPetType < 0 || nPetType >= GetTables(pGame->nItemsTxtVersion)->nPetTypeCount)
        return 0;
    const int nX = GetX(pTarget);
    const int nY = GetY(pTarget);
    const int nWeapon = sub_00000001401E6B50(pGame->nItemsTxtVersion, sub_00000001400670E0(pGame->nItemsTxtVersion, pTarget->dwClassId)->n50)->nWeapon;
    LeaveOwner(pGame, pTarget);
    sub_00000001401F79B0(UNITS_GetRoom(pTarget), !pTarget ? 6 : pTarget->dwUnitType, !pTarget ? -1 : pTarget->id);
    Remove(pGame, pTarget);
    D2SummonArgStrc tArg;
    tArg.n12 = 0;
    tArg.n2C = 0;
    tArg.nMonster = nMonster;
    tArg.nAiState = 0;
    tArg.nMode = nMode;
    tArg.dwFlags = 1;
    tArg.pOwner = pUnit;
    tArg.nX = nX;
    tArg.nY = nY;
    tArg.nPetType = nPetType;
    tArg.nPetMax = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->nPetMax, nSkill, nLevel);
    D2UnitStrc* pPet = sub_00000001403690A0(pGame, &tArg);
    if (!pPet)
        return 0;
    sub_00000001404118E0(pGame, pUnit, pPet, 0, nLevel);
    switch (pPet->dwClassId)
    {
    case 363:
        sub_0000000140410F10(pGame, pUnit, pPet, nWeapon, nSkill, nLevel);
        break;
    case 364:
        sub_0000000140410CC0(pUnit, pPet, nWeapon, GetMasteryLevel(pUnit), 0, 1);
        break;
    }
    sub_0000000140411140(pGame, pUnit, pPet, nSkill, nLevel, pUnit->dwOwnerGUID, 0);
    sub_0000000140410AC0(pUnit, pPet);
    // the third argument is never read and the link removed it, so its value here is not known
    sub_00000001403EAB20(pGame, pPet, nullptr, pUnit->nNode);
    return 1;
}
