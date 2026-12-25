#include "D2Assert.h"

struct D2UnitStrc;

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
    int nSkillUseCounter;                   // 0x16C
    unsigned int dwGameFrame;               // 0x170
    char p174[0x17500];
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
    char p000[0x1A];
    unsigned short nTypeFlags;              // 0x01A
    char p01C[0x14];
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
    unsigned int aBits[16];                 // 0xAF0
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
    char p090[0x88];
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
    char p3E0[0xD40];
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

inline int DATATBLS_GetNumStates(unsigned char nVersion)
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
    if (!pUnit || pUnit->dwUnitType != 1)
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

inline unsigned int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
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
    unsigned int nCastId = pGame->nSkillUseCounter + 1;
    if (nCastId == 0x7FFFFFFF)
        nCastId = 1;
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
    return (pData->nTypeFlags & nFlag) ? true : false;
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

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGFXArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    char p44[0x18];
    int nRange;                             // 0x5C
    char p60[0x8];
    int castId;                             // 0x68
    char p6C[0x2C];
};
static_assert(sizeof(D2MissileStrc) == 0x98, "");

bool sub_0000000140239DF0(D2UnitStrc* pUnit);   // 0x0000000140239DF0
void sub_0000000140448CB0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg3, int nArg4, int nArg5, int nArg6);   // 0x0000000140448CB0
void sub_0000000140384520(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140384520
D2UnitStrc* Create(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x00000001403AEEA0
D2UnitStrc* sub_0000000140363CE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel, int nArg5, int nMissile, int nX, int nY);   // 0x0000000140363CE0
// iblis: differs its own unit names its parameters after another structure; the shape is the same
D2UnitStrc* D2GAME_DropItemAtUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pDrop, int nPrefix, int bInitSeed);   // 0x00000001402E3B40
// iblis: differs it returns the item, and the null and the -1 travel as they do in its callers
void D2GAME_RechargeItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x00000001402D4A10
int MISSILE_EvaluateMissileFormula(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x000000014028D750

inline Record_1400C5F30* DATATBLS_GetMissilesTxtRecord(unsigned char nVersion, int nId)
{
    if (nId < 0)
        return nullptr;
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if ((unsigned long long)nId >= pDataTables->nMissileRecords)
        return nullptr;
    return &pDataTables->pMissileRecords[nId];
}

inline void UNITS_SetItemCode(D2UnitStrc* pUnit, unsigned int dwCode)
{
    pUnit->dwDropItemCode = dwCode;
}

inline void QUESTFX_Andariel(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140448CB0(pGame, pUnit, 0x23, 1, 0x33, 0);
}

inline void QUESTFX_Radament(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140448CB0(pGame, pUnit, 0x23, 0x19, 0x7D, 1);
}

inline void QUESTFX_Summoner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    Record_1400C5F30* pRecord = DATATBLS_GetMissilesTxtRecord(pGame->nItemsTxtVersion, 0x15B);
    const int nRange = MISSILE_EvaluateMissileFormula(pGame->nItemsTxtVersion, nullptr, nullptr, pRecord->dwRangeCalc, 0x15B, 1);
    sub_0000000140448CB0(pGame, pUnit, 0x23, 0x28, nRange - 0x64 < 0x64 ? 0x64 : nRange - 0x64, 0);
    const int nCastId = GAME_NewCastId(pGame);
    const int nY = UNITS_GetY(pUnit);
    const int nX = UNITS_GetX(pUnit);
    sub_0000000140363CE0(pGame, pUnit, 0, 1, nCastId, 0x15B, nX, nY);
}

inline void QUESTFX_Mephisto(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2MissileStrc tParams = {};
    tParams.dwFlags = 0x8000;
    tParams.nMissile = 0x12B;
    tParams.pOwner = pUnit;
    tParams.pOrigin = pUnit;
    tParams.nSkillLevel = 1;
    tParams.castId = -1;
    tParams.nRange = 0x64;
    Create(pGame, &tParams);
}

inline void QUESTFX_Izual(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140448CB0(pGame, pUnit, 0x69, 1, 2, 0);
}

inline void QUESTFX_Ancient(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
}

inline void QUESTFX_Nihlathak(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140448CB0(pGame, pUnit, 0x23, 0x19, 0x7D, 0);
}

inline void QUESTFX_PandemoniumFinale(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const short nClassId = UNITS_GetClassId(pUnit);
    switch (nClassId)
    {
    case 0x2C5:
        pGame->bUberMephistoDead = 1;
        break;
    case 0x2C1:
        pGame->bUberDiabloDead = 1;
        break;
    case 0x2C0:
        pGame->bUberBaalDead = 1;
        break;
    default:
        D2_ASSERT(!"QuestPandemoniumFinale, hUnit not an Uber Boss");
        break;
    }
    if (pGame->bUberBaalDead && pGame->bUberDiabloDead && pGame->bUberMephistoDead)
    {
        int nItemLevel;
        UNITS_SetItemCode(pUnit, 0x20326D63);
        D2UnitStrc* pItem = D2GAME_DropItemAtUnit(pGame, pUnit, 7, &nItemLevel, nullptr, -1, 0);
        D2GAME_RechargeItem(pGame, nullptr, pItem);
        UNITS_SetItemCode(pUnit, 0x20647473);
        const int nPlayers = pGame->nClients;
        for (int i = 0; i < nPlayers; ++i)
            D2GAME_DropItemAtUnit(pGame, pUnit, 2, &nItemLevel, nullptr, -1, 0);
    }
}

// What happens when one of the great bosses falls.
// 0x00000001403DCFE0
void sub_00000001403DCFE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused, int nUnused2)
{
    if (sub_0000000140239DF0(pUnit))
        return;
    switch (static_cast<unsigned int>(UNITS_GetClassId(pUnit)))
    {
    case 0x9C:
        if (UNITS_GetAnimMode(pUnit) == 0)
            QUESTFX_Andariel(pGame, pUnit);
        break;
    case 0x10B:
        if (UNITS_GetAnimMode(pUnit) == 0)
            QUESTFX_Radament(pGame, pUnit);
        break;
    case 0xE5:
        if (UNITS_GetAnimMode(pUnit) == 0)
            QUESTFX_Summoner(pGame, pUnit);
        break;
    case 0xF2:
        if (UNITS_GetAnimMode(pUnit) == 0)
            QUESTFX_Mephisto(pGame, pUnit);
        break;
    case 0x100:
        if (UNITS_GetAnimMode(pUnit) == 0)
            QUESTFX_Izual(pGame, pUnit);
        break;
    case 0x21C:
    case 0x21D:
    case 0x21E:
        if (UNITS_GetAnimMode(pUnit) == 0)
            QUESTFX_Ancient(pGame, pUnit);
        break;
    case 0x1DF:
        if (UNITS_GetAnimMode(pUnit) == 0)
            QUESTFX_Nihlathak(pGame, pUnit);
        break;
    case 0x2C0:
    case 0x2C1:
    case 0x2C5:
        if (UNITS_GetAnimMode(pUnit) == 0)
            QUESTFX_PandemoniumFinale(pGame, pUnit);
        break;
    case 0x2E9:
    case 0x2EA:
    case 0x2EB:
        if (UNITS_GetAnimMode(pUnit) == 0)
            sub_0000000140384520(pGame, pUnit);
        break;
    }
}
