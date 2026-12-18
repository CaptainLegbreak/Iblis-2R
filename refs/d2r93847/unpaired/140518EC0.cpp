// 0x0000000140518EC0  QUESTS_StatusCycler (Iblis-Codex QUESTS.CPP, 1.14d 0x005439A0): sends a quest event to the
// quests attached to the target. D2R takes the arguments first, skips quest items of another difficulty
// (Items.txt quest + questdiffcheck, stat 356) and reads the list through 0x14034B3C0.
// mxl2012-d2r: "Quest event dispatcher (per-player quest list) | 0x518ec0 | verified".
// iblis: std:c++17

struct D2UnitStrc;
struct D2QuestDataStrc;
struct D2QuestArgStrc;

typedef void(*QUESTCALLBACK)(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);

struct D2QuestDataStrc
{
    char _unk0x00[0x12];
    unsigned char bActive;                           // +0x12
    char _unk0x13[0x25D];
    QUESTCALLBACK pfCallback[15];                    // +0x270
};

struct D2QuestEventStrc
{
    D2QuestDataStrc* pQuestData;                     // +0x00
    D2QuestEventStrc* pNext;                         // +0x08
};

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    int nEvent;                                      // +0x08
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
};

struct D2ItemsTxt
{
    char _unk0x000[0x13A];
    unsigned char nQuest;                            // +0x13A
    unsigned char nQuestDiffCheck;                   // +0x13B
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
D2QuestEventStrc* sub_000000014034B3C0(D2UnitStrc* pUnit);   // 0x000000014034B3C0

// 0x0000000140518EC0
void QUESTS_StatusCycler(D2QuestArgStrc* pArgs, bool bForceActive)
{
    if (UNITS_GetUnitType(pArgs->pTarget) == 4)
    {
        D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(pArgs->pGame->nDataSet, UNITS_GetUnitClassId(pArgs->pTarget, "D2Game\\src\\Quests\\Quests.cpp", 575));
        if (pItemsTxtRecord->nQuest && pItemsTxtRecord->nQuestDiffCheck && STATLIST_UnitGetStatValue(pArgs->pTarget, 356, 0) != pArgs->pGame->nDifficulty)
        {
            return;
        }
    }

    for (D2QuestEventStrc* i = sub_000000014034B3C0(pArgs->pTarget); i; i = i->pNext)
    {
        if (i->pQuestData->pfCallback[pArgs->nEvent] && (i->pQuestData->bActive == 1 || bForceActive))
        {
            i->pQuestData->pfCallback[pArgs->nEvent](i->pQuestData, pArgs);
        }
    }
}
