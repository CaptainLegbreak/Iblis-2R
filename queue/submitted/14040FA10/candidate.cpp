#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x13 - 0x04];
    unsigned char nState;                   // 0x13
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0x28 - 0x15];
    struct D2ActiveRoomStrc* pRoom_28;         // 0x28
    char unk0x30[0x310 - 0x30];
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
struct D2UnitStrc;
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

inline int DUNGEON_IsRoomInRoomList(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc* pOther)
{
    unsigned int i = 0;
    const unsigned int nNumRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRoomList = pRoom->ppRoomList;
    if (nNumRooms)
    {
        do
        {
            if (ppRoomList[i] == pOther)
                return 1;
        } while (++i < nNumRooms);
    }
    return 0;
}

// Quest 13: for a player in or next to the room quest 13 keeps, unless the quest is done or at state 1, sets states
// 13 and 1.
// 0x000000014040FA10
int sub_000000014040FA10(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 12);
    D2_ASSERT(pQuestData);
    int bNear = 0;
    if (pRoom == pQuestData->pRoom_28)
    {
        bNear = 1;
    }
    else
    {
        D2ActiveRoomStrc* pPlayerRoom = UNITS_GetRoom(pPlayer);
        D2_ASSERT(pPlayerRoom);
        if (DUNGEON_IsRoomInRoomList(pPlayerRoom, pQuestData->pRoom_28))
            bNear = 1;
    }
    D2_ASSERT(pQuestFlags);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 13, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 13, 1) && bNear)
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 13, 13);
        QUESTRECORD_SetQuestState(pQuestFlags, 13, 1);
    }
    return 0;
}
