// A quest's monster-killed callback: when one of three monsters (class ids 254, 245 and 264) dies and its pending
// flag is set, clears the status flags and walks every player with the quest's player callback in a new state, then
// clears the pending flag. QUESTS_UnitIterate is inlined across files (LTCG), so it is defined inline here.
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct D2GameStrc;

struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    uint32_t dwClassId;                     // 0x04
};

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x13 - 0x10];
    uint8_t nState;                         // 0x13
    char unk0x14[0x1C - 0x14];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0x20 - 0x1D];
    uint8_t bCompleted;                     // 0x20
    char unk0x21[0x28 - 0x21];
    uint8_t bPending254;                    // 0x28
    uint8_t bPending245;                    // 0x29
    uint8_t bPending245Second;              // 0x2A
    uint8_t opened;                         // 0x2B, the shared name for this byte; in this quest, monster 264's pending flag
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
};

typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
int sub_000000014043C3D0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014043C3D0

// The player visitor sub_000000014043C3D0 is passed to the unit iterator, which calls it with a third argument it
// does not read.

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, uint8_t nState, SUNIT_IterateCallback pfCallback)
{
    pQuestData->nState = nState;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, pfCallback);
}

// 0x000000014043C690
void sub_000000014043C690(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const int nClassId = !pQuestArg->pTarget ? -1 : pQuestArg->pTarget->dwClassId;
    if ((uint16_t)nClassId == 254)
    {
        if (pQuestData->bPending254 == 1)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 5, reinterpret_cast<SUNIT_IterateCallback>(sub_000000014043C3D0));
            pQuestData->bPending254 = 0;
            pQuestData->bCompleted = 1;
        }
    }
    else if ((uint16_t)nClassId == 245)
    {
        if (pQuestData->bPending245 == 1)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 2, reinterpret_cast<SUNIT_IterateCallback>(sub_000000014043C3D0));
            pQuestData->bPending245 = 0;
        }
        if (pQuestData->bPending245Second == 1)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 4, reinterpret_cast<SUNIT_IterateCallback>(sub_000000014043C3D0));
            pQuestData->bPending245Second = 0;
        }
    }
    else if ((uint16_t)nClassId == 264)
    {
        if (pQuestData->opened == 1)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 3, reinterpret_cast<SUNIT_IterateCallback>(sub_000000014043C3D0));
            pQuestData->opened = 0;
        }
    }
}
