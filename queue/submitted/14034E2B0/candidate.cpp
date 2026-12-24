// Client packet: the player uses an object near them (packet byte 1 = 2, object id at +4, message at +2). The
// object has to be within 50 of the player unless the message is 0x4EC9.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char unk0x0C[0x160 - 0x0C];
    D2UnitStrc* pRoomNext;                  // 0x160
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};
#pragma pack(push, 1)
struct D2GSPacketCltUseObject
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned short nMessage;                // 0x02
    int nUnitId;                            // 0x04
};
#pragma pack(pop)

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_00000001402CACE0(D2UnitStrc* pFirst, D2UnitStrc* pSecond);   // 0x00000001402CACE0
bool sub_0000000140365B70(D2GameStrc* pGame, D2UnitStrc* pObject, D2UnitStrc* pPlayer, int nStringId);   // 0x0000000140365B70
void sub_0000000140367B80(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nNpcGUID, unsigned short nMessage);   // 0x0000000140367B80

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

inline D2UnitStrc* UNITS_GetRoomNext(D2UnitStrc* pUnit)
{
    return pUnit->pRoomNext;
}

inline D2UnitStrc* FindUnit(D2UnitStrc* pUnit, unsigned int nUnitType, const int& nUnitId)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRoomList = pRoom->ppRoomList;
    D2UnitStrc* pFound = nullptr;
    for (unsigned int i = 0; i < nRooms && !pFound; ++i)
    {
        D2_ASSERT(ppRoomList[i]);
        for (D2UnitStrc* p = ppRoomList[i]->pUnitFirst; p && !pFound; p = UNITS_GetRoomNext(p))
        {
            D2_ASSERT(p);
            if (p->dwUnitType == nUnitType && UNITS_GetUnitId(p) == nUnitId)
                pFound = p;
        }
    }
    return pFound;
}

// 0x000000014034E2B0
int sub_000000014034E2B0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2GSPacketCltUseObject* pPacket)
{
    if (pPacket->nUnitType != 2)
        return 1;
    D2UnitStrc* pObject = FindUnit(pPlayer, 2, pPacket->nUnitId);
    if (!pObject)
        return 1;
    const unsigned int nDistance = sub_00000001402CACE0(pObject, pPlayer);
    const unsigned short nMessage = pPacket->nMessage;
    if (nMessage != 0x4EC9 && nDistance > 50)
        return 1;
    if (!sub_0000000140365B70(pGame, pObject, pPlayer, nMessage))
        return 1;
    sub_0000000140367B80(pGame, pPlayer, -1, pPacket->nMessage);
    return 0;
}
