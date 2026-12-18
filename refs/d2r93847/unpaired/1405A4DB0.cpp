// 0x00000001405A4DB0  Source/D2Game/Quests/a2q4.cpp
// Based on Iblis-Codex ACT2Q4_UnitIterate_CheckDistanceToHaremBlocker (Source/D2Game/QUESTS/a2q4.cpp): a player who has
// not finished Duriel's quest and stands within 30 of the harem blocker is recorded in Horazon's tome quest. In D2R
// the quest's extra data sits inside the quest object at +0x20 and the player is not null-checked.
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

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2Act2Quest4Strc
{
    char _unk0x00[0x1E];
    unsigned char bPlayerCloseToHaremBlocker;        // +0x1E
    char _unk0x1F[0x1];
    int nPlayerCloseToHaremBlockerGUID;              // +0x20
    D2CoordStrc pHaremBlockerCoords;                 // +0x24
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act2Quest4Strc tQuestDataEx;                   // +0x20
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
unsigned int AIUTIL_GetDistanceToCoordinates(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140596980
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330

// 0x00000001405A4DB0
int ACT2Q4_UnitIterate_CheckDistanceToHaremBlocker(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];
    if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 0) == 1 || QUESTRECORD_GetQuestState(pQuestFlags, 14, 1) == 1)
    {
        return 0;
    }

    D2Act2Quest4Strc* pQuestDataEx = &QUESTS_GetQuestData(pGame, 11)->tQuestDataEx;

    if (AIUTIL_GetDistanceToCoordinates(pUnit, pQuestDataEx->pHaremBlockerCoords.nX, pQuestDataEx->pHaremBlockerCoords.nY) > 30)
    {
        return 0;
    }

    pQuestDataEx->bPlayerCloseToHaremBlocker = 1;
#line 1108 "D2Game\\src\\Quests\\a2q4.cpp"
    pQuestDataEx->nPlayerCloseToHaremBlockerGUID = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    return 1;
}
