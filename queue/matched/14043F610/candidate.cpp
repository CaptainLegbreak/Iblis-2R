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
    int dwUnitId;                           // 0x08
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

__forceinline void BITMANIP_SetBitState(unsigned char* p, long long n) { p[n >> 3] |= gnQuestStateMasks[n & 7]; }
__forceinline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState) { int nBase = 16 * nQuest; BITMANIP_SetBitState(pQuestFlags->pBuffer, (long long)nBase + nState); }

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

// Quest 22 progress from quest 20: unless quest 22 is done or at state 11, sets state 2 or 3 at quest 20's init steps
// 2 and 3, and at steps 4 and 5 one of states 4 to 6 or 7 to 9 for quest 20's state 2, 3 or 4.
// 0x000000014043F610
int sub_000000014043F610(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 22, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 22, 11))
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 20);
    if (pQuestData)
    {
        switch (pQuestData->nInitNo)
        {
        case 2:
            QUESTRECORD_SetQuestState(pQuestFlags, 22, 2);
            break;
        case 3:
            QUESTRECORD_SetQuestState(pQuestFlags, 22, 3);
            break;
        case 4:
            if (pQuestData->nState == 2)
                QUESTRECORD_SetQuestState(pQuestFlags, 22, 4);
            else if (pQuestData->nState == 3)
                QUESTRECORD_SetQuestState(pQuestFlags, 22, 5);
            else if (pQuestData->nState == 4)
                QUESTRECORD_SetQuestState(pQuestFlags, 22, 6);
            break;
        case 5:
            if (pQuestData->nState == 2)
                QUESTRECORD_SetQuestState(pQuestFlags, 22, 7);
            else if (pQuestData->nState == 3)
                QUESTRECORD_SetQuestState(pQuestFlags, 22, 8);
            else if (pQuestData->nState == 4)
                QUESTRECORD_SetQuestState(pQuestFlags, 22, 9);
            break;
        }
    }
    return 0;
}
