// ACT1Q6_Callback03_ChangedLevel (a1q6.cpp). Shape from Iblis-Codex's 1.14d body (0x00596010, credit Codex). In D2R
// QUESTS_UnitIterate, QUESTS_DebugOutput and the QUESTRECORD bit helpers are inlined across files (LTCG), so they are
// defined inline here; the bit masks are Fog's table.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    uint8_t bNotIntro;                      // 0x11
    char unk0x12[0x13 - 0x12];
    uint8_t nState;                     // 0x13
    uint8_t nInitNo;                         // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x2F0 - 0x1D];
    int nQuest;                            // 0x2F0
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    int nOldLevel;                          // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nNewLevel;                          // 0x30
};

typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

struct Quest;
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
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pUnit, int(*pfCallback)(D2GameStrc*,D2UnitStrc*,void*));   // 0x000000014032D5F0

struct Quest;
struct Event;
void sub_000000014031FB10(Quest* pQuestData, Event* pQuestArg);   // 0x000000014031FB10
struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pGame, Unit_1402C4E80* pPlayer);   // 0x00000001402C4E80
int sub_00000001403D21B0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403D21B0
int sub_00000001403D22A0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403D22A0

const uint32_t gdwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};

__forceinline int BITMANIP_GetBitState(unsigned char* p, long long n) { return p[n >> 3] & gdwBitMasks[(int)n & 7]; }
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState) { D2_ASSERT(pQuestFlags); int nBase = 16 * nQuest; return BITMANIP_GetBitState(pQuestFlags->pBuffer, (long long)nBase + nState) != 0; }

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, uint8_t nState, SUNIT_IterateCallback pfCallback, bool bIterate)
{
    pQuestData->nStatusFlags = 0;
    pQuestData->nState = nState;
    if (bIterate)
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, pfCallback);
}

// 0x00000001403D28E0
void ACT1Q6_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const int nNewLevel = pQuestArg->nNewLevel;
    if ((unsigned int)(nNewLevel - 34) <= 3 && pQuestData->bNotIntro)
    {
        bool bChanged = false;
        if (pQuestData->nInitNo < 3)
        {
            QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 3);
            bChanged = true;
        }
        if (nNewLevel == 37)
        {
            if (pQuestData->nState < 2)
            {
                QUESTS_UnitIterate(pQuestData, 2, reinterpret_cast<int(*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_00000001403D21B0), true);
                bChanged = true;
            }
        }
        else if (!pQuestData->nState)
        {
            QUESTS_UnitIterate(pQuestData, 1, reinterpret_cast<int(*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_00000001403D21B0), false);
            bChanged = true;
        }
        if (bChanged)
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_00000001403D22A0));
        
            QUESTS_StateDebug(pQuestArg->pGame, "started quest by jumping to level");
        return;
    }
    if (pQuestData->nInitNo == 4 && nNewLevel == 40)
    {
        QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 5);
        return;
    }
    if (pQuestArg->nOldLevel == 1)
    {
        sub_000000014031FB10(reinterpret_cast<Quest*>(pQuestData), reinterpret_cast<Event*>(pQuestArg));
        if (pQuestData->nInitNo == 2)
        {
            D2BitBufferStrc* pQuestFlags = reinterpret_cast<D2BitBufferStrc*>(sub_00000001402C4E80(reinterpret_cast<Owner_1402C4E80*>(pQuestArg->pGame), reinterpret_cast<Unit_1402C4E80*>(pQuestArg->pPlayer)));
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0) != 1 && QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 1) != 1)
            {
                QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 3);
                SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<int(*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_00000001403D22A0));
            }
        }
    }
}
