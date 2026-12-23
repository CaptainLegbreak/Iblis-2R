#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct PlayerData_140353560
{
    char unk0x00[0xF0];
    D2UnitStrc* pBound;                     // 0xF0
    int nOwnerId;                           // 0xF8
};
struct D2UnitStrc
{
    int type, classId, id, mode;
    PlayerData_140353560* pPlayerData;      // 0x010
    char unk0x018[0x38 - 0x18];
    void* p038;                             // 0x038
    char unk0x040[0x160 - 0x40];
    D2UnitStrc* pRoomNext;                  // 0x160
    char unk0x168[0x2A8 - 0x168];
    D2UnitStrc* pBoundUnit;                 // 0x2A8, on the bound object
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
D2UnitStrc* sub_00000001403C3C30(D2UnitStrc* pUnit, int nUnitId);   // 0x00000001403C3C30
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Object_14026CAF0;
void sub_000000014026CAF0(Object_14026CAF0* pObject);   // 0x000000014026CAF0
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0

#pragma pack(push, 1)
struct Packet_140353560
{
    unsigned char nHeader;                  // 0x00
    int nUnitId;                            // 0x01
};
#pragma pack(pop)

// Counts the players near the unit that are bound to it.
__forceinline unsigned long long CountBound_140353560(D2UnitStrc* pUnit)
{
    unsigned long long nCount = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nNear = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppNear = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNear; ++i)
    {
        D2ActiveRoomStrc* pNear = ppNear[i];
        D2_ASSERT(pNear);
        for (D2UnitStrc* p = pNear->pUnitFirst; p; p = p->pRoomNext)
        {
            if (p->type == 0)
            {
                PlayerData_140353560* pData = p->pPlayerData;
                if (pData->pBound && pData->pBound->pBoundUnit == p && pData->nOwnerId == pUnit->id)
                    ++nCount;
            }
        }
    }
    return nCount;
}

// A client asks to be done with a unit: when no player near it is bound to it any more, drops what it holds and
// sends it off again after 25 frames.
// 0x0000000140353560
int sub_0000000140353560(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_140353560* pPacket, int nPacketSize)
{
    D2_ASSERT(nPacketSize == sizeof(Packet_140353560));
    Packet_140353560 tPacket = *pPacket;
    D2UnitStrc* pUnit = sub_00000001403C3C30(pPlayer, tPacket.nUnitId);
    if (!pUnit)
        return 1;
    if (!CountBound_140353560(pUnit))
    {
        D2_ASSERT(pUnit->type != 5);
        if (pUnit->p038)
            sub_000000014026CAF0((Object_14026CAF0*)pUnit->p038);
        sub_000000014042C5B0(pGame, pUnit, 25);
    }
    return 0;
}
