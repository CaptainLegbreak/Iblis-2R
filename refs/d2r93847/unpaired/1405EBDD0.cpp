// Adapted from Iblis-Codex ACT3Q1_StatusFilterCallback (1.14d, Source/D2Game/Quests/a3q1.cpp) and D2MOO (MIT).
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2BitBufferStrc;

struct D2GameStrc
{
    char _unk0x000[0x101];
    unsigned char nGameType;                         // +0x101
    char _unk0x102[0x4];
    unsigned char nDataSet;                          // +0x106
};

struct D2Act3Quest1Strc
{
    char _unk0x00[0x2];
    unsigned char bTomeActive;                       // +0x02
    char _unk0x03[0x1];
    unsigned char bTomeAcquired;                     // +0x04
    char _unk0x05[0x3];
    int nTomesInGame;                                // +0x08
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0x2];
    unsigned char fState;                            // +0x14
    char _unk0x15[0xB];
    D2Act3Quest1Strc tQuestDataEx;                   // +0x20
};

typedef void(*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);

int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs);   // 0x0000000140506ED0
void sub_00000001405EC1F0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);   // 0x00000001405EC1F0
unsigned char DRLG_GetActNoFromLevelId(unsigned char nDataSet, int nLevelId);

static __forceinline unsigned char QUESTS_GetActNoFromLevelId(D2GameStrc* pGame, int nLevelId)
{
    return DRLG_GetActNoFromLevelId(pGame->nDataSet, nLevelId);
}

// 0x00000001405EBDD0
bool ACT3Q1_StatusFilterCallback(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer, D2BitBufferStrc* pGlobalFlags, D2BitBufferStrc* pFlags, unsigned char* pStatus)
{
    if (!QUESTRECORD_GetQuestState(pFlags, 15, 0))
    {
        *pStatus = 0;
        return true;
    }

    if (QUESTRECORD_GetQuestState(pFlags, 17, 0))
    {
        *pStatus = QUESTRECORD_GetQuestState(pFlags, 17, 13) ? 13 : 11;
        return true;
    }

    *pStatus = 0;
    if (ITEMS_FindQuestItem(pQuest->pGame, pPlayer, ' bbb'))
    {
        *pStatus = 2;
        return true;
    }

    D2Act3Quest1Strc* pQuestDataEx = &pQuest->tQuestDataEx;
    const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer);
    if (nPartyId != 0xFFFF)
    {
        pQuestDataEx->bTomeAcquired = 0;
        PARTY_IteratePartyMembers(pQuest->pGame, nPartyId, sub_00000001405EC1F0, nullptr);
        if (pQuestDataEx->bTomeAcquired)
        {
            *pStatus = 2;
            return true;
        }
    }

    if (pQuest->bNotIntro)
    {
        if (pQuest->fState <= 3)
        {
            *pStatus = 1;
            if (pQuestDataEx->bTomeActive == 1 && !pQuestDataEx->nTomesInGame)
            {
                *pStatus = (pQuest->pGame->nGameType != 3) + 8;
                return true;
            }
        }
        else
        {
            *pStatus = 12;
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
            if (pRoom && QUESTS_GetActNoFromLevelId(pQuest->pGame, DUNGEON_GetLevelIdFromRoom(pRoom)) == 2 && pQuestDataEx->nTomesInGame)
            {
                *pStatus = 1;
                return true;
            }
        }
    }

    return true;
}
