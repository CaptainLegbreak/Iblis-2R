// Adapted from Iblis-Codex QUESTS_ActChange_HirelingChangeAct (1.14d, Source/D2Game/Quests/QUESTS.CPP) and D2MOO
// (MIT). D2R decides by the towns the player travels between rather than by the vendor: Act II to Act I, Act III to
// Act II and Act V to Act IV each mark the act's entry quests done and let the player hear of it.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;
struct D2QuestArgStrc;

typedef void(*QUESTCALLBACK)(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);

struct D2GameStrc;

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0xD];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0x25E];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x28];
    D2QuestDataStrc* pNext;                          // +0x310
};

struct D2QuestControlStrc
{
    D2QuestDataStrc* pFirst;                         // +0x00
};

struct D2GameStrc
{
    char _unk0x0000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x0105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x0107[0x20D1];
    D2QuestControlStrc* pQuestControl;               // +0x21D8
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    int nEvent;                                      // +0x08
    int _unk0x0C;
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    void* _unk0x20;
    int nOldLevel;                                   // +0x28
    int _unk0x2C;
    int nNewLevel;                                   // +0x30
};

struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}

    bool bValue;                                     // +0x00
    bool bHasValue;                                  // +0x01
};

struct D2GSPacketSrv5D
{
    unsigned char nHeader;                           // +0x00
    unsigned char nQuestId;                          // +0x01
    unsigned char nFlags;                            // +0x02
    unsigned char _unk0x03;
    unsigned short _unk0x04;
};

int DUNGEON_GetTownLevelIdFromActNo(unsigned char nDataSet, unsigned char nAct);   // 0x00000001402EF990
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void sub_000000014047C110(D2ClientStrc* pClient, const D2GSPacketSrv5D* pPacket);   // 0x000000014047C110
void D2GAME_PACKETS_SendPacket0x61(D2ClientStrc* pClient, unsigned char nValue);   // 0x0000000140480F30
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140518620
void sub_0000000140518720(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140518720
void sub_0000000140519110(D2GameStrc* pGame, D2UnitStrc* pUnit, bool bSet);   // 0x0000000140519110
void ACT1Q4_UpdateQuestStateOnActChange(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001405DC670

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    D2QuestControlStrc* pControl = pGame->pQuestControl;
#line 113 "D2Game\\src\\Quests\\Quests.cpp"
    D2_ASSERT(nQuestId >= 0);
    if (nQuestId < 0 || !pControl)
    {
        return nullptr;
    }

    for (D2QuestDataStrc* pQuest = pControl->pFirst; pQuest; pQuest = pQuest->pNext)
    {
        if (pQuest->nQuestId == nQuestId)
        {
            return pQuest;
        }
    }

    return nullptr;
}

// 0x0000000140515C30
void QUESTS_ActChange_HirelingChangeAct(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pVendor, int nOldLevel, int nNewLevel)
{
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pUnit)->pQuestData[pGame->nDifficulty];

    if (DUNGEON_GetTownLevelIdFromActNo(pGame->nDataSet, 1) == nOldLevel && DUNGEON_GetTownLevelIdFromActNo(pGame->nDataSet, 0) == nNewLevel)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 7, 0))
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 7, 0);
            QUESTRECORD_SetQuestState(pQuestFlags, 7, 13);
            QUESTS_UpdatePlayerFlags(pGame, pUnit);
            D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
            D2GAME_PACKETS_SendPacket0x61(pClient, 2);
            sub_0000000140519110(pGame, pUnit, false);
        }

        if (QUESTRECORD_GetQuestState(pQuestFlags, 6, 13) && QUESTRECORD_GetQuestState(pQuestFlags, 6, 0))
        {
            D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 6);
            if (pQuestData && pQuestData->bNotIntro)
            {
                D2QuestArgStrc tArgs;
                tArgs.pGame = pGame;
                tArgs.nEvent = 3;
                tArgs.nOldLevel = 1;
                tArgs.nNewLevel = 40;
                tArgs.pPlayer = pUnit;
                if (pQuestData->pfCallback[3])
                {
                    pQuestData->pfCallback[3](pQuestData, &tArgs);
                }
            }
        }

        ACT1Q4_UpdateQuestStateOnActChange(pGame, pUnit);
    }
    else if (DUNGEON_GetTownLevelIdFromActNo(pGame->nDataSet, 2) == nOldLevel && DUNGEON_GetTownLevelIdFromActNo(pGame->nDataSet, 1) == nNewLevel)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 15, 0))
        {
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 10, 0))
            {
                sub_0000000140518720(pGame, pUnit, ' tsh', D2OptionalBoolStrc());
                sub_0000000140518720(pGame, pUnit, ' piv', D2OptionalBoolStrc());
                sub_0000000140518720(pGame, pUnit, ' fsm', D2OptionalBoolStrc());
                sub_0000000140518720(pGame, pUnit, ' 1rt', D2OptionalBoolStrc());
                QUESTRECORD_SetQuestState(pQuestFlags, 10, 0);
                QUESTRECORD_SetQuestState(pQuestFlags, 10, 13);
            }

            QUESTRECORD_SetQuestState(pQuestFlags, 15, 0);
            QUESTRECORD_SetQuestState(pQuestFlags, 15, 13);
            sub_0000000140519110(pGame, pUnit, true);
            QUESTS_UpdatePlayerFlags(pGame, pUnit);
            D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
            D2GAME_PACKETS_SendPacket0x61(pClient, 3);
        }
    }
    else if (DUNGEON_GetTownLevelIdFromActNo(pGame->nDataSet, 4) == nOldLevel && DUNGEON_GetTownLevelIdFromActNo(pGame->nDataSet, 3) == nNewLevel)
    {
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 28, 0))
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 28, 0);
            QUESTRECORD_SetQuestState(pQuestFlags, 28, 13);
            sub_0000000140519110(pGame, pUnit, true);
            QUESTS_UpdatePlayerFlags(pGame, pUnit);
            D2ClientStrc* pClient = SUNIT_GetClientFromPlayer(pUnit);
            D2GSPacketSrv5D packet5D = {};
            packet5D.nHeader = 0x5D;
            packet5D.nQuestId = 23;
            packet5D.nFlags = 2;
            sub_000000014047C110(pClient, &packet5D);
            D2GAME_PACKETS_SendPacket0x61(pClient, 5);
        }
    }
}
