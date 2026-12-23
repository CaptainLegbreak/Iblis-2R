#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x5C - 0x04];
    int n5C;                                // 0x5C
    int n60;                                // 0x60
    char unk0x64[0x310 - 0x64];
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
    char unk0x105[0x106 - 0x105];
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
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
void* GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs declared on the quest tree's unit type
struct Unit;
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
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

inline void* QUESTS_FindPlayerItem(D2UnitStrc* pUnit, int dwCode, unsigned char nSlot)
{
    void* pInventory = GetPlayerData(pUnit);
    return ((void*)ITEMS_FindQuestItemInInventory((Inventory*)pInventory, dwCode, nSlot));
}

// Quest 19 count: for a player in an act value 2 level, unless quest 18 is done, counts players carrying neither
// 'qf1 ' nor 'qf2 ' in 0x5C, and players without 'box ' in 0x60.
// 0x000000014043E710
int sub_000000014043E710(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return 0;
    int nLevelId = pRoom->data->level->id;
    if (!nLevelId)
        return 0;
    if (DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, nLevelId) != 2)
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 19);
    if (!pQuestData)
        return 0;
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pUnit);
    D2_ASSERT(pQuestFlags);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 18, 0)
        && !QUESTS_FindPlayerItem(pUnit, ' 1fq', pGame->nSlot)
        && !QUESTS_FindPlayerItem(pUnit, ' 2fq', pGame->nSlot))
        ++pQuestData->n5C;
    if (!QUESTS_FindPlayerItem(pUnit, ' xob', pGame->nSlot))
        ++pQuestData->n60;
    return 0;
}
