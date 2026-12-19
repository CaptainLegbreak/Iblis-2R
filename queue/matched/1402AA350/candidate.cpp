#include "D2Assert.h"
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2PackedCoordinates { unsigned int nX; unsigned int nY; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; };
struct D2DynamicPathStrc { D2PackedCoordinates current; D2PackedCoordinates target; char unknown[0x20-0x10]; D2ActiveRoomStrc* pRoom; D2ActiveRoomStrc* pPreviousRoom; char gap[4]; unsigned int nClear; char gap38[8]; D2UnitStrc* pUnit; unsigned int nFlags; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; };
extern const D2PackedCoordinates g_0000000141638EF8; // 0x0000000141638EF8
void sub_00000001402AA400(D2UnitStrc* pUnit); // 0x00000001402AA400
// 0x00000001402AA350
void sub_00000001402AA350(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2: case 4: case 5:
    {
        D2StaticPathStrc* pPath=pUnit->pStaticPath;
        if (pPath->pRoom) sub_00000001402AA400(pUnit);
        pPath->pRoom=nullptr;
        break;
    }
    default:
    {
        D2DynamicPathStrc* pPath=pUnit->pDynamicPath;
        const D2PackedCoordinates resetCoordinates = g_0000000141638EF8;
        pPath->current=resetCoordinates;
        pPath->target=resetCoordinates;
        pPath->nClear=0;
        if (pPath->pRoom)
        {
            pPath->pPreviousRoom=pPath->pRoom;
            sub_00000001402AA400(pPath->pUnit);
            pPath->nFlags |= 2;
        }
        break;
    }
    }
}
