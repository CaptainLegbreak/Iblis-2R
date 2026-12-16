#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2UnitStrc;

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

struct RoomList_140408200
{
    D2ActiveRoomStrc** ppRooms;             // 0x00
    char pad0x08[0x38];
    unsigned int nRooms;                    // 0x40
};

struct Owner_140408200
{
    char pad0x000[0x2F0];
    RoomList_140408200* pRoomList;          // 0x2F0
};

// 0x0000000140408200
bool sub_0000000140408200(Owner_140408200* pOwner, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc** ppBegin = nullptr;
    unsigned int nCount = 0;

    D2_ASSERT(pOwner);

    if (RoomList_140408200* pList = pOwner->pRoomList)
    {
        nCount = pList->nRooms;
        ppBegin = pList->ppRooms;
    }

    for (D2ActiveRoomStrc** pp = ppBegin; pp != ppBegin + nCount; ++pp)
    {
        D2ActiveRoomStrc* pRoom = *pp;
        if (pRoom == UNITS_GetRoom(pUnit))
            return true;
    }
    return false;
}
