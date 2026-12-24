#include "D2Assert.h"

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct PathPoint_1400BA1B0
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};

struct Path_1400BA1B0
{
    char _unk0x00[0x10];
    PathPoint_1400BA1B0 tTarget;            // 0x10
    char _unk0x14[0xA4];
    int nPathType;                          // 0xB8
    char _unk0xBC[0x1F8];
    PathPoint_1400BA1B0 tStart;             // 0x2B4
    PathPoint_1400BA1B0 aPoints[50];        // 0x2B8
    unsigned char nPoints;                  // 0x380
    unsigned char bNewPath;                 // 0x381
};

struct Unit_1400BA1B0
{
    int nUnitType;                          // 0x00
    char _unk0x04[0x34];
    Path_1400BA1B0* pPath;                  // 0x38
};

struct PathPacket_1400BA1B0
{
    char _unk0x00[0x38];
    unsigned char nPoints;                  // 0x38
    unsigned char nPathType;                // 0x39
    char _unk0x3A[0x2];
    unsigned short nStartX;                 // 0x3C
    char _unk0x3E[0x2];
    unsigned short nStartY;                 // 0x40
    char _unk0x42[0x2];
    PathPoint_1400BA1B0 aPoints[50];        // 0x44
};

void sub_0000000140261FD0(Path_1400BA1B0* pPath);   // 0x0000000140261FD0

// Copies a path packet's points into the unit's path (up to 50), sets its start, and when the last point differs
// from the path's target, makes it the target and reports it in *pTarget.
// 0x00000001400BA1B0
void sub_00000001400BA1B0(Unit_1400BA1B0* pUnit, PathPacket_1400BA1B0* pPacket, PathPoint_1400BA1B0* pTarget)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->nUnitType != 5);

    Path_1400BA1B0* pPath = pUnit->pPath;
    pPath->nPathType = pPacket->nPathType;
    if (!pPath->nPathType)
        pPath->nPoints = 0;
    else
        sub_0000000140261FD0(pPath);

    int nRoom = 50 - pPath->nPoints;
    int nCount = pPacket->nPoints;
    if (nCount >= nRoom)
        nCount = nRoom;
    if (pPacket->nPoints && nCount > 0)
    {
        memcpy(&pPath->aPoints[pPath->nPoints], pPacket->aPoints, nCount * 4);
        pPath->nPoints += (unsigned char)nCount;
        if (pPath->nPathType > 0)
            sub_0000000140261FD0(pPath);
    }

    if (pPath->nPoints)
    {
        pPath->tStart.nX = pPacket->nStartX;
        pPath->tStart.nY = pPacket->nStartY;
        PathPoint_1400BA1B0 tLast = pPath->aPoints[pPath->nPoints - 1];
        if (tLast.nX != pPath->tTarget.nX || tLast.nY != pPath->tTarget.nY)
        {
            pPath->tTarget = tLast;
            *pTarget = tLast;
        }
        pPath->bNewPath = 1;
    }
}
