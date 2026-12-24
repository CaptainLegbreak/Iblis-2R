#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;                // 0x2D0
    char unk0x2D4[0xFC4];
    int nItemStatCostTxtRecordCount;          // 0x1298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

struct D2AuraPositionStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
};
struct D2AuraCallbackStrc;
typedef int (*AuraCallback)(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);
void SKILLS_IterateAuraTargets(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AuraPositionStrc tPosition, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags, const char* pUnused9, int nUnused10);   // 0x00000001403612D0

inline void SKILLS_FindTargetsAtUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nRange, unsigned int dwFilter, AuraCallback pfCallback, void* pArgs, int nFlags)
{
    if (!pUnit)
        return;
    D2AuraPositionStrc tPosition;
    tPosition.pRoom = UNITS_GetRoom(pUnit);
    tPosition.nX = 0;
    tPosition.nY = 0;
    // the callee never reads its last two arguments and the image stores neither: what was passed isn't known
    SKILLS_IterateAuraTargets(pGame, pUnit, tPosition, nRange, dwFilter, pfCallback, pArgs, nFlags, nullptr, 0);
}

struct StatList;
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (pRecord) { 
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord); } return 0;
}

struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

struct Game;
struct Skill;
struct Record_140180910
{
    char unk0x00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

__forceinline unsigned int* STATLIST_GetStateBits(D2StatListStrc* pStatList)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30);
}

// The body of 0x00000001402554A0 for a state that is turned on.
__forceinline void STATES_ToggleStateOn(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(UNITS_GetItemsTxtVersion(pUnit))->nStatesTxtRecordCount)
        return;
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
    {
        const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
        const unsigned int nMask = 1u << (nState & 31);
        const unsigned int nOld = STATLIST_GetStateBits(pStatList)[nIndex];
        STATLIST_GetStateBits(pStatList)[nIndex] = nMask | nOld;
        if (!(nOld & nMask))
        {
            const unsigned char nVersion = pUnit->nItemsTxtVersion;
            const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount + 31) / 32;
            STATLIST_GetStateBits(pStatList)[nOffset + nIndex] |= nMask;
            Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
            if (pRecord && (pRecord->nStateFlags & 2))
                pUnit->secondaryFlags |= 8;
        }
    }
    sub_0000000140262540(pUnit);
}

struct Record_1401B7560
{
    char unk0x00[0x70];
    unsigned int dwAuraFilter;              // 0x70
    short nAuraStats[6];                    // 0x74
    char unk0x80[0x4];
    int auraRange;                          // 0x84
    int nAuraStatCalcs[6];                  // 0x88
    short nState;                           // 0xA0
    short nAuraState;                       // 0xA2
    char unk0xA4[0x10];
    short nExtraState;                      // 0xB4
    char unk0xB6[0x4];
    short nPassiveStat[14];                 // 0xBA
    char unk0xD6[0x2];
    int nStatCalcs[14];                     // 0xD8
    char unk0x110[0x70];
    int nDelayCalc;                         // 0x180
    char unk0x184[0xA4];
    unsigned char nManaShift;               // 0x228
    char unk0x229;
    short nMana;                            // 0x22A
    short nManaPerLevel;                    // 0x22C
};
// What the state callback gets: fourteen stats with their values.
struct D2StateStatsStrc
{
    int aStat[14];                          // 0x00
    int aValue[14];                         // 0x38
    int aExtra[7];                          // 0x70: how often it was applied, the last list that it made, a second state
};
struct D2StateArgsStrc
{
    int nState = 0;                         // 0x00
    int nSkillId;                           // 0x04
    int nSkillLevel;                        // 0x08
    int nOwnerGUID;                         // 0x0C
    int nLength;                            // 0x10
    D2StateStatsStrc tStats = {};           // 0x14
};
struct D2AuraCallbackStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    int nReserved;                          // 0x10
    void* pArgs;                            // 0x18
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
int sub_0000000140432A30(D2AuraCallbackStrc* pAuraCallback, D2UnitStrc* pUnit);   // 0x0000000140432A30
bool sub_0000000140361200(Game* pGame, Object_1401B5340* pUnit, Skill* pSkillsTxt, int nSkillId, int nSkillLevel);   // 0x0000000140361200
struct Arg2_140362AE0;
int sub_0000000140362B90(Arg2_140362AE0* pUnit, int nValue);   // 0x0000000140362B90
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0

inline int UNITS_GetOwnerGUID(const D2UnitStrc* pUnit)
{
    int nOwnerGUID = -1;
    if (pUnit)
        nOwnerGUID = pUnit->dwOwnerGUID;
    return nOwnerGUID;
}

