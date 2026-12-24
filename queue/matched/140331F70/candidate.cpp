#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Counter_1402C9370;
struct Slots_1402C93E0;
struct Item258290;

struct D2GameStrc
{
    char unk0x000[0x106];
    uint8_t nItemsTxtVersion;               // 0x106
};

struct D2ClientStrc
{
    char unk0x000[0x2E0];
    D2GameStrc* pGame;                      // 0x2E0
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x28];
    unsigned short nCounts[4];              // 0x28
    char unk0x30[0x90 - 0x30];
    Item258290* pLevel;                     // 0x90
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};

void sub_00000001402C9370(unsigned char nOwner, Counter_1402C9370* pCounter, unsigned char nIndex);   // 0x00000001402C9370
void sub_00000001402C93E0(void* pContext, Slots_1402C93E0* pSlots);   // 0x00000001402C93E0
void sub_00000001402C94D0(unsigned char nAct, D2DrlgRoomStrc* pRoom, unsigned char nType);   // 0x00000001402C94D0
void sub_0000000140258290(unsigned char version, Item258290* item, int delta);   // 0x0000000140258290

inline void DRLG_MoveClient(uint8_t nVersion, D2DrlgRoomStrc* pOld, D2DrlgRoomStrc* pNew)
{
    if (pOld == pNew)
        return;
    if (pNew)
        sub_00000001402C9370(nVersion, reinterpret_cast<Counter_1402C9370*>(pNew), 0);
    if (pOld && pOld->nCounts[0])
    {
        --pOld->nCounts[0];
        reinterpret_cast<void (*)(uint8_t, Slots_1402C93E0*)>(sub_00000001402C93E0)(nVersion, reinterpret_cast<Slots_1402C93E0*>(pOld));
        sub_00000001402C94D0(nVersion, pOld, 1);
    }
}

inline void DUNGEON_MoveClient(uint8_t nVersion, D2ActiveRoomStrc* pOld, D2ActiveRoomStrc* pNew)
{
    D2DrlgRoomStrc* pOldData = nullptr;
    D2DrlgRoomStrc* pNewData = nullptr;
    if (pOld)
        pOldData = pOld->data;
    if (pNew)
        pNewData = pNew->data;
    DRLG_MoveClient(nVersion, pOldData, pNewData);
}

inline D2DrlgRoomStrc* GetData(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? pRoom->data : nullptr;
}

inline Item258290* GetLevel(D2DrlgRoomStrc* pRoom)
{
    return pRoom ? pRoom->pLevel : nullptr;
}

inline void DUNGEON_ChangeLevelPlayers(uint8_t nVersion, D2ActiveRoomStrc* pOld, D2ActiveRoomStrc* pNew)
{
    D2DrlgRoomStrc* pOldData = GetData(pOld);
    D2DrlgRoomStrc* pNewData = GetData(pNew);
    Item258290* pOldLevel = GetLevel(pOldData);
    Item258290* pNewLevel = GetLevel(pNewData);
    if (pOldLevel == pNewLevel)
        return;
    if (pOldLevel)
        sub_0000000140258290(nVersion, pOldLevel, -1);
    if (pNewLevel)
        sub_0000000140258290(nVersion, pNewLevel, 1);
}

// Moves a client from one room to the next in the counts of the rooms and of the levels.
// 0x0000000140331F70
void sub_0000000140331F70(D2ClientStrc* pClient, D2ActiveRoomStrc* pNew, D2ActiveRoomStrc* pOld)
{
    D2_ASSERT(pClient);
    D2GameStrc* pGame = pClient->pGame;
    D2_ASSERT(pGame);
    DUNGEON_MoveClient(pGame->nItemsTxtVersion, pOld, pNew);
    DUNGEON_ChangeLevelPlayers(pGame->nItemsTxtVersion, pOld, pNew);
}
