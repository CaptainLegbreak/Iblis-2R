#include "D2Assert.h"
#include <new>

struct D2UnitStrc;

struct D2QuestStrc
{
    int nId;                                // 0x000
    char p004[0x30C];
    D2QuestStrc* pNext;                     // 0x310
};

struct D2QuestInfoStrc
{
    D2QuestStrc* pLastQuest;                    // 0x00
};

struct QuestLink
{
    D2QuestStrc* pQuest;                    // 0x00
    QuestLink* pNext;                       // 0x08

    QuestLink() : pQuest(nullptr), pNext(nullptr) {}
};

struct D2GameStrc
{
    char p000[0x101];
    unsigned char b101;                     // 0x101
    char p102[0x2];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x1];
    int dwGameType;                               // 0x108
    char p10C[0x34];
    int nClients;                           // 0x140
    char p144[0x28];
    unsigned int nSkillUseCounter;                   // 0x16C
    unsigned int dwGameFrame;               // 0x170
    char p174[0x2064];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
    char p21E0[0x15494];
    int bUberMephistoDead;                  // 0x17674
    int bUberDiabloDead;                    // 0x17678
    int bUberBaalDead;                      // 0x1767C
};

struct D2AiControlStrc
{
    char p000[0x44];
    int aParams[3];                         // 0x044
    char p050[0x10];
    D2GameStrc* pGame;                      // 0x060
    int dwOwnerGUIDEx;                      // 0x068
    int dwOwnerTypeEx;                      // 0x06C
};

// The game a monster counts for: its own, or the one a fight like the Pandemonium's gives it.
struct GameInfoBase_1403DE390
{
    unsigned char nDifficulty;              // 0x00
    unsigned char nVersion;                 // 0x01
    int n04;                                // 0x04
};

struct GameInfo_1403DE390 : GameInfoBase_1403DE390
{
    unsigned char b08;                      // 0x08
};

struct MonsterInfo_1403DE390
{
    GameInfo_1403DE390 tGame;               // 0x00
    int n0C, n10, n14, n18, n1C, n20, n24, n28, n2C, n30, n34;
};

struct D2MonsterDataStrc
{
    char p000[0x18];
    unsigned short nNameSeed;               // 0x018
    unsigned short nTypeFlags;              // 0x01A
    char p01C[0x4];
    unsigned char nUMods[10];               // 0x020
    short nBossId;                          // 0x02A
    char p02C[0x4];
    D2AiControlStrc* pAiControl;            // 0x030
    char p038[0x38];
    unsigned short wMonsterFlags;           // 0x070
    char p072[0x6];
    MonsterInfo_1403DE390 tInfo;            // 0x078
};

struct StatList
{
    char p000[0x1C];
    int flags;                              // 0x01C
    char p020[0x48];
    StatList* previous;                    // 0x068
    char p070[0x20];
    StatList* last;                  // 0x090
    StatList* lastDynamic;                     // 0x098
    char p0A0[0xA50];
    unsigned int aBits[32];                 // 0xAF0
};

struct UnitEvent
{
    unsigned char type;                    // 0x00
    char p01[0x37];
    UnitEvent* pNext;                       // 0x38
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2DynamicPathStrc
{
    unsigned short nFracX;                  // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nFracY;                  // 0x04
    unsigned short nY;                      // 0x06
};

struct D2StaticCoordsStrc
{
    char p00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x10];
    D2SeedStrc tSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticCoordsStrc* pStaticPath;
    };
    char p040[0x48];
    StatList* stats;                        // 0x088
    char p090[0x30];
    QuestLink* pQuestEvents;                 // 0x0C0
    char p0C8[0x50];
    unsigned int dwDropItemCode;                // 0x118
    char p11C[0x8];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char p130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1400C5F30
{
    char p000[0xBC];
    unsigned int dwRangeCalc;               // 0x0BC
    char p0C0[0x10C];
};

