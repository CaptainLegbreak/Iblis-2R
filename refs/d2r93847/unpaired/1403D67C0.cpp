// 0x00000001403D67C0  WAYPOINTS_CopyAndValidateWaypointData
// From Iblis-Codex (Source/D2Common/Waypoint/Waypoint.cpp, 1.14d 0x00661030): copy, reset an invalid record, then
// set the first waypoint's bit. mxl2012-d2r lists it with the waypoint record helpers.
#include "D2Assert.h"

typedef unsigned long long size_t;
extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);
#pragma intrinsic(memset)

struct D2WaypointBitStrc
{
    unsigned short nIndex;
    unsigned short nMask;
};
struct D2WaypointDataStrc
{
    unsigned short nFlags[8];
};

extern "C" D2WaypointBitStrc gaWaypointBits[];   // 0x0000000142389010

static inline void WAYPOINTS_SetWaypointBit(D2WaypointDataStrc* pData, unsigned short nField)
{
    pData->nFlags[gaWaypointBits[nField].nIndex] |= gaWaypointBits[nField].nMask;
}

// 0x00000001403D67C0
void WAYPOINTS_CopyAndValidateWaypointData(D2WaypointDataStrc* pDestination, D2WaypointDataStrc* pSource)
{
    *pDestination = *pSource;

    if (pDestination->nFlags[0] != 0x102)
    {
#line 279 "D2Common\\src\\WayPoint\\Waypoint.cpp"
        D2_ASSERT(pDestination->nFlags[0] == 0 || pDestination->nFlags[0] == 0x101);
        pDestination->nFlags[0] = 0x102;
        memset(pDestination, 0, sizeof(D2WaypointDataStrc));
    }

    WAYPOINTS_SetWaypointBit(pDestination, 0);
}
