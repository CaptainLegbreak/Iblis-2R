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
    char unk0x15[0x68 - 0x15];
    struct D2ActiveRoomStrc* pRoom;         // 0x68
    char unk0x70[0xB0 - 0x70];
    struct D2ActiveRoomStrc* pRoomB0;       // 0xB0
    char unk0xB8[0x310 - 0xB8];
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

// QUESTRECORD_GetQuestState and QUESTRECORD_SetQuestState, inlined across files by LTCG.
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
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

// DUNGEON_IsRoomInRoomList: whether the second room is the first room or one of its neighbours.
inline int DUNGEON_IsRoomInRoomList(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc* pOther)
{
    if (pRoom == pOther)
        return 1;
    const unsigned int nNumRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRoomList = pRoom->ppRoomList;
    if (!nNumRooms)
        return 0;
    unsigned int i = 0;
    do
    {
        if (ppRoomList[i] == pOther)
            return 1;
    } while (++i < nNumRooms);
    return 0;
}


// Quest 38: unless state 14 or 0 is set, when the player's room is the game's quest 34 room (+0xB0) or next to it,
// and the player has state 0 or 1 of quest 37 but not state 1 of quest 38, sets states 1 and 13.
// 0x000000014038C820
int sub_000000014038C820(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return 0;
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 38, 14) || QUESTRECORD_GetQuestState(pQuestFlags, 38, 0))
        return 0;
    if (!DUNGEON_IsRoomInRoomList(pRoom, QUESTS_GetQuestData(pGame, 34)->pRoomB0))
        return 0;
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 37, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 37, 1))
        return 0;
    if (QUESTRECORD_GetQuestState(pQuestFlags, 38, 1))
        return 0;
    QUESTRECORD_SetQuestState(pQuestFlags, 38, 1);
    QUESTRECORD_SetQuestState(pQuestFlags, 38, 13);
    return 0;
}
