// When the player is in level 39, set state 10 of quest record 4.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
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

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x14027EBF0

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    static const uint8_t m[8] = {1,2,4,8,16,32,64,128}; pQuestFlags->pBuffer[nBit >> 3] |= m[nBit & 7];
}

// 0x00000001404271B0
int sub_00000001404271B0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (pRoom && pRoom->data->level->id == 39)
    {
        D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
        D2_ASSERT(pQuestFlags);
        QUESTRECORD_SetQuestState(pQuestFlags, 4, 10);
    }
    return 0;
}
