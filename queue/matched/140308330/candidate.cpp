#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct PlayerData_140308330
{
    char unk0x00[0xF0];
    D2UnitStrc* pBound;                     // 0xF0
    int nOwnerId;                           // 0xF8
};
struct D2UnitStrc
{
    int type, classId, id, mode;
    PlayerData_140308330* pPlayerData;      // 0x010
    char unk0x018[0x38 - 0x18];
    void* p038;                             // 0x038
    char unk0x040[0x160 - 0x40];
    D2UnitStrc* pRoomNext;                  // 0x160
    char unk0x168[0x278 - 0x168];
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
D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct Object_140225C70;
void sub_0000000140225C70(Object_140225C70* pObject);   // 0x0000000140225C70
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0

#pragma pack(push, 1)
struct Packet_140308330
{
    unsigned char nHeader;                  // 0x00
    int nUnitId;                            // 0x01
};
#pragma pack(pop)

// Counts the players near the unit that are bound to it.
__forceinline unsigned long long CountBound_140308330(D2UnitStrc* pUnit)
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
                PlayerData_140308330* pData = p->pPlayerData;
                if (pData->pBound && pData->pBound->pBoundUnit == p && pData->nOwnerId == pUnit->id)
                    ++nCount;
            }
        }
    }
    return nCount;
}

// A client asks to be done with a unit: when no player near it is bound to it any more, drops what it holds and
// sends it off again after 25 frames.
// 0x0000000140308330
int sub_0000000140308330(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_140308330* pPacket, int nPacketSize)
{
    D2_ASSERT(nPacketSize == sizeof(Packet_140308330));
    Packet_140308330 tPacket = *pPacket;
    D2UnitStrc* pUnit = sub_0000000140377F60(pPlayer, tPacket.nUnitId);
    if (!pUnit)
        return 1;
    if (!CountBound_140308330(pUnit))
    {
        D2_ASSERT(pUnit->type != 5);
        if (pUnit->p038)
            sub_0000000140225C70((Object_140225C70*)pUnit->p038);
        sub_00000001403D47E0(pGame, pUnit, 25);
    }
    return 0;
}