struct D2DataTablesStrc
{
    char p000[0x298];
    int nFlagCount;                         // 0x298
    char p29C[0x13C];
    const unsigned int* pAiTable;           // 0x3D8
    char p3E0[0xB80];
    int nMonStats;                          // 0xF60
    char pF64[0x1BC];
    Record_1400C5F30* pMissileRecords;        // 0x1120
    unsigned long long nMissileRecords;       // 0x1128
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

// The bit masks as the link knew them, so that their values end up in the code.
static const int g_aMasks[32] = {
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000,
    0x10000000, 0x20000000, 0x40000000, static_cast<int>(0x80000000),
};

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int DATATBLS_GetNumStates(unsigned char nVersion)
{
    return DATATBLS_GetDataTables(nVersion)->nFlagCount;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline int UNITS_CheckFlag(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->dwFlagEx & dwFlag) ? 1 : 0;
}

inline int UNITS_CheckFlagEx(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->secondaryFlags & dwFlag) ? 1 : 0;
}

// UnitIsDead
inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (UNITS_CheckFlag(pUnit, 0x10000))
        return 1;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 1:
        switch (UNITS_GetAnimMode(pUnit))
        {
        case 0:
        case 12:
            return 1;
        }
        return 0;
    case 0:
        switch (UNITS_GetAnimMode(pUnit))
        {
        case 0:
        case 17:
            return 1;
        }
        return 0;
    }
    if (UNITS_CheckFlagEx(pUnit, 0x4000000))
        return 1;
    return 0;
}

// StatsCheckState
inline int STATLIST_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    if (!(pStats->flags & 0x80000000))
        return 0;
    if (nState < 0 || nState >= 0x1FF)
        return 0;
    return pStats->aBits[nState >> 5] & g_aMasks[nState & 31];
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState < 0 || nState >= DATATBLS_GetNumStates(UNITS_GetVersion(pUnit)))
        return 0;
    return STATLIST_CheckState(pUnit, nState);
}

inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return nullptr;
    return pUnit->pMonsterData;
}

inline int MONSTERS_CheckMonsterFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return 0;
    return (pData->wMonsterFlags & nFlag) ? 1 : 0;
}

inline bool MONSTERS_GetInfo(D2UnitStrc* pUnit, MonsterInfo_1403DE390* pInfo)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return false;
    *pInfo = pData->tInfo;
    return true;
}

inline GameInfo_1403DE390 SUNIT_GetGameInfo(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameInfo_1403DE390 tInfo;
    tInfo.nDifficulty = pGame->nSlot;
    tInfo.b08 = pGame->b101;
    tInfo.nVersion = pGame->nItemsTxtVersion;
    tInfo.n04 = pGame->dwGameType;
    if (UNITS_GetUnitType(pUnit) == 1 && MONSTERS_CheckMonsterFlag(pUnit, 4))
    {
        MonsterInfo_1403DE390 tOwn;
        if (MONSTERS_GetInfo(pUnit, &tOwn))
            tInfo = tOwn.tGame;
    }
    return tInfo;
}

inline StatList* STATLIST_FindList(StatList* pStats, unsigned int dwFlags)
{
    if (!pStats)
        return nullptr;
    StatList* p = pStats;
    if (p->flags & 0x80000000)
    {
        if (dwFlags & 0x2000)
            p = p->lastDynamic;
        else
            p = p->last;
    }
    dwFlags &= ~0x2000u;
    while (p)
    {
        if (p->flags & dwFlags)
            return p;
        p = p->previous;
    }
    return nullptr;
}

inline StatList* STATLIST_GetUnitList(D2UnitStrc* pUnit, unsigned int dwFlags)
{
    if (!pUnit)
        return nullptr;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return nullptr;
    if (!(pStats->flags & 0x80000000))
        return nullptr;
    return STATLIST_FindList(pStats, dwFlags);
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};

inline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}

inline bool IsPowerOf2(unsigned int n) { return (n & (n - 1)) == 0; }
inline int SEED_RollLimited(D2SeedStrc* pSeed, unsigned int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_Roll(pSeed) % (unsigned int)nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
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

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline unsigned int GAME_NewCastId(D2GameStrc* pGame)
{
    if (!pGame)
        return ~0u;
    const unsigned int& nCounter = pGame->nSkillUseCounter;
    const unsigned int nCastId = nCounter == 0x7FFFFFFEu ? 1 : nCounter + 1;
    pGame->nSkillUseCounter = nCastId;
    return nCastId;
}

struct Record_1400DD5D0;
struct StatRecord;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int GetTotal(StatList* pStats, int nLayerStat, StatRecord* pRecord);   // 0x000000014020BB70

inline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) + nLayer, reinterpret_cast<StatRecord*>(pRecord));
}

