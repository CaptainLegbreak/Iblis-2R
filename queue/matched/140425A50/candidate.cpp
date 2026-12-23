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
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk0x18[0xD8 - 0x18];
    void* pUnkD8;                              // 0xD8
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
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned short PartyId(void* pUnkD8, D2UnitStrc* pPlayer);   // 0x000000014037E960
void IterateParty(D2GameStrc* pGame, unsigned short nId, int (*pfnCallback)(D2GameStrc*, D2UnitStrc*), void* pArg);   // 0x000000014037E200
int sub_0000000140425970(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140425970
// iblis: differs declared as the two-argument int callback that IterateParty takes
struct Target_14035EB80;
struct PayloadRef;
void sub_000000014035E2F0(Target_14035EB80* target,void*,unsigned char type,unsigned id,PayloadRef* payload);   // 0x000000014035E2F0

inline D2ClientStrc* GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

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

// Quest 4 unit callback: with neither of the first two states set, while the player stands in level 38, sets states
// 13 and 1, sends the player's quest flags to their client and runs sub_0000000140425970 for the player's id.
// 0x0000000140425A50
int sub_0000000140425A50(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pGame, pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 4, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 4, 1))
        return 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom || pRoom->data->level->id != 38)
        return 0;
    QUESTRECORD_SetQuestState(pQuestFlags, 4, 13);
    QUESTRECORD_SetQuestState(pQuestFlags, 4, 1);
    D2BitBufferStrc* pFlags = sub_000000014030DF30(pGame, pPlayer);
    sub_000000014035E2F0((Target_14035EB80*)(GetClient(pPlayer)), 0, 6, 0, (PayloadRef*)pFlags);
    if (pPlayer && pPlayer->pUnkD8 && pPlayer->dwUnitType == 0)
    {
        unsigned short nId = PartyId(pPlayer->pUnkD8, pPlayer);
        if (nId != 0xFFFF)
            IterateParty(pGame, nId, sub_0000000140425970, nullptr);
    }
    return 0;
}
