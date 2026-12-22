// Quest record 26: while state 0 is clear and the player stands in a level of act value 3, run 0x140433780.
#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc;
struct Level
{
    unsigned char reserved[504];
    int id;                                 // 0x1F8
};
struct RoomData
{
    unsigned char reserved[144];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    unsigned char reserved[24];
    RoomData* data;                         // 0x18
};
struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x00000001402593D0
void sub_0000000140433780(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags);   // 0x0000000140433780

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x0000000140433870
void sub_0000000140433870(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);

    if (QUESTRECORD_GetQuestState(pQuestFlags, 26, 0))
        return;

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return;

    if (DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, pRoom->data->level->id) == 3)
        sub_0000000140433780(pGame, pPlayer, pQuestFlags);
}
