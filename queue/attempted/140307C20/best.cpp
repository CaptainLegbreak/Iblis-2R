#include "D2Assert.h"

struct D2UnitStrc;
struct Bytes { unsigned char* data; };
struct QuestRecord { Bytes* bytes; };
struct PlayerData
{
    char pad00[0xA8];
    QuestRecord* quests[3];                 // 0xA8
};
struct D2UnitStrc
{
    int type, classId, id, mode;
    PlayerData* player;                     // 0x10
};
struct Game
{
    char pad00[0x104];
    unsigned char difficulty;               // 0x104
};
struct QuestMap { unsigned short key, pad02; int bit; };
extern QuestMap g_0000000141901920[35];   // 0x0000000141901920
extern int g_dwBitMasks[];   // 0x0000000141578EC0
extern int g_dwInvBitMasks[];   // 0x0000000141578E10
D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60

#pragma pack(push, 1)
struct Packet_140307C20
{
    unsigned char nHeader;                  // 0x00
    int nUnitId;                            // 0x01
};
#pragma pack(pop)

__forceinline int TestBit_140307C20(unsigned char* pBits, int nBit) { return pBits[nBit >> 3] & g_dwBitMasks[nBit & 7]; }
__forceinline void ClearBit_140307C20(unsigned char* pBits, int nBit) { pBits[nBit >> 3] &= g_dwInvBitMasks[nBit & 7]; }
// The place of a unit class's bit in the quest record; 0 when it has none.
__forceinline int GetBit_140307C20(unsigned short nKey)
{
    for (int i = 0; i < 35; ++i)
    {
        if (g_0000000141901920[i].key == nKey)
            return g_0000000141901920[i].bit;
    }
    return 0;
}
__forceinline QuestRecord* GetRecord_140307C20(D2UnitStrc* pUnit, Game* pGame)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type == 0);
    return pUnit->player->quests[pGame->difficulty];
}
__forceinline int GetState_140307C20(D2UnitStrc* pUnit, Game* pGame, unsigned short nKey)
{
    QuestRecord* pRecord = GetRecord_140307C20(pUnit, pGame);
    int nBit = GetBit_140307C20(nKey);
    return TestBit_140307C20(pRecord->bytes->data, nBit);
}
__forceinline void ClearState_140307C20(D2UnitStrc* pUnit, Game* pGame, unsigned short nKey)
{
    QuestRecord* pRecord = GetRecord_140307C20(pUnit, pGame);
    int nBit = GetBit_140307C20(nKey);
    ClearBit_140307C20(pRecord->bytes->data, nBit);
}

// A client asks to clear the quest bit that belongs to a unit's class: 0 when it was set and is cleared now, else 1.
// 0x0000000140307C20
int sub_0000000140307C20(Game* pGame, D2UnitStrc* pPlayer, const Packet_140307C20* pPacket, int nPacketSize)
{
    D2_ASSERT(nPacketSize == sizeof(Packet_140307C20));
    Packet_140307C20 tPacket = *pPacket;
    D2UnitStrc* pUnit = sub_0000000140377F60(pPlayer, tPacket.nUnitId);
    if (!pUnit)
        return 1;
    unsigned short nKey = (unsigned short)pUnit->classId;
    if (!GetBit_140307C20(nKey))
        return 1;
    if (!GetState_140307C20(pPlayer, pGame, nKey))
        return 1;
    ClearState_140307C20(pPlayer, pGame, nKey);
    return 0;
}
