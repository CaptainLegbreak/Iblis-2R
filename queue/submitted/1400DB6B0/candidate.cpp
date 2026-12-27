#include "D2Assert.h"
// Decides whether a request to act on a unit may go on, and keeps in a global which kind of request was the last one.
struct Unit_1400DB6B0;

struct Path_1400DB6B0
{
    char _unk0x00[0x50];
    int nType;                              // 0x50
};

struct Unit_1400DB6B0
{
    int nType;                              // 0x00
    char _unk0x04[0x8];
    unsigned int nMode;                     // 0x0C
    char _unk0x10[0x28];
    Path_1400DB6B0* pPath;                            // 0x38
};

struct Request_1400DB6B0
{
    unsigned int nFlags;                    // 0x00
    char _unk0x04[0x4];
    Unit_1400DB6B0* pUnit;                            // 0x08
    Unit_1400DB6B0* pTarget;                          // 0x10
};

extern int g_0000000141E792A0;   // 0x0000000141E792A0

inline int UnitGetType(const Unit_1400DB6B0* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->nType;
}

inline unsigned int UnitGetMode(const Unit_1400DB6B0* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->nMode;
}

inline const Path_1400DB6B0* UnitGetPath(const Unit_1400DB6B0* pUnit)
{
    D2_ASSERT(UnitGetType(pUnit) != 5);
    return pUnit->pPath;
}

inline int PathGetType(const Path_1400DB6B0* pPath)
{
    return pPath->nType;
}

// 0x00000001400DB6B0
int sub_00000001400DB6B0(const Request_1400DB6B0* pRequest)
{
    if (pRequest->nFlags & 0x10)
    {
        g_0000000141E792A0 = 0;
        return 0;
    }
    if (pRequest->nFlags & 4)
    {
        if (pRequest->pTarget)
            g_0000000141E792A0 = 2;
        else
            g_0000000141E792A0 = 1;
        return 1;
    }
    if (pRequest->nFlags & 8)
    {
        if (g_0000000141E792A0 == 0 && !(pRequest->nFlags & 0x200))
            return 0;
        if (pRequest->pTarget)
        {
            switch (UnitGetType(pRequest->pTarget))
            {
            case 0:
            case 1:
            case 5:
            {
                const unsigned int nMode = UnitGetMode(pRequest->pUnit);
                const Path_1400DB6B0* pPath = UnitGetPath(pRequest->pUnit);
                if (PathGetType(pPath) != 17 && (nMode == 2 || nMode == 3 || nMode == 6))
                    return 0;
                return 1;
            }
            }
            return 0;
        }
    }
    return 1;
}