void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0

inline UnitEvent* UNITS_GetEvents(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return pUnit->pLinkedUnits;
}

inline void EVENT_RemoveAll(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pEvent = UNITS_GetEvents(pUnit);
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_00000001402EB5B0(pGame, pEvent);
        pEvent = pNext;
    }
}

inline bool MONSTERS_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return false;
    if (pData->nTypeFlags & nFlag)
        return true;
    return false;
}

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}

inline int AI_GetParam(D2UnitStrc* pUnit, int nParam)
{
    D2AiControlStrc* pAi = MONSTERS_GetAiControl(pUnit);
    if (pAi)
    {
        switch (nParam)
        {
        case 1:
            return pAi->aParams[0];
        case 2:
            return pAi->aParams[1];
        case 3:
            return pAi->aParams[2];
        }
        return 0;
    }
    return 0;
}

inline void AI_SetParam(D2UnitStrc* pUnit, int nParam, int nValue)
{
    D2AiControlStrc* pAi = MONSTERS_GetAiControl(pUnit);
    if (pAi)
    {
        switch (nParam)
        {
        case 1:
            pAi->aParams[0] = nValue;
            break;
        case 2:
            pAi->aParams[1] = nValue;
            break;
        case 3:
            pAi->aParams[2] = nValue;
            break;
        }
    }
}

inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int dwFlag, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->dwFlagEx |= dwFlag;
    else
        pUnit->dwFlagEx &= ~dwFlag;
}

struct IAllocator_415AEB00
{
    virtual void* Reserved();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

inline IAllocator_415AEB00* GetPool()
{
    sub_000000014075F1C0();
    return &allocator;
}

inline QuestLink* UNITS_GetQuestLinks(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pQuestEvents;
}

inline void UNITS_SetQuestLinks(D2UnitStrc* pUnit, QuestLink* pLink)
{
    D2_ASSERT(pUnit);
    pUnit->pQuestEvents = pLink;
}

inline D2QuestStrc* QUESTS_Get(D2GameStrc* pGame, int nId)
{
    D2QuestInfoStrc* pInfo = pGame->pQuestControl;
    if (nId < 0)
        return nullptr;
    if (!pInfo)
        return nullptr;
    D2QuestStrc* pQuest = pInfo->pLastQuest;
    while (pQuest)
    {
        if (pQuest->nId == nId)
            return pQuest;
        pQuest = pQuest->pNext;
    }
    return nullptr;
}

inline int QUESTS_LinkUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2QuestStrc* pQuest)
{
    QuestLink* pLink = UNITS_GetQuestLinks(pUnit);
    while (pLink && pLink->pQuest)
    {
        if (pLink->pQuest == pQuest)
            return 0;
        pLink = pLink->pNext;
    }
    QuestLink* pNew = new (GetPool()->Alloc(sizeof(QuestLink), 16)) QuestLink();
    pNew->pQuest = pQuest;
    pNew->pNext = UNITS_GetQuestLinks(pUnit);
    UNITS_SetQuestLinks(pUnit, pNew);
    return 1;
}

