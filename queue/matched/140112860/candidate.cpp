// Source by chat 2r-whbo (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Walks the units of every room near pUnit's room and returns the first non-null result of pfnCallback
// (pUnit, the room unit, pArg1, pArg2), or null.
#include "D2Assert.h"

struct D2UnitStrc
{
    char pad0x000[0x160];
    D2UnitStrc* pRoomNext;                  // 0x160
};

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char pad0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char pad0x44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

typedef D2UnitStrc* (*UnitCallback_140112860)(D2UnitStrc* pUnit, D2UnitStrc* pOther, void* pArg1, void* pArg2);

// 0x0000000140112860
D2UnitStrc* sub_0000000140112860(D2UnitStrc* pUnit, void* pArg1, void* pArg2, UnitCallback_140112860 pfnCallback)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return nullptr;
    unsigned int nNumRooms = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppRoomList = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNumRooms; ++i)
    {
        D2ActiveRoomStrc* pNear = ppRoomList[i];
        D2_ASSERT(pNear);
        for (D2UnitStrc* pOther = pNear->pUnitFirst; pOther; pOther = pOther->pRoomNext)
        {
            D2UnitStrc* pResult = pfnCallback(pUnit, pOther, pArg1, pArg2);
            if (pResult)
                return pResult;
            D2_ASSERT(pOther);
        }
    }
    return nullptr;
}
