// Based on Iblis-Codex WAYPOINTS_FreeWaypointData (Source/D2Common/Waypoint/Waypoint.cpp).
#include "D2Assert.h"

struct D2WaypointDataStrc
{
    unsigned short nFlags[12];
};

struct D2AllocatorStrc
{
    virtual void Fn00();
    virtual void Fn08();
    virtual void Fn10();
    virtual void Fn18();
    virtual void Free(void* pMemory);
};

void sub_0000000140A20BB0();                    // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();        // 0x0000000140A20C80

static void WAYPOINTS_ValidateWaypointData(D2WaypointDataStrc* pData)
{
    if (pData->nFlags[0] != 0x102)
    {
        if (pData->nFlags[0] == 0 || pData->nFlags[0] == 0x101)
        {
            pData->nFlags[0] = 0x102;
        }
        else
        {
#line 279 "D2Common\\src\\WayPoint\\Waypoint.cpp"
            D2_ASSERT(false);
        }
    }
}

// 0x00000001403D6760
void WAYPOINTS_FreeWaypointData(D2WaypointDataStrc* pData)
{
    WAYPOINTS_ValidateWaypointData(pData);
    sub_0000000140A20BB0();
    sub_0000000140A20C80()->Free(pData);
}
