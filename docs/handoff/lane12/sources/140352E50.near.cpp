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
extern QuestMap g_00000001419F0990[35];   // 0x00000001419F0990
extern int g_dwBitMasks[];   // 0x000000014165ABB0
extern int g_dwInvBitMasks[];   // 0x000000014165AC60
D2UnitStrc* sub_00000001403C3C30(D2UnitStrc* pUnit, int nUnitId);   // 0x00000001403C3C30

#pragma pack(push, 1)
struct Packet_140352E50
{
    unsigned char nHeader;                  // 0x00
    int nUnitId;                            // 0x01
};
#pragma pack(pop)

__forceinline int TestBit_140352E50(unsigned char* pBits, int nBit) { return pBits[nBit >> 3] & g_dwBitMasks[nBit & 7]; }
__forceinline void ClearBit_140352E50(unsigned char* pBits, int nBit) { pBits[nBit >> 3] &= g_dwInvBitMasks[nBit & 7]; }
// The place of a unit class's bit in the quest record; 0 when it has none.
__forceinline int GetBit_140352E50(unsigned short nKey)
{
    for (int i = 0; i < 35; ++i)
    {
        if (g_00000001419F0990[i].key == nKey)
            return g_00000001419F0990[i].bit;
    }
    return 0;
}
__forceinline QuestRecord* GetRecord_140352E50(D2UnitStrc* pUnit, Game* pGame)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->type == 0);
    return pUnit->player->quests[pGame->difficulty];
}
__forceinline int GetState_140352E50(D2UnitStrc* pUnit, Game* pGame, unsigned short nKey)
{
    QuestRecord* pRecord = GetRecord_140352E50(pUnit, pGame);
    int nBit = GetBit_140352E50(nKey);
    return TestBit_140352E50(pRecord->bytes->data, nBit);
}
__forceinline void ClearState_140352E50(D2UnitStrc* pUnit, Game* pGame, unsigned short nKey)
{
    QuestRecord* pRecord = GetRecord_140352E50(pUnit, pGame);
    int nBit = GetBit_140352E50(nKey);
    ClearBit_140352E50(pRecord->bytes->data, nBit);
}

// A client asks to clear the quest bit that belongs to a unit's class: 0 when it was set and is cleared now, else 1.
// 0x0000000140352E50
int sub_0000000140352E50(Game* pGame, D2UnitStrc* pPlayer, const Packet_140352E50* pPacket, int nPacketSize)
{
    D2_ASSERT(nPacketSize == sizeof(Packet_140352E50));
    Packet_140352E50 tPacket = *pPacket;
    D2UnitStrc* pUnit = sub_00000001403C3C30(pPlayer, tPacket.nUnitId);
    if (!pUnit)
        return 1;
    unsigned short nKey = (unsigned short)pUnit->classId;
    if (!GetBit_140352E50(nKey))
        return 1;
    if (!GetState_140352E50(pPlayer, pGame, nKey))
        return 1;
    ClearState_140352E50(pPlayer, pGame, nKey);
    return 0;
}
