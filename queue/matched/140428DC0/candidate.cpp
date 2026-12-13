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
    char unk0x04[0x13 - 0x04];
    unsigned char nState;                   // 0x13
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0xAC - 0x15];
    struct D2QuestGUIDStrc tGUIDs;          // 0xAC
    char unk0x130[0x310 - 0x130];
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

inline int QUESTS_CheckPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    for (int i = 0; i < pGUIDs->nGUIDCount; ++i)
    {
        if (pGUIDs->dwPlayerGUIDs[i] == nGUID)
            return 1;
    }
    return 0;
}

inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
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

// Quest 5: for a player in level 25 who has neither state 0 nor 1, adds the player to quest 5's GUID list and sets
// states 0 and 13.
// 0x0000000140428DC0
int sub_0000000140428DC0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 5, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 5, 1))
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom || pRoom->data->level->id != 25)
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 5);
    if (!pQuestData)
        return 0;
    int nGUID = -1;
    if (pPlayer)
        nGUID = pPlayer->id;
    if (!QUESTS_CheckPlayerGUID(&pQuestData->tGUIDs, nGUID))
        QUESTS_AddPlayerGUID(&pQuestData->tGUIDs, nGUID);
    QUESTRECORD_SetQuestState(pQuestFlags, 5, 0);
    QUESTRECORD_SetQuestState(pQuestFlags, 5, 13);
    return 0;
}
