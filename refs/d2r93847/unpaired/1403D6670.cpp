// 0x00000001403D6670  WAYPOINTS_GetWaypointNoFromLevelId
// From Iblis-Codex (Source/D2Common/Waypoint/Waypoint.cpp, 1.14d 0x00660D90 region): D2R takes the data set first,
// narrows the levels count through Fog's NarrowCast and refuses level 0. mxl2012-d2r: "(version, level, u16* wp)
// level -> waypoint number (levels record +0xec, 0xff none)".
// iblis: std:c++17
#include "D2Assert.h"

struct D2DataTables
{
    char _unk0x00[0x1468];
    unsigned long long pField1468;                   // +0x1468
};

struct D2LevelsTxt
{
    char _unk0x00[0xEC];
    unsigned char nWaypoint;                         // +0xEC
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2LevelsTxt* DATATBLS_GetLevelsTxtRecord(unsigned char nDataFlag, int nLevelId);   // 0x000000014032C4A0

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x00000001403D6670
int WAYPOINTS_GetWaypointNoFromLevelId(unsigned char nDataFlag, int nLevelId, unsigned short* pWaypointNo)
{
    *pWaypointNo = 255;

    if (nLevelId < NarrowCast<int>(DATATBLS_GetDataTables(nDataFlag)->pField1468) && nLevelId > 0)
    {
        D2LevelsTxt* pLevelsTxtRecord = DATATBLS_GetLevelsTxtRecord(nDataFlag, nLevelId);
        if (pLevelsTxtRecord)
        {
            *pWaypointNo = pLevelsTxtRecord->nWaypoint;
            if (*pWaypointNo != 255)
            {
                return 1;
            }
        }
    }

    return 0;
}
