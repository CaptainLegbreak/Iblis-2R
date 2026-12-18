// 0x000000014054CB40  Source/D2Game/Quests/a5q3.cpp
// Adapted from Iblis-Codex ACT5Q3_Callback03_ChangedLevel (1.14d, Source/D2Game/Quests/a5q3.cpp) and D2MOO (MIT):
// Prison of Ice. Entering the Crystalline Passage starts the quest, the Frozen River / Glacial Trail advance it,
// leaving Harrogath re-checks the player's record, and Nihlathak's levels mark Drehya's part as over.
struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    void* _unk0x20;
    int nOldLevel;                                   // +0x28
    int _unk0x2C;
    int nNewLevel;                                   // +0x30
};

struct D2Act5Quest3Strc
{
    char _unk0x00[0x84];
    int nDrehyaState;                                // +0x84
    int bNihlathakLeftTown;                          // +0x88
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act5Quest3Strc tAct5Quest3;                    // +0x20
    char _unk0xAC[0x244];
    int nQuestFilter;                                // +0x2F0
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
void QUESTS_QuickRemovePlayerGUID(D2QuestDataStrc* pQuest, D2QuestArgStrc* pQuestArg);   // 0x0000000140518420
void ACT5Q3_RemoveTownNpcs(D2QuestDataStrc* pQuestData);   // 0x000000014054A2D0
int sub_00000001405507E0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405507E0
int sub_000000014054D460(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054D460
int sub_000000014054D500(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054D500

// 0x000000014054CB40
void ACT5Q3_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const int nNewLevel = pQuestArg->nNewLevel;
    const int nOldLevel = pQuestArg->nOldLevel;
    if (pQuestArg->nNewLevel == 112)
    {
        if (pQuestData->bNotIntro && !pQuestData->fState)
        {
            pQuestData->fState = 1;
            ACT5Q3_RemoveTownNpcs(pQuestData);
        }
    }
    else if ((pQuestArg->nNewLevel == 113 || pQuestArg->nNewLevel == 114) && pQuestData->bNotIntro)
    {
        bool bStateChanged = false;
        if (pQuestData->fState <= 2)
        {
            QUESTS_StateDebug(pQuestData, 3, "D2Game\\src\\Quests\\a5q3.cpp", 998);
            bStateChanged = true;
        }

        if (!pQuestData->fLastState)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 1, nullptr, sub_00000001405507E0, true);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014054D460);
        }
        else if (bStateChanged)
        {
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014054D460);
        }

        ACT5Q3_RemoveTownNpcs(pQuestData);
    }

    if (nOldLevel == 109)
    {
        QUESTS_QuickRemovePlayerGUID(pQuestData, pQuestArg);
        if (pQuestData->fState == 2)
        {
            D2GameStrc* pGame = pQuestArg->pGame;
            D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0) == 1 || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1) == 1)
            {
                return;
            }

            QUESTS_StateDebug(pQuestData, 3, "D2Game\\src\\Quests\\a5q3.cpp", 1026);
            if (!pQuestData->fLastState)
            {
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 1, nullptr, sub_00000001405507E0, true);
            }

            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014054D460);
        }
    }

    if (nNewLevel < 121 || nNewLevel > 124 || !pQuestData->bNotIntro || pQuestData->fState >= 5)
    {
        return;
    }

    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_000000014054D500);
    pQuestData->fState = 6;
    D2Act5Quest3Strc* pQuestDataEx = &pQuestData->tAct5Quest3;
    pQuestDataEx->nDrehyaState = 2;
    if (!pQuestDataEx->bNihlathakLeftTown)
    {
        pQuestDataEx->bNihlathakLeftTown = 1;
    }
}
