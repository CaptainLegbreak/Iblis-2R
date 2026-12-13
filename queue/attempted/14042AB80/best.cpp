#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x20 - 0x04];
    struct D2QuestGUIDStrc tPlayerGUIDs;    // 0x20
    struct D2QuestGUIDStrc tPendingGUIDs;   // 0xA4
    struct D2QuestGUIDStrc tRewardGUIDs;    // 0x128
    char unk0x1AC[0x310 - 0x1AC];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x21D8 - 0x107];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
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
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x18 - 0x08];
    RoomData* data;                         // 0x18
    char unk0x20[0x40 - 0x20];
    unsigned int nNumRooms;                 // 0x40
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014042AB10(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags);   // 0x000000014042AB10
static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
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

inline int QUESTS_CheckPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    for (int i = 0; i < pGUIDs->nGUIDCount; ++i)
    {
        if (pGUIDs->dwPlayerGUIDs[i] == nGUID)
            return 1;
    }
    return 0;
}

__forceinline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    if (pGUIDs->nGUIDCount >= 32)
        return;
    for (int i = 0; i < pGUIDs->nGUIDCount; ++i)
    {
        if (pGUIDs->dwPlayerGUIDs[i] == nGUID)
            return;
    }
    pGUIDs->dwPlayerGUIDs[pGUIDs->nGUIDCount] = nGUID;
    ++pGUIDs->nGUIDCount;
}

// Quest 6: for a player in level 37 who has neither state 0 nor 15, adds the player to quest 6's three GUID lists
// and hands on to the quest's start helper.
// 0x000000014042AB80
int sub_000000014042AB80(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 6, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 6, 15))
        return 0;
    if (!pRoom || pRoom->data->level->id != 37)
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 6);
    int nGUID = -1;
    if (pPlayer)
        nGUID = pPlayer->id;
    QUESTS_AddPlayerGUID(&pQuestData->tPlayerGUIDs, nGUID);
    QUESTS_AddPlayerGUID(&pQuestData->tPendingGUIDs, nGUID);
    QUESTS_AddPlayerGUID(&pQuestData->tRewardGUIDs, nGUID);
    sub_000000014042AB10(pGame, pPlayer, pQuestFlags);
    return 0;
}