struct Record_140180910
{
    char p00[0x10];
    unsigned char nFlags[4];                // 0x10
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001402554A0

inline void UNITS_SetSecondaryFlag(D2UnitStrc* pUnit, unsigned int dwFlag, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->secondaryFlags |= dwFlag;
    else
        pUnit->secondaryFlags &= ~dwFlag;
}

__forceinline void STATLIST_ToggleState(D2UnitStrc* pUnit, int nState, int bSet)
{
    if (!pUnit)
        return;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return;
    if (!(pStats->flags & 0x80000000))
        return;
    if (nState < 0 || nState >= 0x1FF)
        return;
    const unsigned int nOld = pStats->aBits[nState >> 5] & g_aMasks[nState & 31];
    if (bSet)
        pStats->aBits[nState >> 5] |= g_aMasks[nState & 31];
    else
        pStats->aBits[nState >> 5] &= ~g_aMasks[nState & 31];
    const unsigned int nNew = pStats->aBits[nState >> 5] & g_aMasks[nState & 31];
    if (nOld == nNew)
        return;
    const unsigned char nVersion = UNITS_GetVersion(pUnit);
    unsigned int* pChanged = &pStats->aBits[(DATATBLS_GetNumStates(nVersion) + 31) / 32];
    pChanged[nState >> 5] |= g_aMasks[nState & 31];
    Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
    if (!pRecord)
        return;
    if (bSet && (pRecord->nFlags[2] & g_aMasks[1]))
        UNITS_SetSecondaryFlag(pUnit, 8, 1);
}

__forceinline void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet)
{
    if (nState < 0 || nState >= DATATBLS_GetNumStates(UNITS_GetVersion(pUnit)))
        return;
    STATLIST_ToggleState(pUnit, nState, bSet);
    sub_0000000140262540(pUnit);
}
inline void MONSTERS_SetMonsterFlag(D2UnitStrc* pUnit, unsigned short nFlag, int bSet)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return;
    if (bSet)
        pData->wMonsterFlags |= nFlag;
    else
        pData->wMonsterFlags &= ~nFlag;
}

struct D2ActiveRoomStrc;
struct D2RoomCoordListStrc;
inline unsigned char* MONSTERS_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return nullptr;
    return pData->nUMods;
}

inline int UMODS_GetFree(unsigned char* pUMods)
{
    for (int i = 0; i < 9; ++i)
    {
        if (!*pUMods)
            return i;
        ++pUMods;
    }
    return 9;
}


void D2GAME_SetSkills(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bRemove);   // 0x0000000140369A60
void D2GAME_AssignSkill(D2UnitStrc* pUnit, int bLeftSkill, int nSkillId, unsigned int nOwnerId);   // 0x0000000140368060
StatList* FOG_AllocPool(unsigned int nFlags, unsigned int nExpiry, int nUnitType, unsigned int nUnitId);   // 0x000000014020D7D0
// iblis: differs called with the whole unit structure and its stat list here
void Merge(D2UnitStrc* pUnit, StatList* pList, int nReset);   // 0x000000014020DFF0
// iblis: differs called with the whole unit structure and its stat list here
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0

struct D2BonusSkillStrc
{
    int nMinLevel;                          // 0x00
    int nWeight;                            // 0x04
    int nBase;                              // 0x08
    int nPerLevel;                          // 0x0C
    int nDivisor;                           // 0x10
    int nSkillId;                           // 0x14
};

// 0x00000001415743E0
__declspec(selectany) extern const D2BonusSkillStrc g_00000001415743E0[7] = {
    { 0, 1, 0, 1, 6, 98 },
    { 0, 1, 0, 1, 6, 368 },
    { 0, 1, 0, 1, 5, 108 },
    { 0, 1, 0, 1, 7, 365 },
    { 0, 1, 0, 1, 8, 123 },
    { 0, 1, 0, 1, 8, 122 },
    { 20, 1, 0, 1, 8, 369 },
};
// 0x00000001415744A0
__declspec(selectany) extern const D2BonusSkillStrc g_00000001415744A0[4] = {
    { 0, 1, 0, 1, 6, 113 },
    { 0, 1, 0, 1, 6, 115 },
    { 0, 1, 0, 1, 10, 428 },
    { 0, 0, 0, 0, 0, -1 },
};

inline void SEED_Init(D2SeedStrc* pSeed)
{
    pSeed->nLowSeed = 0;
    pSeed->nHighSeed = 666;
}
inline void SEED_InitLowSeed(D2SeedStrc* pSeed, int nLowSeed)
{
    pSeed->nLowSeed = nLowSeed;
    pSeed->nHighSeed = 666;
}

