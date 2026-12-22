#include <intrin.h>
// Calls a function for each unit in the rooms around a living unit that have players in them and are not in a town, until
// it returns something.
#include "D2Assert.h"
struct D2GameStrc;
struct Level_140414850
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct DrlgRoom_140414850
{
    char unk0x00[0x90];
    Level_140414850* pLevel;                // 0x90
};
struct D2UnitStrc;
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRooms;             // 0x00
    char unk0x08[0x10];
    DrlgRoom_140414850* pDrlgRoom;          // 0x18
    char unk0x20[0x20];
    unsigned int nRooms;                    // 0x40
    char unk0x44[0x24];
    void** ppClients;                       // 0x68
    unsigned long long nClients;            // 0x70
    char unk0x78[0x30];
    D2UnitStrc* pFirstUnit;                 // 0xA8
};
struct D2UnitStrc
{
    int type;                               // 0x000
    char unk0x004[0x8];
    int mode;                               // 0x00C
    char unk0x010[0x114];
    unsigned int flags;                     // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x34];
    D2UnitStrc* pNext;                      // 0x160
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
typedef void* (*Callback_140414850)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther, void* pContext);

static __forceinline bool UNITS_IsDead(D2UnitStrc* pUnit, int nType)
{
    switch (nType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}
static __forceinline bool IsTown(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}
static __forceinline bool IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    return IsTown(pRoom->pDrlgRoom->pLevel->nLevelId);
}
static __forceinline unsigned long long GetClientCount(D2ActiveRoomStrc* pRoom)
{
    void** pp = pRoom->ppClients;
    const unsigned long long n = pRoom->nClients;
    for (void** pEnd = pp + n; pp != pEnd; ++pp)
        D2_ASSERT(*pp);
    return n;
}
static __forceinline bool IsEmpty(D2ActiveRoomStrc* pRoom)
{
    void** pBegin = pRoom->ppClients;
    void** pEnd = pBegin + pRoom->nClients;
    for (void** p = pBegin; p != pEnd; ++p)
        D2_ASSERT(*p);
    return pBegin == pEnd;
}
static __forceinline D2UnitStrc* GetNext(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pNext;
}

// 0x0000000140414850
void* sub_0000000140414850(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, Callback_140414850 pfnCallback)
{
    if (!pUnit)
        return nullptr;
    const int nType = pUnit->type;
    if (nType != 0)
    {
        if (nType != 1)
            return nullptr;
        if (pUnit->flags & 0x10000)
            return nullptr;
    }
    _ReadWriteBarrier();
    if (UNITS_IsDead(pUnit, nType))
        return nullptr;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return nullptr;
    const unsigned int nRooms = pRoom->nRooms;
    D2ActiveRoomStrc** ppRooms = pRoom->ppRooms;
    for (unsigned int i = 0; i < nRooms; ++i)
    {
        D2ActiveRoomStrc* pNear = ppRooms[i];
        if (IsRoomInTown(pNear))
            continue;
        if (IsEmpty(pNear))
            continue;
        for (D2UnitStrc* pOther = pNear->pFirstUnit; pOther; pOther = GetNext(pOther))
        {
            if (void* pResult = pfnCallback(pGame, pUnit, pOther, pContext))
                return pResult;
        }
    }
    return nullptr;
}
