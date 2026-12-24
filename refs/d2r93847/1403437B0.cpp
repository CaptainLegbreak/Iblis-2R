// Adapted from Iblis-Codex ACT5Q5_Callback03_ChangedLevel (1.14d, Source/D2Game/Quests/a5q5.cpp) and D2MOO (MIT).
struct D2UnitStrc;
struct D2BitBufferStrc;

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

struct D2Act5Quest5Strc
{
    unsigned char bAncientsDefeated;                 // +0x00
    char _unk0x01[0x57];
    unsigned char bSummitDoorInitialized;            // +0x58
    char _unk0x59[0x3];
    int nSummitDoorGUID;                             // +0x5C
    int nSummitDoorObjectMode;                       // +0x60
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0x1];
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act5Quest5Strc tQuestDataEx;                   // +0x20
    char _unk0x84[0x26C];
    int nQuestFilter;                                // +0x2F0
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
void sub_0000000140518420(D2QuestDataStrc* pQuest, D2QuestArgStrc* pQuestArg);   // 0x0000000140518420
int ACT5Q5_UnitIterate_UpdateQuestStateFlags(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014054F030
int sub_0000000140550920(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140550920

// 0x000000014054E6E0
void ACT5Q5_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act5Quest5Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const int nNewLevel = pQuestArg->nNewLevel;
    if (pQuestArg->nOldLevel == 109)
    {
        sub_0000000140518420(pQuestData, pQuestArg);
        if (!pQuestData->bNotIntro)
        {
            return;
        }

        if (pQuestData->fState == 2)
        {
            D2UnitStrc* pPlayer = pQuestArg->pPlayer;
            D2GameStrc* pGame = pQuestArg->pGame;
            D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0) == 1)
            {
                return;
            }

            QUESTS_StateDebug(pQuestData, 3, "D2Game\\src\\Quests\\a5q5.cpp", 825);
            if (pQuestData->fLastState != 1)
            {
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 1, nullptr, sub_0000000140550920, 1);
            }

            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<QUESTUNITITERATE>(ACT5Q5_UnitIterate_UpdateQuestStateFlags));
        }
    }

    if (nNewLevel == 120)
    {
        unsigned char bUpdate = 0;
        if (pQuestData->fLastState < 2 && pQuestData->fState > 2)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 2, nullptr, sub_0000000140550920, 1);
            bUpdate = 1;
        }

        if (pQuestData->fState < 3)
        {
            QUESTS_StateDebug(pQuestData, 3, "D2Game\\src\\Quests\\a5q5.cpp", 845);
            bUpdate = 1;
        }

        if (bUpdate)
        {
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<QUESTUNITITERATE>(ACT5Q5_UnitIterate_UpdateQuestStateFlags));
        }

        if (!pQuestDataEx->bAncientsDefeated && pQuestDataEx->bSummitDoorInitialized)
        {
            D2UnitStrc* pSummitDoor = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nSummitDoorGUID);
            if (pSummitDoor && pQuestDataEx->nSummitDoorObjectMode == 0)
            {
                pQuestDataEx->nSummitDoorObjectMode = 2;
                UNITS_ChangeAnimMode(pSummitDoor, 1);
            }
        }
    }
}
