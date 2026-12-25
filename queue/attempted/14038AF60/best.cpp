// 0x000000014038AF60: puts a unit in its neutral mode and, unless an AI event is already waiting, sets the next one.

#include "D2Assert.h"

struct D2SkillsTxt
{
    char unk0x00[0x24];
    unsigned char nFlags;                   // 0x24
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
};
struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    int frame;                              // 0x04
    char unk0x08[0x38 - 0x08];
    UnitEvent* next;                        // 0x38
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C
    char unk0x20[0xAF0 - 0x20];
    unsigned int aStates[6];                // 0xAF0
};
struct D2MonStatsTxt
{
    char unk0x00[0x8A];
    unsigned char nAiDelay[3];              // 0x8A
};
struct D2MonsterDataStrc
{
    D2MonStatsTxt* pMonstatsTxt;            // 0x00
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x018[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x148 - 0x108];
    UnitEvent* events;                      // 0x148
    char unk0x150[0x1BD - 0x150];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char unk0x000[0x170];
    int dwGameFrame;                        // 0x170
};
struct D2ModeChangeStrc
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
};

void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, unsigned int nExpireFrame, int nCustomId, int nCustomParam, int nFlags);   // 0x00000001402EC310
void sub_000000014034D920(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014034D920

struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStates;                            // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};
struct Block_140377340
{
    Style_140377340 tStyle;                 // 0x00
    int aRest[11];
};
struct OwnStyleData_140377340
{
    char unk0x00[0x70];
    unsigned char nFlags;                   // 0x70
    char unk0x71[7];
    Block_140377340 tBlock;                 // 0x78
};
struct GameStyle_140377340
{
    char unk0x000[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};
// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->dwUnitType == 1)
    {
        OwnStyleData_140377340* pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

__forceinline bool HasStatsType(unsigned int n) { switch (n) { case 0: case 1: case 3: return true; } return false; }
inline bool UNITS_HasStats(D2UnitStrc* pUnit) { switch (pUnit->dwUnitType) { case 0: case 1: case 3: return true; default: return false; } }
__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->tableIndex)->nStates)
        return 0;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats || pStats->nFlags >= 0)
        return 0;
    return (pStats->aStates[nState >> 5] & (1 << (nState & 31))) != 0;
}

inline int UNITS_IsPlayerInTown(D2UnitStrc* pUnit)
{
    if (pUnit)
    if (pUnit->dwUnitType == 0)
    switch (pUnit->dwAnimMode)
    {
    case 4:
    case 9:
    case 19:
        return 1;
    case 13:
    {
        D2SkillListStrc* pSkills = pUnit->pSkills; if (!pSkills) return 0; D2SkillStrc* pSkill = pSkills->pUsedSkill; if (!pSkill) return 0; D2SkillsTxt* pTxt = pSkill->pSkillsTxt; if (!pTxt) return 0; return (pTxt->nFlags & 0x10) != 0;
    }
    }
    return 0;
}

__forceinline void SetMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode)
{
    sub_000000014034D920(pGame, pUnit);
    if (UNITS_IsPlayerInTown(pUnit))
        STATLIST_SetUnitStat(pUnit, 183, pGame->dwGameFrame, 0);
    UNITS_ChangeAnimMode(pUnit, nMode);
}

__forceinline int EVENT_GetNextFrame(D2UnitStrc* pUnit, int nEventType)
{
    if (!pUnit)
        return 0;
    int nEarliest = 0;
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->events; pEvent; pEvent = pNext)
    {
        pNext = pEvent->next;
        if (pEvent->type == nEventType && pEvent->frame > 0 && (pEvent->frame < nEarliest || !nEarliest))
            nEarliest = pEvent->frame;
    }
    return nEarliest;
}

__forceinline D2MonStatsTxt* GetMonStatsTxt(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* pData = pUnit->pMonsterData;
    return pData ? pData->pMonstatsTxt : nullptr;
}

__forceinline unsigned char GetAiDelay(D2MonStatsTxt* pRecord, const Style_140377340& tStyle)
{
    if (!tStyle.nThird && !tStyle.nValue)
        return pRecord->nAiDelay[0];
    return pRecord->nAiDelay[tStyle.nFirst];
}

__forceinline int GetNextDelay(D2UnitStrc* pUnit, const Style_140377340& tStyle)
{
    if (STATES_CheckState(pUnit, 21))
        return 45;
    D2MonStatsTxt* pRecord = GetMonStatsTxt(pUnit);
    if (!pRecord)
        return 0;
    const int nDelay = GetAiDelay(pRecord, tStyle);
    return nDelay ? nDelay : 15;
}

// 0x000000014038AF60
int MONSTERMODE_StartNeutral(D2GameStrc* pGame, D2ModeChangeStrc* pModeChange)
{
    D2UnitStrc* pUnit = pModeChange->pUnit;
    const Style_140377340 tStyle = GetStyle(pGame, pUnit);
    if (!pUnit)
    {
        sub_000000014034D920(pGame, pUnit);
        UNITS_ChangeAnimMode(pUnit, 1);
    }
    else
    {
        SetMode(pGame, pUnit, 1);
    }
    const int nEarliest = EVENT_GetNextFrame(pUnit, 2);
    if (nEarliest <= pGame->dwGameFrame)
    {
        if (STATES_CheckState(pUnit, 21))
            EVENT_SetEvent(pGame, pUnit, 2, pGame->dwGameFrame + 45, 0, 0, 0);
        else if (D2MonStatsTxt* pMonStatsTxtRecord = GetMonStatsTxt(pUnit))
        {
            const int nDelay = GetAiDelay(pMonStatsTxtRecord, tStyle);
            EVENT_SetEvent(pGame, pUnit, 2, pGame->dwGameFrame + (nDelay ? nDelay : 15), 0, 0, 0);
        }
    }
    return 1;
}
