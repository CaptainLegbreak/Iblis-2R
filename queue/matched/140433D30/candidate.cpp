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
    char unk0x70[0x310 - 0x70];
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
void sub_0000000140433780(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags);   // 0x0000000140433780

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
    int bFound = 0;
    if (pRoom == pOther)
    {
        bFound = 1;
    }
    else
    {
        unsigned int i = 0;
        const unsigned int nNumRooms = pRoom->nNumRooms;
        D2ActiveRoomStrc** ppRoomList = pRoom->ppRoomList;
        if (nNumRooms)
        {
            do
            {
                if (ppRoomList[i] == pOther)
                {
                    bFound = 1;
                    break;
                }
            }
            while (++i < nNumRooms);
        }
    }
    return bFound;
}

// Quest 26: without state 0, when the player's room is the game's quest 23 room or next to it and the player still
// has neither of the first two states, runs sub_0000000140433780.
// 0x0000000140433D30
int sub_0000000140433D30(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 26, 0))
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 23);
    if (!pQuestData)
        return 0;
    const int bNear = DUNGEON_IsRoomInRoomList(pRoom, pQuestData->pRoom);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 26, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 26, 1) || !bNear)
        return 0;
    sub_0000000140433780(pGame, pPlayer, pQuestFlags);
    return 0;
}
