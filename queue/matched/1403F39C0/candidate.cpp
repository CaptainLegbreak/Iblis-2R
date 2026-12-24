#include "D2Assert.h"

struct Unit_1403F2DC0;
struct D2UnitStrc;
struct D2QuestDataStrc;
struct Inventory;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;
struct UnitHolder;
struct D2StaticPathStrc;
struct StatRecord;
struct D2TextHeaderStrc;
struct D2ClientStrc;
struct StatList;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
};
struct D2GameStrc
{
    char p000[0x104];
    char p105[0x1];
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestData[3];         // 0x040
    char p058[0x98];
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x70];
    StatList* stats;                        // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x38];
    int dwDropItemCode;                     // 0x118
    char p11C[0x8];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x95];
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
};
struct D2Act3Quest5Strc
{
    int nLastKilledMonsterGUID;             // 0x000
    char p004[0x8];
    bool bOrbSmashed;                       // 0x00C
    bool bFlailDropped;                     // 0x00D
    bool bCubeDropped;                      // 0x00E
    char p00F[0xD];
    int nFlailsDropped;                     // 0x01C
    char p020[0x7];
    char p028[0xC];
    int nMonstersLeftToKill;                // 0x034
    char p038[0x4];
    int nFlailsMissing;                     // 0x03C
    int nHoradricCubesMissing;              // 0x040
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char nState;               // 0x013
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                 // 0x310
};
using UnitCallback = int (*)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

void QUESTS_StateDebug(D2GameStrc* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    D2GameStrc* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void QUESTS_StateDebug_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
void sub_000000014031C510(D2QuestDataStrc* pQuestData, int nState, void* pArg, UnitCallback pfnCallback, char nIterate);   // 0x000000014031C510
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x000000014032D5F0

int sub_00000001403F2F40(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403F2F40
int sub_00000001403F2290(D2GameStrc* pGame,D2UnitStrc* pUnit);   // 0x00000001403F2290
int ACT3Q5_UnitIterate_UpdateQuestStateAfterMonsterKill(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403F20F0
int sub_00000001403F2DC0(D2GameStrc* pGame,Unit_1403F2DC0*);   // 0x00000001403F2DC0
int sub_00000001403F2E50(D2GameStrc* pGame,D2UnitStrc* pUnit);   // 0x00000001403F2E50
int sub_00000001403F2EB0(D2GameStrc* pGame,D2UnitStrc* pUnit);   // 0x00000001403F2EB0
struct D2Act3Quest2Strc
{
    char p000[0x1C];
    int nFlailsDropped;                     // 0x01C
    char p020[0x7];
    bool bFlailDropped;                     // 0x027
};
inline D2Act3Quest5Strc* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act3Quest5Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline D2Act3Quest2Strc* GetDataEx16(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<D2Act3Quest2Strc*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}
D2UnitStrc* DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pDrop, int nPrefix, int bInitSeed);   // 0x00000001402E3B40
// iblis: differs the third argument is an item quality (7 and 2 here) and the result is the item, which this caller tests; the other units pass it a unit pointer type and drop the result

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    QUESTRECORD_SetQuestState(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    D2QuestInfoStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(nQuestId >= 0);
    if (!pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuestId)
            return pQuestData;
    }
    return nullptr;
}

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline void UNITS_SetDropItemCode(D2UnitStrc* pUnit, int dwCode)
{
    D2_ASSERT(pUnit);
    pUnit->dwDropItemCode = dwCode;
}

inline void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, int nLength)
{
    
        QUESTS_StateDebug(pGame, szMessage);
}

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, unsigned char nState, void* pArg, UnitCallback pfnCallback, bool bIterate)
{
    pQuestData->nState = nState;
    if (bIterate)
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pArg, pfnCallback);
}

// ACT3Q5_Callback08_MonsterKilled (1.14d, body from Iblis-Codex): counts the council's deaths and drops the flail and the cube.
// 0x00000001403F39C0
void sub_00000001403F39C0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act3Quest5Strc* pQuestDataEx = GetDataEx(pQuestData);
    QUESTS_DebugOutput(pQuestData->pGame, "killed boss for quest", 21);
    if (UNITS_GetClassId(pQuestArg->pTarget) == 366)
    {
        pQuestArg->pTarget->dwFlagEx |= 0x20000;
        return;
    }
    if (!pQuestDataEx->bFlailDropped || !pQuestDataEx->bCubeDropped)
    {
        pQuestDataEx->nFlailsMissing = 0;
        pQuestDataEx->nHoradricCubesMissing = 0;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403F2F40);
    }
    if (!pQuestDataEx->bFlailDropped)
    {
        UNITS_SetDropItemCode(pQuestArg->pTarget, 0x20316671);
        int nFlailsDropped = 0;
        for (int i = 0; i < pQuestDataEx->nFlailsMissing; ++i)
        {
            int nItemLevel;
            // the fifth and sixth arguments are never read and the link removed them, so their values here are not known
            if (DropItem(pQuestData->pGame, pQuestArg->pTarget, 7, &nItemLevel, nullptr, 0, 0))
                ++nFlailsDropped;
        }
        if (nFlailsDropped)
        {
            pQuestDataEx->bFlailDropped = true;
            D2QuestDataStrc* pQuestData16 = QUESTS_GetQuestData(pQuestData->pGame, 16);
            if (pQuestData16)
            {
                D2Act3Quest2Strc* pQuestDataEx16 = GetDataEx16(pQuestData16);
                pQuestDataEx16->nFlailsDropped += nFlailsDropped;
                pQuestDataEx16->bFlailDropped = true;
            }
        }
    }
    else if (!pQuestDataEx->bCubeDropped)
    {
        pQuestDataEx->bCubeDropped = true;
        UNITS_SetDropItemCode(pQuestArg->pTarget, 0x20786F62);
        for (int i = 0; i < pQuestDataEx->nHoradricCubesMissing; ++i)
        {
            int nItemLevel;
            // the fifth and sixth arguments are never read and the link removed them, so their values here are not known
            DropItem(pQuestData->pGame, pQuestArg->pTarget, 2, &nItemLevel, nullptr, 0, 0);
        }
    }
    if (!pQuestData->bNotIntro || pQuestDataEx->nMonstersLeftToKill <= 0)
        return;
    --pQuestDataEx->nMonstersLeftToKill;
    if (pQuestDataEx->nMonstersLeftToKill)
        return;
    pQuestDataEx->nLastKilledMonsterGUID = UNITS_GetUnitId(pQuestArg->pTarget);
    pQuestData->nStatusFlags = 0;
    if (pQuestDataEx->bOrbSmashed)
    {
        QUESTS_StateDebug_Inline(pQuestData, 7);
        sub_000000014031C510(pQuestData, 13, nullptr, reinterpret_cast<UnitCallback>(sub_00000001403F2290), 1);
    }
    else
    {
        QUESTS_StateDebug_Inline(pQuestData, 6);
        QUESTS_UnitIterate(pQuestData, 4, nullptr, reinterpret_cast<UnitCallback>(sub_00000001403F2290), true);
    }
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT3Q5_UnitIterate_UpdateQuestStateAfterMonsterKill);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, reinterpret_cast<UnitCallback>(sub_00000001403F2DC0));
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, reinterpret_cast<UnitCallback>(sub_00000001403F2E50));
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, reinterpret_cast<UnitCallback>(sub_00000001403F2EB0));
    QUESTS_SetGlobalState(pQuestData->pGame, 21, 13);
}
