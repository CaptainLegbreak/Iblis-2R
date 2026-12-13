#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2ActiveRoomStrc;
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x28 - 0x04];
    D2ActiveRoomStrc* pRoom;                // 0x28
    char unk0x30[0x310 - 0x30];
    D2QuestDataStrc* next;                  // 0x310
};
struct QuestList
{
    D2QuestDataStrc* first;                 // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    QuestList* quests;                      // 0x21D8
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
    D2ActiveRoomStrc** ppRoomsNear;         // 0x00
    char unk0x08[0x18 - 0x08];
    RoomData* data;                         // 0x18
    char unk0x20[0x40 - 0x20];
    int nNumRoomsNear;                      // 0x40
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

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    if (pGame->quests)
    {
        for (D2QuestDataStrc* pQuest = pGame->quests->first; pQuest; pQuest = pQuest->next)
        {
            if (pQuest->id == nQuestId)
                return pQuest;
        }
    }
    return nullptr;
}

inline int DUNGEON_AreRoomsAdjacent(D2ActiveRoomStrc* pRoom1, D2ActiveRoomStrc* pRoom2)
{
    if (pRoom1 == pRoom2)
        return 1;
    for (unsigned int i = 0; i < pRoom1->nNumRoomsNear; ++i)
    {
        if (pRoom1->ppRoomsNear[i] == pRoom2)
            return 1;
    }
    return 0;
}

// Quest 35: unless state 0 is set, a player in or next to quest 31's room gets states 1 and 13.
// 0x00000001403869E0
int sub_00000001403869E0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return 0;
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 35, 0))
        return 0;
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 31);
    if (!DUNGEON_AreRoomsAdjacent(pRoom, pQuest->pRoom))
        return 0;
    QUESTRECORD_SetQuestState(pQuestFlags, 35, 1);
    QUESTRECORD_SetQuestState(pQuestFlags, 35, 13);
    return 0;
}
