#include "D2Assert.h"
struct D2UnitStrc;
struct Path_140226140
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short nY;                      // 0x06
    char pad08[8];
    unsigned short nLastX;                  // 0x10
    unsigned short nLastY;                  // 0x12
    char pad14[0x4C - 0x14];
    int nStuck;                             // 0x4C
    char pad50[0x70 - 0x50];
    D2UnitStrc* pTarget;                    // 0x70
    char pad78[0xBF - 0x78];
    unsigned char nDistance;                // 0xBF
};
struct Unit_1402460F0
{
    int dwUnitType;                         // 0x00
    char pad04[0x34];
    Path_140226140* pPath;                         // 0x38
    char pad40[0xE4];
    unsigned int dwFlagEx;                     // 0x124
    unsigned int secondaryFlags;            // 0x128
};
int sub_00000001402817F0(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402817F0
int sub_00000001402460F0(Unit_1402460F0* pUnit, int bTarget);   // 0x00000001402460F0
struct Unit;
void UNITS_ChangeAnimMode(Unit*, int);   // 0x0000000140238380
inline Path_140226140* GetPath_140226140(Unit_1402460F0* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
inline D2UnitStrc* GetTarget_140226140(Unit_1402460F0* pUnit)
{
    Path_140226140* pPath = GetPath_140226140(pUnit);
    return !pPath ? nullptr : pPath->pTarget;
}
inline void Go_140226140(Unit_1402460F0* pUnit)
{
    Path_140226140* pPath = GetPath_140226140(pUnit);
    if (!pPath)
        return;
    if (pPath->pTarget && sub_00000001402817F0(pPath->pTarget, reinterpret_cast<D2UnitStrc*>(pUnit)) <= pPath->nDistance)
        return;
    if (pPath->nX == pPath->nLastX && pPath->nY == pPath->nLastY)
        return;
    if (sub_00000001402460F0(pUnit, GetTarget_140226140(pUnit) != nullptr))
        UNITS_ChangeAnimMode(reinterpret_cast<Unit*>(pUnit), 2);
}

// A unit that stood still for two calls is set walking again, unless it is where it goes.
// 0x0000000140226140
void sub_0000000140226140(Unit_1402460F0* pUnit)
{
    if (!pUnit)
        return;
    if ((pUnit->dwFlagEx & 0x200000) || !(pUnit->secondaryFlags & 0x2000))
        return;
    Path_140226140* pPath = GetPath_140226140(pUnit);
    D2_ASSERT(pPath);
    ++pPath->nStuck;
    if (pPath->nStuck <= 1)
        return;
    pPath->nStuck = 0;
    Go_140226140(pUnit);
}
