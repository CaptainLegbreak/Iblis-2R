#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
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
struct D2QuestEventStrc
{
    unsigned char unk0x00;                  // 0x00
    unsigned char unk0x01;                  // 0x01
};
void sub_0000000140366FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, D2QuestEventStrc* pEvent);   // 0x0000000140366FF0
// iblis: differs the verified tree names the game struct both Game and D2GameStrc; this unit uses D2GameStrc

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

__forceinline void QUESTS_RemoveItems(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2QuestEventStrc tEvent;
    tEvent.unk0x01 = 0;
    sub_0000000140366FF0(pGame, pPlayer, ' yeq', &tEvent);
    tEvent.unk0x01 = 0;
    sub_0000000140366FF0(pGame, pPlayer, ' rhq', &tEvent);
    tEvent.unk0x01 = 0;
    sub_0000000140366FF0(pGame, pPlayer, ' rbq', &tEvent);
    tEvent.unk0x01 = 0;
    sub_0000000140366FF0(pGame, pPlayer, ' 1fq', &tEvent);
    tEvent.unk0x01 = 0;
    sub_0000000140366FF0(pGame, pPlayer, ' 2fq', &tEvent);
}

// Quest 18: once its first state is set, the player's quest items ('qey', 'qhr', 'qbr', 'qf1', 'qf2') go. A player
// in a level of act value 2 loses them too, and gets states 0 and 13, and state 0 of
// quest 21 when its state 4 is set.
// 0x000000014043E870
void sub_000000014043E870(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 18, 0))
    {
        QUESTS_RemoveItems(pGame, pPlayer);
        return;
    }
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (pRoom && DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, pRoom->data->level->id) == 2)
    {
        QUESTS_RemoveItems(pGame, pPlayer);
        QUESTRECORD_SetQuestState(pQuestFlags, 18, 0);
        QUESTRECORD_SetQuestState(pQuestFlags, 18, 13);
        if (QUESTRECORD_GetQuestState(pQuestFlags, 21, 4) && !QUESTRECORD_GetQuestState(pQuestFlags, 21, 0))
            QUESTRECORD_SetQuestState(pQuestFlags, 21, 0);
    }
}
