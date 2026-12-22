#include "D2Assert.h"
extern "C" int abs(int);
#pragma intrinsic(abs)
struct D2DynamicPathStrc {
    unsigned short fractionX, x, fractionY, y;
};
struct D2UnitStrc {
    int dwUnitType;
    unsigned char reserved[52];
    D2DynamicPathStrc* path;
};
// 0x140413400
unsigned int sub_0000000140413400(D2UnitStrc* unit, int x, int y)
{
    D2_ASSERT(unit);
    D2_ASSERT(unit->dwUnitType != 5);
    D2_ASSERT(unit->path);
    int dx = abs(unit->path->x - x);
    int dy = abs(unit->path->y - y);


    return dx > dy ? (2 * dx + dy) / 2 : (2 * dy + dx) / 2;
}



