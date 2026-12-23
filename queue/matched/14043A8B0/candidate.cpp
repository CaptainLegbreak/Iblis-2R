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
    char unk0x15[0x20 - 0x15];
    bool b20;                               // 0x20
    char unk0x21[0x310 - 0x21];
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
void* GetPlayerData(D2UnitStrc* pUnit); // 0x14027D6D0
// iblis: differs declared on the quest tree's D2UnitStrc, the same unit type other units call Unit
struct Unit;
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

// Quest 19, while the game runs quest 17: with neither state 0 nor state 6 set, sets state 5 when the player
// holds item 'g33 '; otherwise sets state 4 (and state 2 unless state 3 is set) once the quest is flagged, or
// state 3 when it is at init step 2.
// 0x000000014043A8B0
int sub_000000014043A8B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 19, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 19, 6))
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 17);
    if (!pQuestData)
        return 0;
    const unsigned char nSlot = pGame->nSlot;
    void* pPlayerData = GetPlayerData(pPlayer);
    if (((void*)ITEMS_FindQuestItemInInventory((Inventory*)pPlayerData, ' 33g', nSlot)))
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 19, 5);
        return 0;
    }
    if (pQuestData->b20)
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 19, 4);
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 19, 3))
            QUESTRECORD_SetQuestState(pQuestFlags, 19, 2);
        return 0;
    }
    if (pQuestData->nInitNo == 2)
        QUESTRECORD_SetQuestState(pQuestFlags, 19, 3);
    return 0;
}
