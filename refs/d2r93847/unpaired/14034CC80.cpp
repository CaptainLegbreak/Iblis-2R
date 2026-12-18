// 0x000000014034CC80  D2Common\src\Units\Units.cpp
// From D2MOO's UNITS_ResetRoom (1.14d 0x00620B50); D2R also clears a byte of players and monsters.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;
};

struct D2UnitStrc
{
    int dwUnitType;
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2StaticPathStrc* pStaticPath;
    };
    char _unk0x40[0x79];
    unsigned char nUnk0xB9;
    char _unk0xBA[0x6E];
    unsigned int dwFlags;
};

void PATH_SetRoom(D2DynamicPathStrc* pDynamicPath, D2ActiveRoomStrc* pRoom);   // 0x0000000140342A30

// 0x000000014034CC80
void UNITS_ResetRoom(D2UnitStrc* pUnit)
{
#line 2143 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);

    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pUnit->pStaticPath->pRoom = nullptr;
        break;

    case 0:
    case 1:
        if (!(pUnit->dwFlags & 0x4000000))
            pUnit->nUnk0xB9 = 0;
        // fall through
    default:
        if (pUnit->pDynamicPath)
            PATH_SetRoom(pUnit->pDynamicPath, nullptr);
        break;
    }
}
