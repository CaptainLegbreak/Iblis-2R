#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
};

struct Target_14035EB80
{
    int nId;                                // 0x000
    char unk0x004[0x29C - 0x004];
    int type;                               // 0x29C
    int id;                                 // 0x2A0
    char unk0x2A4[4];
    D2UnitStrc* unit;                       // 0x2A8
    char unk0x2B0[0x30];
    D2GameStrc* pSession;                   // 0x2E0
    char unk0x2E8[0x510 - 0x2E8];
    unsigned int flags;                     // 0x510
};

struct StringRange_14035EB80
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0

struct RemovedUnit_140337270
{
    int nUnitType;                          // 0x00
    int nUnitId;                            // 0x04
    RemovedUnit_140337270* pNext;           // 0x08
};

struct D2ActiveRoomStrc
{
    char unk0x000[0x28];
    RemovedUnit_140337270* pRemoved;        // 0x028
};

struct RoomList_140337270
{
    D2ActiveRoomStrc** ppRooms;             // 0x00
    char unk0x08[0x40 - 0x08];
    unsigned int nRooms;                    // 0x40
};

#pragma pack(push, 1)
struct Packet_140337270
{
    uint8_t nHeader;                        // 0x00
    uint8_t nUnitType;                      // 0x01
    int nUnitId;                            // 0x02
};
#pragma pack(pop)

inline void SendRemove(Target_14035EB80* pTarget, int nUnitType, int nUnitId)
{
    Packet_140337270 tPacket;
    tPacket.nHeader = 0x0A;
    tPacket.nUnitType = nUnitType;
    tPacket.nUnitId = nUnitId;
    sub_000000014035FA10(pTarget);
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}

inline D2UnitStrc* GetPlayer(Target_14035EB80* pTarget)
{
    D2_ASSERT(pTarget);
    if (pTarget->flags & 1)
        return pTarget->unit;
    if (!pTarget->unit)
        return nullptr;
    D2UnitStrc* pUnit = sub_00000001403772D0(pTarget->pSession, pTarget->type, pTarget->id);
    if (!pUnit)
        pTarget->unit = nullptr;
    return pUnit;
}

// Tells a client about every unit that has left one of the rooms, other than the client's own player.
// 0x0000000140337270
void sub_0000000140337270(RoomList_140337270* pList, Target_14035EB80* pTarget)
{
    D2_ASSERT(pList);
    D2ActiveRoomStrc** ppRooms = pList->ppRooms;
    const unsigned int nRooms = pList->nRooms;
    D2UnitStrc* pPlayer = GetPlayer(pTarget);
    D2_ASSERT(pPlayer);
    const int nPlayerType = pPlayer->dwUnitType;
    const int nPlayerId = pPlayer->dwUnitId;
    for (int i = 0; static_cast<unsigned int>(i) < nRooms; ++i)
    {
        D2ActiveRoomStrc* pRoom = ppRooms[i & 0xFFFFFFFFull];
        D2_ASSERT(pRoom);
        for (RemovedUnit_140337270* p = pRoom->pRemoved; p; p = p->pNext)
        {
            if (p->nUnitType == nPlayerType && p->nUnitId == nPlayerId)
                continue;
            D2_ASSERT(static_cast<uint8_t>(p->nUnitType) != 3);
            SendRemove(pTarget, p->nUnitType, p->nUnitId);
        }
    }
}
