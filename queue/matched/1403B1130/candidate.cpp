// argument 6 of DropItem (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
// ACT2Q1_Callback08_MonsterKilled (a2q1.cpp). Shape from Iblis-Codex's 1.14d body (0x00599020, credit Codex). In D2R
// QUESTS_DebugOutput, QUESTS_SetGlobalState and the QUESTRECORD bit helper are inlined across files (LTCG); the quest's
// extra data is part of QuestData_1403B1130. LTCG also dropped DropItem's 5th and 6th arguments
// (build/ltcg_dropped_args.json).
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2ActiveRoomStrc;

struct D2UnitStrc
{
    char unk0x00[0x118];
    uint32_t dwDropItemCode;                // 0x118
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestControlStrc
{
    char unk0x00[0x0C];
    int bInitialized;                       // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
};

struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
};

struct QuestData_1403B1130
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    uint8_t bNotIntro;                      // 0x11
    char unk0x12[0x20 - 0x12];
    uint8_t bRadamentKilled;                // 0x20
    char unk0x21[0x28 - 0x21];
    D2ActiveRoomStrc* pRoom;                // 0x28
    char unk0x30[0x32 - 0x30];
    uint8_t bShowActive;            // 0x32
    char unk0x33[0x34 - 0x33];
    int nSkillBookDropCount;                // 0x34
    char unk0x38[0x280 - 0x38];
    void* pfCallback;                       // 0x280
    char unk0x288[0x2F0 - 0x288];
    int eFilter;                            // 0x2F0
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
};

typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
struct D2QuestDataStrc;
typedef bool (*QUESTUPDATE)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);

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
struct Quest;

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuest, QUESTUPDATE pfnCallback, int nTicks);   // 0x000000014031B570
void DropItem(D2GameStrc*, D2UnitStrc*, int, int*, int, int, int);   // 0x00000001402E3B40
// iblis: differs the third argument is the plain number 2 here, not a unit
int sub_00000001403B0D60(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403B0D60
int sub_00000001403B0D00(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403B0D00
struct Unit;
struct Game;
int sub_00000001403B0FF0(Game* pGame, Unit* pUnit);   // 0x00000001403B0FF0
bool sub_00000001403B0FA0(Game*, Quest*);   // 0x00000001403B0FA0

const uint32_t gdwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};

inline void BITMANIP_SetBit(uint8_t* pBuffer, __int64 nBit)
{
    const __int64 nIndex = nBit;
    pBuffer[nIndex >> 3] |= gdwBitMasks[nIndex & 7];
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const __int64 nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gdwBitMasks[nBit & 7];
}

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestControlStrc* pQuestControl = pGame->pQuestControl;
    D2_ASSERT(pQuestControl->bInitialized);
    D2_ASSERT(pQuestControl->pQuestFlags);
    BITMANIP_SetBit(pQuestControl->pQuestFlags->pBuffer, nQuest * 16 + nState);
}

// 0x00000001403B1130
void ACT2Q1_Callback08_MonsterKilled(QuestData_1403B1130* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (!pQuestData->bNotIntro)
    {
        return;
    }

    
        QUESTS_StateDebug(pQuestData->pGame, "killed radament for quest");
    QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 4);
    QUESTS_SetGlobalState(pQuestArg->pGame, pQuestData->eFilter, 13);

    pQuestData->pfCallback = nullptr;
    pQuestData->bRadamentKilled = 1;
    pQuestData->pRoom = UNITS_GetRoom(pQuestArg->pTarget);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001403B0D60);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403B0D00));
    pQuestData->nSkillBookDropCount = 0;
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403B0FF0));

    if (!pQuestData->bShowActive)
    {
        pQuestData->bShowActive = 1;
        QUESTS_CreateTimer(reinterpret_cast<D2QuestDataStrc*>(pQuestData), reinterpret_cast<QUESTUPDATE>(sub_00000001403B0FA0), 12);
    }

    if (!pQuestData->nSkillBookDropCount)
    {
        return;
    }

    D2_ASSERT(pQuestArg->pTarget);
    pQuestArg->pTarget->dwDropItemCode = ' ssa';
    for (int i = 0; i < pQuestData->nSkillBookDropCount; ++i)
    {
        int nItemLevel;
        DropItem(pQuestData->pGame, pQuestArg->pTarget, 2, &nItemLevel, 0, 0, 0);
    }
}
