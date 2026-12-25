#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;
struct D2QuestDataStrc;
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk0x18[0xD8 - 0x18];
    void* pUnkD8;                           // 0xD8
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;      // 0x21D8
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    D2GameStrc* pGame;                      // 0x008
    char unk0x10[0x4];
    unsigned char nInitNo;                  // 0x014
    char unk0x15[0x7];
    unsigned char nStatusFlags;             // 0x01C
    char unk0x1D[0xB];
    D2ActiveRoomStrc* pBossRoom;            // 0x028
    char unk0x30[0x2C0];
    int nQuest;                             // 0x2F0
    char unk0x2F4[0x1C];
    D2QuestDataStrc* next;                  // 0x310
};
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned short PartyId(void* pUnkD8, D2UnitStrc* pPlayer);   // 0x00000001403330E0
void PARTY_ForAllMembersDo(D2GameStrc* pGame, unsigned short nId, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x0000000140332B40
struct Target_140313930;
struct PayloadRef;
void sub_00000001403130A0(Target_140313930* target, void*, unsigned char type, unsigned id, PayloadRef* payload);   // 0x00000001403130A0

// 0x0000000141578EC0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline void QUESTS_UpdatePlayerFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pPlayer);
    sub_00000001403130A0((Target_140313930*)(UNITS_GetClient(pPlayer)), 0, 6, 0, (PayloadRef*)pQuestFlags);
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuestId)
            return pQuestData;
    }
    return nullptr;
}

inline void PARTY_Iterate(D2GameStrc* pGame, D2UnitStrc* pPlayer, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg)
{
    if (pPlayer && pPlayer->pUnkD8 && pPlayer->dwUnitType == 0)
    {
        const unsigned short nId = PartyId(pPlayer->pUnkD8, pPlayer);
        if (nId != 0xFFFF)
            PARTY_ForAllMembersDo(pGame, nId, pfnCallback, pArg);
    }
}
void sub_00000001403B0C10(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x00000001403B0C10

inline bool QUESTS_IsNearQuestRoom(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    const unsigned int nNumRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRoomList = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNumRooms; ++i)
    {
        if (ppRoomList[i] == pQuestData->pBossRoom)
            return true;
    }
    return false;
}

// Gives a player near Radament's room the quest's reward states, and the next quest's to the party.
// 0x00000001403B0D60
int sub_00000001403B0D60(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return 0;
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 8);
    D2_ASSERT(pQuestData);
    int bNear = 0;
    if (pRoom == pQuestData->pBossRoom || QUESTS_IsNearQuestRoom(pQuestData, pPlayer))
        bNear = 1;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pGame, pPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 0) || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 1) || !bNear)
        return 0;
    QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuest, 13);
    QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuest, 1);
    QUESTRECORD_SetQuestState(pQuestFlags, 9, 5);
    QUESTS_UpdatePlayerFlags(pQuestData->pGame, pPlayer);
    PARTY_Iterate(pGame, pPlayer, sub_00000001403B0C10, nullptr);
    return 0;
}