template<unsigned long long N>
inline int MONSTERUNIQUE_PickSkill(int nLevel, D2SeedStrc* pSeed, const D2BonusSkillStrc (&aSkills)[N])
{
    int nTotal = 0;
    for (unsigned long long i = 0; i < N; ++i)
    {
        const D2BonusSkillStrc& tSkill = aSkills[i];
        if (tSkill.nMinLevel <= nLevel && tSkill.nWeight > 0)
            nTotal += tSkill.nWeight;
    }
    if (nTotal <= 0)
        return -1;
    unsigned int nRoll = SEED_RollLimited(pSeed, nTotal);
    for (unsigned long long i = 0; i < N; ++i)
    {
        const D2BonusSkillStrc& tSkill = aSkills[i];
        if (tSkill.nMinLevel > nLevel || tSkill.nWeight <= 0)
            continue;
        if ((int)nRoll < tSkill.nWeight)
            return (int)i;
        nRoll -= tSkill.nWeight;
    }
    return -1;
}

inline int MONSTERUNIQUE_GetSkillLevel(int nLevel, const D2BonusSkillStrc& tSkill)
{
    return (tSkill.nBase + nLevel) * tSkill.nPerLevel / tSkill.nDivisor;
}

inline const int& Clamp(const int& n, const int& nMin, const int& nMax)
{
    return n < nMin ? nMin : n > nMax ? nMax : n;
}

inline unsigned short MONSTERS_GetNameSeed(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return 0;
    return pData->nNameSeed;
}

inline short MONSTERS_GetBossId(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return -1;
    return pData->nBossId;
}

// Gives a unique monster an aura or another skill of its own, picked by its name's seed, and a herald one more.
// 0x00000001403D9360
void sub_00000001403D9360(D2UnitStrc* pUnit, int nUMod, int bUnique)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 1)
        return;
    if (!bUnique)
        return;
    if ((short)UNITS_GetClassId(pUnit) == 0x2C0)
    {
        D2GAME_SetSkills(pUnit, 123, 20, 1);
        D2GAME_AssignSkill(pUnit, 0, 123, 0xFFFFFFFF);
        return;
    }
    int nLevel = STATLIST_GetUnitStat(pUnit, 12, 0);
    if (nLevel <= 0)
        nLevel = 1;
    const unsigned short nNameSeed = MONSTERS_GetNameSeed(pUnit);
    int nPick = -1;
    if (MONSTERS_GetBossId(pUnit) == 0x25)
    {
        nPick = 5;
    }
    else
    {
        D2SeedStrc tSeed;
        SEED_Init(&tSeed);
        SEED_InitLowSeed(&tSeed, nNameSeed);
        nPick = MONSTERUNIQUE_PickSkill(nLevel, &tSeed, g_00000001415743E0);
    }
    if (nPick >= 0)
    {
        const D2BonusSkillStrc tSkill = g_00000001415743E0[nPick];
        int nSkillLevel = MONSTERUNIQUE_GetSkillLevel(nLevel, tSkill);
        nSkillLevel = Clamp(nSkillLevel, 1, 99);
        D2GAME_SetSkills(pUnit, tSkill.nSkillId, nSkillLevel, 1);
        D2GAME_AssignSkill(pUnit, 0, tSkill.nSkillId, 0xFFFFFFFF);
    }
    if (MONSTERS_CheckTypeFlag(pUnit, 0x200))
    {
        D2SeedStrc tSeed;
        SEED_Init(&tSeed);
        SEED_InitLowSeed(&tSeed, nNameSeed);
        const int nHeraldPick = MONSTERUNIQUE_PickSkill(nLevel, &tSeed, g_00000001415744A0);
        if (nHeraldPick >= 0)
        {
            const D2BonusSkillStrc tSkill = g_00000001415744A0[nHeraldPick];
            int nSkillLevel = MONSTERUNIQUE_GetSkillLevel(nLevel, tSkill);
            nSkillLevel = Clamp(nSkillLevel, 1, 99);
            StatList* pList = STATLIST_GetUnitList(pUnit, 0x10000);
            if (!pList)
            {
                const int nUnitId = UNITS_GetUnitId(pUnit);
                const int nUnitType = UNITS_GetUnitType(pUnit);
                pList = FOG_AllocPool(0, 0, nUnitType, nUnitId);
                if (pList)
                    Merge(pUnit, pList, 1);
            }
            if (pList)
                STATLIST_SetStatValue(UNITS_GetVersion(pUnit), pList, 0x97, nSkillLevel, (unsigned short)tSkill.nSkillId);
        }
    }
}
