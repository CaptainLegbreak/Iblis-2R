// 0x00000001403D6820  WAYPOINTS_ValidateAndCopyWaypointData
// From Iblis-Codex (Source/D2Common/Waypoint/Waypoint.cpp, 1.14d 0x006610B0). D2R's validation asserts and leaves
// an invalid record as it is (1.14d halted). mxl2012-d2r lists it with the waypoint record helpers.
#include "D2Assert.h"

struct D2WaypointDataStrc
{
    unsigned short nFlags[8];
};

static inline void WAYPOINTS_ValidateWaypointData(D2WaypointDataStrc* pData)
{
    if (pData->nFlags[0] != 0x102)
    {
        if (pData->nFlags[0] != 0 && pData->nFlags[0] != 0x101)
        {
#line 279 "D2Common\\src\\WayPoint\\Waypoint.cpp"
            D2_ASSERT(pData->nFlags[0] == 0 || pData->nFlags[0] == 0x101);
            return;
        }
        pData->nFlags[0] = 0x102;
    }
}

// 0x00000001403D6820
void WAYPOINTS_ValidateAndCopyWaypointData(D2WaypointDataStrc* pSource, D2WaypointDataStrc* pDestination)
{
    WAYPOINTS_ValidateWaypointData(pSource);
    *pDestination = *pSource;
}
