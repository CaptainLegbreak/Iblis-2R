#include "D2Assert.h"

struct PathPoint_1400F1060
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};

struct Path_1400F1060
{
    char pad00[0x10];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char pad14[0x34 - 0x14];
    int nPointCount;                        // 0x34
    char pad38[0x50 - 0x38];
    int nMode;                              // 0x50
    char pad54[0x70 - 0x54];
    void* pTarget;                          // 0x70
    char pad78[0xC4 - 0x78];
    PathPoint_1400F1060 aPoints[1];         // 0xC4
};

struct Unit_1400F1060
{
    int nType;                              // 0x00
    char pad04[0x38 - 0x04];
    Path_1400F1060* pPath;                  // 0x38
};

int sub_000000014026B2A0(Path_1400F1060* pPath, Unit_1400F1060* pUnit, int a3, int a4);      // 0x000000014026B2A0
// iblis: differs the caller here tests eax after the call (test eax,eax; je), so the result is used; other units ignore it
void sub_00000001400CC580(int nArg, Unit_1400F1060* pUnit, int nX, int nY);                  // 0x00000001400CC580

// 0x00000001400F1060
int sub_00000001400F1060(int nArg, Unit_1400F1060* pUnit, int nX, int nY)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nType != 5);

    Path_1400F1060* pPath = pUnit->pPath;
    if (pPath->nMode != 0x11)
    {
        pPath->nTargetX = (unsigned short)nX;
        pPath->nTargetY = (unsigned short)nY;
        pPath->pTarget = nullptr;
        if (sub_000000014026B2A0(pPath, pUnit, 0, 1))
        {
            int nIndex = pPath->nPointCount;
            if (nIndex)
            {
                nX = pPath->aPoints[nIndex].nX;
                nY = pPath->aPoints[nIndex].nY;
            }
            else
            {
                nX = 0;
                nY = 0;
            }
        }
    }
    sub_00000001400CC580(nArg, pUnit, nX, nY);
    return 1;
}