inline int SKILLS_GetManaCost(unsigned char nVersion, int nSkillId, int nSkillLevel)
{
    const Record_1401B7560* pSkillsTxt = sub_0000000140067390(nVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    return (pSkillsTxt->nMana + pSkillsTxt->nManaPerLevel * (nSkillLevel - 1)) << pSkillsTxt->nManaShift;
}

inline void SKILLS_ApplyAuraState(D2GameStrc* pGame, D2UnitStrc* pUnit, D2StateArgsStrc* pArgs)
{
    D2AuraCallbackStrc tCallback;
    tCallback.pGame = pGame;
    tCallback.pArgs = pArgs;
    tCallback.pOwner = pUnit;
    tCallback.nReserved = 0;
    sub_0000000140432A30(&tCallback, pUnit);
}

inline int D2_Max(int a, int b)
{
    return a > b ? a : b;
}

int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E3E0

inline StatList* SKILLS_GetArgsStatList(const D2StateArgsStrc& tArgs)
{
    return *reinterpret_cast<StatList* const*>(&tArgs.tStats.aExtra[1]);
}

inline void STATLIST_SetStat(D2GameStrc* pGame, StatList* pStatList, int nStat, int nValue)
{
    if (nStat < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount && pStatList)
        STATLIST_SetStatValue(pGame->nItemsTxtVersion, pStatList, nStat, nValue, 0);
}

// Gives the unit the skill's own state and the units around it the aura state, and takes the mana for it when it reached something.
// 0x00000001404331A0
int sub_00000001404331A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    const int nManaCost = SKILLS_GetManaCost(pGame->nItemsTxtVersion, nSkillId, nSkillLevel);
    const int nMana = STATLIST_UnitGetStatValue(pUnit, 8, 0);
    D2StateArgsStrc tArgs;
    tArgs.nSkillId = nSkillId;
    tArgs.nSkillLevel = nSkillLevel;
    tArgs.nOwnerGUID = UNITS_GetOwnerGUID(pUnit);
    const int nDelay = D2_Max(SKILLS_Calc(pGame, pUnit, pSkillsTxt->nDelayCalc, nSkillId, nSkillLevel), 5);
    const int nFrame = pGame->dwGameFrame + nDelay - 1;
    tArgs.nLength = nFrame - nFrame % nDelay - pGame->dwGameFrame + 2;
    if (pSkillsTxt->nExtraState > 0)
        tArgs.tStats.aExtra[3] = pSkillsTxt->nExtraState;
    if (!(pUnit && pUnit->dwUnitType == 0 && nMana < nManaCost))
    {
        for (int i = 0; i < 6; ++i)
        {
            const int nStat = pSkillsTxt->nAuraStats[i];
            if (nStat < 0)
                break;
            tArgs.tStats.aStat[i] = nStat;
            tArgs.tStats.aValue[i] = SKILLS_Calc(pGame, pUnit, pSkillsTxt->nAuraStatCalcs[i], nSkillId, nSkillLevel);
        }
    }
    if (pSkillsTxt->nState > 0 && pSkillsTxt->nState < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
    {
        tArgs.nState = pSkillsTxt->nState;
        SKILLS_ApplyAuraState(pGame, pUnit, &tArgs);
        if (SKILLS_GetArgsStatList(tArgs) && nMana > nManaCost && pSkillsTxt->nExtraState <= 0)
        {
            for (int i = 0; i < 14; ++i)
            {
                const int nStat = pSkillsTxt->nPassiveStat[i];
                const int nValue = SKILLS_Calc(pGame, pUnit, pSkillsTxt->nStatCalcs[i], nSkillId, nSkillLevel);
                if (nValue && nStat > 0)
                    STATLIST_SetStat(pGame, SKILLS_GetArgsStatList(tArgs), nStat, nValue);
            }
        }
    }
    if (pSkillsTxt->nAuraState >= 0 && pSkillsTxt->nAuraState < DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
    {
        tArgs.nState = pSkillsTxt->nAuraState;
        const int nRange = SKILLS_Calc(pGame, pUnit, pSkillsTxt->auraRange, nSkillId, nSkillLevel);
        if (!sub_0000000140361200(reinterpret_cast<Game*>(pGame), reinterpret_cast<Object_1401B5340*>(pUnit), reinterpret_cast<Skill*>(pSkillsTxt), nSkillId, nSkillLevel))
            SKILLS_FindTargetsAtUnit(pGame, pUnit, nRange, pSkillsTxt->dwAuraFilter, sub_0000000140432A30, &tArgs, 1);
        if (nManaCost > 0 && pUnit && pUnit->dwUnitType == 0)
        {
            if (tArgs.tStats.aExtra[0] > 0)
            {
                STATES_ToggleStateOn(pUnit, 85);
                sub_0000000140362B90(reinterpret_cast<Arg2_140362AE0*>(pUnit), nManaCost);
            }
            else
            {
                sub_00000001402554A0(pUnit, 85, 0);
            }
        }
    }
    return 1;
}
