// Tests the line from one unit to another, both with their sizes, against the collision mask.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned dwClassId;                     // 0x04
    char prePath[0x30];
    void* path;                             // 0x38
    char pad[0x138];
    int cachedType;                         // 0x178
    unsigned cachedKind;                    // 0x17C
    int width;                              // 0x180
    int height;                             // 0x184
};
int sub_000000014027E550(D2UnitStrc* pUnit);   // 0x000000014027E550
int sub_000000014027E600(D2UnitStrc* pUnit);   // 0x000000014027E600
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int sub_0000000140282CA0(int nX, int nY, int nSize, int nEndX, int nEndY, int nEndSize, D2ActiveRoomStrc* pRoom, int nMask);   // 0x0000000140282CA0

// The unit's size is kept with the type and class it was read for.
inline void UpdateSize(D2UnitStrc* pUnit)
{
    if (pUnit->cachedType != pUnit->dwUnitType || pUnit->cachedKind != pUnit->dwClassId)
    {
        pUnit->cachedType = pUnit->dwUnitType;
        pUnit->cachedKind = pUnit->dwClassId;
        pUnit->width = sub_000000014027E550(pUnit);
        pUnit->height = sub_000000014027E600(pUnit);
    }
}
inline int GetSizeX(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    UpdateSize(pUnit);
    return pUnit->width;
}
inline int GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return *(int*)((char*)pUnit->path + 0x10);
    default:
        if (pUnit->path)
            return *(unsigned short*)((char*)pUnit->path + 2);
        return 0;
    }
}
inline int GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return *(int*)((char*)pUnit->path + 0x14);
    default:
        if (pUnit->path)
            return *(unsigned short*)((char*)pUnit->path + 6);
        return 0;
    }
}

// Tests the line from one unit to another, both with their sizes, against the collision mask.
// 0x0000000140282EB0
int sub_0000000140282EB0(D2UnitStrc* pFrom, D2UnitStrc* pTo, int nMask)
{
    D2_ASSERT(pFrom);
    D2_ASSERT(pTo);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pFrom);
    if (!pRoom)
        return 0;
    int nX = GetX(pFrom);
    int nY = GetY(pFrom);
    int nSize = GetSizeX(pFrom);
    int nEndX = GetX(pTo);
    int nEndY = GetY(pTo);
    int nEndSize = GetSizeX(pTo);
    return sub_0000000140282CA0(nX, nY, nSize, nEndX, nEndY, nEndSize, pRoom, nMask);
}
