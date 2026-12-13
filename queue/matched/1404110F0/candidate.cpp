#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc;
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
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0xD8 - 0x04];
    void* pUnkD8;                           // 0xD8
};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

typedef int(*PartyCallback_00000001404110F0)(D2GameStrc* pGame, D2UnitStrc* pUnit);

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
uint16_t sub_000000014037E960(void* pUnkD8, D2UnitStrc* pUnit);   // 0x000000014037E960
void sub_000000014037E200(D2GameStrc* pGame, uint16_t nPartyId, PartyCallback_00000001404110F0 pfCallback, void* pArg);   // 0x000000014037E200
int sub_0000000140411010(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140411010

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// In level 73, while quest record 14 has none of states 0, 3, 4 and 5, set state 5 and run 0x140411010 for every
// member of the player's party.
// 0x00000001404110F0
int sub_00000001404110F0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom || pRoom->data->level->id != 73)
        return 0;

    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 14, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 14, 3)
        || QUESTRECORD_GetQuestState(pQuestFlags, 14, 4) || QUESTRECORD_GetQuestState(pQuestFlags, 14, 5))
        return 0;

    QUESTRECORD_SetQuestState(pQuestFlags, 14, 5);
    if (pPlayer && pPlayer->pUnkD8 && pPlayer->dwUnitType == 0)
    {
        uint16_t nPartyId = sub_000000014037E960(pPlayer->pUnkD8, pPlayer);
        if (nPartyId != 0xFFFF)
            sub_000000014037E200(pGame, nPartyId, sub_0000000140411010, nullptr);
    }
    return 0;
}
