// 0x00000001403D6930  D2Common\src\WayPoint\Waypoint.cpp
// From Iblis-Codex's WAYPOINTS_IsActivated (1.14d 0x00660E50, Source/D2Common/Waypoint/Waypoint.cpp).
// D2R refuses an out-of-range field after asserting it.
#include "D2Assert.h"

struct D2WaypointBitStrc;
struct D2WaypointDataStrc;

struct D2WaypointBitStrc
{
    unsigned short nIndex;
    unsigned short nMask;
};
struct D2WaypointDataStrc
{
    unsigned short nFlags[8];
};


extern "C" int gnWaypointBits;   // 0x00000001423891D0
extern "C" D2WaypointBitStrc gaWaypointBits[];   // 0x0000000142389010


// 0x00000001403D6930
int WAYPOINTS_IsActivated(D2WaypointDataStrc* pData, unsigned short wField)
{
#line 226 "D2Common\\src\\WayPoint\\Waypoint.cpp"
    D2_ASSERT(pData);
#line 227 "D2Common\\src\\WayPoint\\Waypoint.cpp"
    D2_ASSERT(gnWaypointBits == 112);
    if (wField >= 112)
    {
#line 230 "D2Common\\src\\WayPoint\\Waypoint.cpp"
        D2_ASSERT(wField < 112);
        return 0;
    }

    return pData->nFlags[gaWaypointBits[wField].nIndex] & gaWaypointBits[wField].nMask;
}
