// From Iblis-Codex's ACT1Q5_UnitIterate_AttachCompletionSound (1.14d 0x00594F10, Source/D2Game/Quests/a1q5.cpp).
// D2R reads the unit id through the file/line accessor, plays sound 0x2C, and its quest data holds the act 1
// quest 5 data at +0x20 (no pointer is followed).
struct D2ActiveRoomStrc;
struct D2BitBufferStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    unsigned char unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2Act1Quest5Strc
{
    int nUnitGUIDs1[12];                             // +0x00
    unsigned short nUnitCount1;                      // +0x30
    unsigned short pad0x32;
    int nUnitGUIDs2[12];                             // +0x34
    unsigned short nUnitCount2;                      // +0x64
};

struct D2QuestDataStrc
{
    unsigned char unk0x00[0x20];
    D2Act1Quest5Strc tQuestDataEx;                   // +0x20
};

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325990
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nUpdateType, D2UnitStrc* pTarget);   // 0x0000000140491960
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330

inline D2BitBufferStrc* ACT1Q5_GetPlayerQuestFlags_Inline(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

static void ACT1Q5_AddUnitGUID(D2Act1Quest5Strc* pQuestDataEx, int nUnitId, int bSecondList)
{
    if (bSecondList)
    {
        if (pQuestDataEx->nUnitCount2 < 12)
        {
            pQuestDataEx->nUnitGUIDs2[pQuestDataEx->nUnitCount2] = nUnitId;
            pQuestDataEx->nUnitCount2 += 1;
        }
    }
    else
    {
        if (pQuestDataEx->nUnitCount1 < 12)
        {
            pQuestDataEx->nUnitGUIDs1[pQuestDataEx->nUnitCount1] = nUnitId;
            pQuestDataEx->nUnitCount1 += 1;
        }
    }
}

// 0x00000001405E16D0
int ACT1Q5_UnitIterate_AttachCompletionSound(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2BitBufferStrc* pQuestFlags = ACT1Q5_GetPlayerQuestFlags_Inline(pGame, pUnit);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 5, 0) == 1)
        return 0;

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;

    if (DUNGEON_GetLevelIdFromRoom(pRoom) == 25)
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 5, 0xD);
        QUESTRECORD_SetQuestState(pQuestFlags, 5, 0);
        QUESTRECORD_ClearQuestState(pQuestFlags, 5, 1);
        SUNIT_AttachSound(pUnit, 0x2C, pUnit);

        D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 5);
        if (!pQuestData)
            return 0;

        D2Act1Quest5Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
#line 488 "D2Game\\src\\Quests\\a1q5.cpp"
        const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
        ACT1Q5_AddUnitGUID(pQuestDataEx, nUnitId, 1);
        return 0;
    }

    QUESTRECORD_SetQuestState(pQuestFlags, 5, 0xE);
    return 0;
}
