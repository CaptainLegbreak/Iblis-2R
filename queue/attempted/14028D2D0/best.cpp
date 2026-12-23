// Iblis-Codex: D2Common_10226 (Source/D2Common/Unknown_0064FAD0.cpp).
#include "D2Assert.h"
#include <cmath>
extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

struct D2ActiveRoomStrc;
struct Path;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char aPad004[0x34];
    Path* pPath;                            // 0x038
    char aPad040[0xE4];
    unsigned int dwFlagEx;                  // 0x124
};
struct D2PathPointStrc
{
    unsigned short X;                       // 0x00
    unsigned short Y;                       // 0x02
};
#pragma pack(push, 1)
struct Path
{
    unsigned short nOffsetX;                // 0x00
    unsigned short x;                       // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short y;                       // 0x06
    char aPad08[0xC];
    D2PathPointStrc tTarget;                // 0x14
    D2PathPointStrc tFinalTarget;           // 0x18
    char aPad1C[0x14];
    int nStepsDone;                         // 0x30
    int nPoints;                            // 0x34
    char aPad38[8];
    D2UnitStrc* pUnit;                      // 0x40
    unsigned int dwFlags;                   // 0x48
    char aPad4C[4];
    int nPathType;                          // 0x50
    char aPad54[0x14];
    unsigned short nCollided;               // 0x68
    char aPad6A[6];
    D2UnitStrc* pTargetUnit;                // 0x70
    char aPad78[0x1E];
    int nVelocityX;                         // 0x96
    int nVelocityY;                         // 0x9A
    char aPad9E[2];
    int nVelocity;                          // 0xA0
    char aPadA4[0x14];
    int nSyncs;                             // 0xB8
};
#pragma pack(pop)

int sub_000000014028D260(Path* pOwner, D2UnitStrc* pLink);   // 0x000000014028D260
void sub_00000001402D53A0(D2PathPointStrc* pPoint, Path* pPath);   // 0x00000001402D53A0
int sub_000000014028D120(D2UnitStrc* pUnit, int bAlt);   // 0x000000014028D120
void sub_000000014028CE60(Path* pPath, float fBaseVelocity);   // 0x000000014028CE60
int sub_000000014028C670(Path* pPath, D2PathPointStrc* pOutCoord, int* pSteps);   // 0x000000014028C670
void sub_000000014028BBE0(Path* pPath, unsigned long long tPoint, D2ActiveRoomStrc* pHintRoom);   // 0x000000014028BBE0
int sub_000000014028BE90(Path* p, int normalize, int force);   // 0x000000014028BE90
void sub_00000001402AA2B0(D2UnitStrc* unit);   // 0x00000001402AA2B0
int sub_0000000140284970(D2UnitStrc* player, D2UnitStrc* unit);   // 0x0000000140284970
void sub_000000014028CB90(Path* self);   // 0x000000014028CB90

__forceinline Path* UNITS_GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
__forceinline bool PATH_IsInRange(Path* pPath)
{
    D2PathPointStrc tPoint;
    sub_00000001402D53A0(&tPoint, pPath);
    if (pPath->pTargetUnit)
    {
        switch (pPath->pTargetUnit->dwUnitType)
        {
        case 0:
        case 1:
        {
            const int nDiffX = pPath->tTarget.X - tPoint.X;
            const int nDiffY = pPath->tTarget.Y - tPoint.Y;
            if (abs(nDiffX) > 5 || abs(nDiffY) > 5)
                return false;
        }
        }
    }
    return true;
}
__forceinline int PATH_CheckPathDone(Path* pPath)
{
    switch (pPath->nPathType)
    {
    case 5:
    case 6:
        if (pPath->nStepsDone >= pPath->nPoints)
            return 1;
        break;
    }

    D2UnitStrc* const pUnit = pPath->pUnit;
    int bAlt = 0;
    if (!pPath->pTargetUnit)
    {
        if (pPath->nStepsDone < pPath->nPoints)
            return 1;
        D2PathPointStrc tCoord;
        tCoord.X = pPath->x;
        tCoord.Y = pPath->y;
        if (tCoord.X != pPath->tFinalTarget.X || tCoord.Y != pPath->tFinalTarget.Y)
        {
        }
        else
        {
            return 1;
        }
    }
    else
    {
        if (sub_000000014028D260(pPath, pUnit))
            return 0;
        D2PathPointStrc tCoord;
        tCoord.X = pPath->x;
        tCoord.Y = pPath->y;
        if (PATH_IsInRange(pPath))
        {
            if (pPath->nStepsDone < pPath->nPoints || (pPath->tFinalTarget.X == tCoord.X && pPath->tFinalTarget.Y == tCoord.Y))
                return 1;
        }
        bAlt = 1;
    }
    return sub_000000014028D120(pUnit, bAlt);
}

__forceinline bool PATH_HasSync(D2UnitStrc* pUnit, Path* pPath)
{
    for (int nOnce = 1; nOnce; --nOnce)
    {
    }
    if (pUnit->dwUnitType == 1 && (pPath->dwFlags & 0x10) && pPath->nSyncs >= 0)
        return true;
    return false;
}

// Moves a unit on along its path for a frame; returns whether it still has a way to go.
// 0x000000014028D2D0
int sub_000000014028D2D0(D2UnitStrc* pUnit, float fBaseVelocity, unsigned char bForce)
{
    Path* const pPath = UNITS_GetPath(pUnit);
    if (pPath)
    {
        const unsigned int dwFlags = pPath->dwFlags & ~8u;
        pPath->dwFlags = dwFlags;
        if (dwFlags & 0x40000)
            pPath->nCollided = 0;
        if ((dwFlags & 0x20) && pPath->nPoints > 0 && pPath->nVelocity != 0)
        {
            if (((pPath->dwFlags & 0x40000) || PATH_HasSync(pUnit, pPath) || PATH_CheckPathDone(pPath)) && pPath->nStepsDone < pPath->nPoints)
            {
                sub_000000014028CE60(pPath, fBaseVelocity);
                if (pPath->nVelocityX || pPath->nVelocityY)
                {
                    int nSteps;
                    unsigned long long tCoord;
                    sub_000000014028C670(pPath, reinterpret_cast<D2PathPointStrc*>(&tCoord), &nSteps);
                    sub_000000014028BBE0(pPath, tCoord, nullptr);
                    if (pPath->nPathType != 4 && pPath->nStepsDone < pPath->nPoints)
                        sub_000000014028BE90(pPath, bForce, bForce);
                    if (!(pPath->dwFlags & 0x10) && pUnit->dwUnitType == 1)
                    {
                        int nSync = (int)floorf((pPath->nStepsDone - 8) / 15.0f);
                        if (nSync < -1)
                            nSync = -1;
                        ++nSync;
                        if (pPath->nPoints > 15 && pPath->nSyncs < nSync && pPath->nPoints > nSync * 15)
                        {
                            pPath->nSyncs = nSync;
                            sub_00000001402AA2B0(pUnit);
                            pUnit->dwFlagEx |= 1;
                        }
                    }
                    if (pPath->nStepsDone < pPath->nPoints && (!sub_0000000140284970(pUnit, pPath->pTargetUnit) || !sub_000000014028D260(pPath, pUnit)))
                        return 1;
                }
                else if (pPath->nPathType == 4)
                {
                    return 1;
                }
            }
            sub_000000014028CB90(pPath);
            return 0;
        }
        sub_000000014028CB90(pPath);
    }
    return 0;
}
