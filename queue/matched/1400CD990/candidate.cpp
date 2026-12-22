#include "D2Assert.h"

struct Point_1400CD990
{
    int nX;
    int nY;
};
struct Path_1400CD990
{
    Point_1400CD990 tPosition;              // 0x00: 16.16 fixed point
};
struct Room;
struct D2UnitStrc
{
    int dwUnitType;                          // 0x00
    char unk0x04[0x0C - 0x04];
    unsigned int mode ;                     // 0x0C
    char unk0x10[0x38 - 0x10];
    Path_1400CD990* pPath;                  // 0x38
    char unk0x40[0x124 - 0x40];
    unsigned int dwFlagEx;                    // 0x124
};
struct Unit_140075E70;
void sub_0000000140075E70(Unit_140075E70* pUnit, int bInitialize);   // 0x0000000140075E70
struct Path;
void sub_000000014028BBE0(Path* pPath, unsigned long long tPosition, Room* pRoom);   // 0x000000014028BBE0
// iblis: differs the point is passed as the eight bytes it takes in the register, and the third argument is a room
int sub_0000000140075CF0(D2UnitStrc* pUnit, int nUnused);   // 0x0000000140075CF0
struct sub_00000001400E7A30_Object;
void sub_00000001400E2A20(sub_00000001400E7A30_Object* pObject);   // 0x00000001400E2A20
void sub_00000001400CD890(D2UnitStrc* pUnit, int nValue);   // 0x00000001400CD890
void sub_0000000140143330(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x0000000140143330

inline Path_1400CD990* GetPath_1400CD990(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}

// Puts a live monster that is acting back to its neutral mode, on the middle of its tile.
// 0x00000001400CD990
void sub_00000001400CD990(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return;
    if (pUnit->mode >= 16 || pUnit->mode == 0 || pUnit->mode == 12)
        return;
    sub_0000000140075E70((Unit_140075E70*)pUnit, 0);
    Path_1400CD990* pPath = GetPath_1400CD990(pUnit);
    Point_1400CD990 tPosition;
    tPosition.nX = (pPath->tPosition.nX & 0xFFFF0000) + 0x8000;
    tPosition.nY = (pPath->tPosition.nY & 0xFFFF0000) + 0x8000;
    sub_000000014028BBE0((Path*)pPath, *(unsigned long long*)&tPosition, nullptr);
    pUnit->dwFlagEx &= ~0x40u;
    if (sub_0000000140075CF0(pUnit, 1))
    {
        sub_00000001400E2A20((sub_00000001400E7A30_Object*)pUnit);
        sub_00000001400CD890(pUnit, 1);
        sub_0000000140143330(pUnit, 1, 0);
    }
}
