#include "D2Assert.h"

struct Position {
    int x;
    int y;
};

struct D2DynamicPathStrc {
    unsigned short xFraction;
    unsigned short x;
    unsigned short yFraction;
    unsigned short y;
};

struct StaticPath {
    unsigned char reserved[16];
    Position position;
};

struct Unit {
    int type;
    unsigned char reserved[52];
    D2DynamicPathStrc* pDynamicPath;
};

// 0x14027E6D0
void UNITS_GetPosition(Unit* unit, Position* output)
{
    D2_ASSERT(unit);
    D2_ASSERT(output);
    switch (unit->type) {
    case 2:
    case 4:
    case 5:
        *output = reinterpret_cast<const StaticPath*>(unit->pDynamicPath)->position;
        return;
    }
    if (unit->pDynamicPath) {
        output->x = unit->pDynamicPath->x;
        D2_ASSERT(unit->pDynamicPath);
        output->y = unit->pDynamicPath->y;
    } else {
        output->x = 0;
        output->y = 0;
    }
}


