// iblis: std:c++17
#include "D2Assert.h"
struct Path { char pad00[2]; unsigned short wX; char pad04[2]; unsigned short wY; };
struct StaticPath { char pad00[0x10]; int nX, nY; };
struct Unit { int dwUnitType; char pad04[0x34]; union { Path* pPath; StaticPath* pStaticPath; }; };
struct Coords { int nX, nY; };
struct Spec { union { Coords tPoint; struct { int nX, nY; }; }; unsigned char nFormat; };

inline int X(Unit* u)
{
    switch (u->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return u->pStaticPath->nX;
    default:
        if (u->pPath)
            return u->pPath->wX;
        return 0;
    }
}
inline int Y(Unit* u)
{
    switch (u->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return u->pStaticPath->nY;
    default:
        if (u->pPath)
            return u->pPath->wY;
        return 0;
    }
}

// The place a specification names: its own coordinates (format 1) or those of the unit it was resolved to (format 2).
// 0x00000001402DBD70
Coords sub_00000001402DBD70(const Spec* pSpec, Unit* pUnit)
{
    Coords tCoords = { 0, 0 };
    switch (pSpec->nFormat)
    {
    case 1:
        tCoords = Coords{ pSpec->nX, pSpec->nY };
        break;
    case 2:
        tCoords = Coords{ X(pUnit), Y(pUnit) };
        break;
    }
    return tCoords;
}
