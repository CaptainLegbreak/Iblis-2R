#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0xA8 - 0x04];
    int nA8;                                // 0xA8
    char unk0xAC[0x310 - 0xAC];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x104];
    unsigned char nSlot;                    // 0x104
    char unk0x105[0x21D8 - 0x105];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct Level
{
    char unk0x00[0x1F8];
    int id;                                // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_00000001403333B0(D2ClientStrc* pClient, int nValue, int nSlot);   // 0x00000001403333B0

// Returns the client of a player unit, or null for anything else.
inline D2ClientStrc* GetPlayerClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnQuestStateMasks[nBit & 7];
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}

// Quest 40: for a player in level 132 who has neither state 0 nor 1, sets states 13 and 0, calls 0x1403333B0 for the
// player's client with 5 and counts the player on quest 36.
// 0x00000001403905A0
int sub_00000001403905A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 40, 0))
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return 0;
    D2BitBufferStrc* pPlayerFlags = sub_000000014030DF30(pGame, pPlayer);
    if (pRoom->data->level->id != 132)
        return 0;
    D2_ASSERT(pPlayerFlags);
    if (QUESTRECORD_GetQuestState(pPlayerFlags, 40, 0) || QUESTRECORD_GetQuestState(pPlayerFlags, 40, 1))
        return 0;
    QUESTRECORD_SetQuestState(pPlayerFlags, 40, 13);
    QUESTRECORD_SetQuestState(pPlayerFlags, 40, 0);
    int nSlot = pGame->nSlot;
    D2ClientStrc* pClient = GetPlayerClient(pPlayer);
    sub_00000001403333B0(pClient, 5, nSlot);
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 36);
    if (pQuestData)
        ++pQuestData->nA8;
    return 0;
}
