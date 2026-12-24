// Resets a unit's path to the centre of its current subtile: a player (type 1) not told to keep its state is
// re-moded and its path re-flagged first; anyone else re-checks its collision box. Then the path is snapped.
#include "D2Assert.h"
#include <intrin.h>

struct D2DynamicPathStrc;
struct Room;
struct Path
{
    union { unsigned dwPrecisionX; struct { unsigned short wOffsetX; unsigned short wPosX; }; };   // 0x00
    union { unsigned dwPrecisionY; struct { unsigned short wOffsetY; unsigned short wPosY; }; };   // 0x04
    char pad08[0x18];
    Room* pRoom;                        // 0x20
    char pad28[0x34];
    int nMode;                          // 0x5C
};
typedef __m128i Box;
struct Point { unsigned x, y; };
struct sub_000000014042A0E0Unit
{
    int nType;                          // 0x00
    char pad04[0x34];
    Path* pPath;                        // 0x38
};
struct Object_00000001402258C0;
struct D2UnitStrc;

void sub_0000000140223CB0(Object_00000001402258C0* pObject, int nMode);   // 0x0000000140223CB0
void sub_0000000140225D80(D2DynamicPathStrc*, int);                       // 0x0000000140225D80
void sub_0000000140223A00(D2UnitStrc*);                                   // 0x0000000140223A00
void sub_00000001402258C0(Object_00000001402258C0* pObject);              // 0x00000001402258C0
void sub_00000001402638A0(Room* pRoom, Box* pBoundingBox, int nMask);     // 0x00000001402638A0
// iblis: differs the box is a plain __m128i here (as in 0x140264680); declared as a struct it gets a /GS cookie the original lacks
void sub_0000000140244BB0(Path*, Point, int);                             // 0x0000000140244BB0

inline Path* GetPath_140225930(sub_000000014042A0E0Unit* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nType != 5);
    return pUnit->pPath;
}

// 0x0000000140225930
void sub_0000000140225930(sub_000000014042A0E0Unit* pUnit, int bKeep)
{
    Path* pPath = GetPath_140225930(pUnit);
    if (!bKeep && pUnit->nType == 1)
    {
        sub_0000000140223CB0(reinterpret_cast<Object_00000001402258C0*>(pUnit), pUnit->nType);
        GetPath_140225930(pUnit)->nMode = 5;
        sub_0000000140225D80(reinterpret_cast<D2DynamicPathStrc*>(pPath), 0x8000);
        sub_0000000140223A00(reinterpret_cast<D2UnitStrc*>(pUnit));
    }
    else
    {
        sub_00000001402258C0(reinterpret_cast<Object_00000001402258C0*>(pUnit));
        Box tBox;
        tBox.m128i_i32[0] = pPath->wPosX - 1;
        tBox.m128i_i32[2] = pPath->wPosX + 1;
        tBox.m128i_i32[1] = pPath->wPosY - 1;
        tBox.m128i_i32[3] = pPath->wPosY + 1;
        sub_00000001402638A0(pPath->pRoom, &tBox, 0x8000);
    }
    Point tPoint;
    tPoint.x = (pPath->dwPrecisionX & 0xFFFF0000) + 0x8000;
    tPoint.y = (pPath->dwPrecisionY & 0xFFFF0000) + 0x8000;
    sub_0000000140244BB0(pPath, tPoint, 0);
}
