#include "D2Assert.h"

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};

struct D2CoordStrc
{
    int nX;
    int nY;
};
extern const D2CoordStrc gnDirectionsToAdjacentCellOffsets[];   // 0x00000001416435F0

struct D2UnitStrc
{
    int dwUnitType;                     // 0x00
};

struct D2DynamicPathStrc
{
    char unk0x000[0x40];
    D2UnitStrc* pUnit;                  // 0x40
    char unk0x048[0x26C];
    int nSavedTarget;                   // 0x2B4
    char aSavedPoints[0xC8];            // 0x2B8
    unsigned char nSavedPoints;         // 0x380
    unsigned char bUseSavedPoints;      // 0x381
};

struct Room_1402AB0A0;

struct D2PathInfoStrc
{
    char unk0x00[8];
    Room_1402AB0A0* pStartRoom;         // 0x08
    char unk0x10[0x20];
    int nCollisionPattern;              // 0x30
    int nCollisionMask;                 // 0x34
    D2DynamicPathStrc* pDynamicPath;    // 0x38
};

struct D2PathMovStrc
{
    int nDirectionIndex;                // 0x00
    char unk0x04[4];
    D2PathPointStrc tCurrentCoord;      // 0x08
    D2PathPointStrc tTargetCoord;       // 0x0C
    int bReachedDeadEnd;                // 0x10
    char unk0x14[0x0C];
    int* pNextDirection;                // 0x20
};

int sub_00000001402ABEC0(Room_1402AB0A0* pRoom, int nX, int nY, int nMode, int nMask);   // 0x00000001402ABEC0
bool sub_00000001402D59C0(D2PathPointStrc tPoint, int nTarget, void* pPoints, int nPoints);   // 0x00000001402D59C0

inline bool UNITS_IsPlayerOrMonster(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    if (pUnit->dwUnitType == 0)
        return true;
    return pUnit->dwUnitType == 1;
}

__forceinline int PATH_TestNewTargetPoint(D2PathMovStrc* pMov, Room_1402AB0A0* pRoom, int nCollisionPattern, int nCollisionMask)
{
    pMov->tTargetCoord.X = (unsigned short)(gnDirectionsToAdjacentCellOffsets[pMov->nDirectionIndex].nX + pMov->tCurrentCoord.X);
    pMov->tTargetCoord.Y = (unsigned short)(gnDirectionsToAdjacentCellOffsets[pMov->nDirectionIndex].nY + pMov->tCurrentCoord.Y);
    return sub_00000001402ABEC0(pRoom, pMov->tTargetCoord.X, pMov->tTargetCoord.Y, nCollisionPattern, nCollisionMask);
}

// 0x00000001402FCDD0
int PATH_FindNonCollidingTargetPoint(D2PathInfoStrc* pInfo, D2PathMovStrc* pMov)
{
    D2DynamicPathStrc* pDynamicPath = pInfo->pDynamicPath;
    Room_1402AB0A0* pRoom = pInfo->pStartRoom;
    const int nCollisionPattern = pInfo->nCollisionPattern;
    const int nCollisionMask = pInfo->nCollisionMask;
    D2_ASSERT(UNITS_IsPlayerOrMonster(pDynamicPath->pUnit));

    pMov->bReachedDeadEnd = 0;

    bool aSkip[2] = {};
    if (pDynamicPath->bUseSavedPoints && pDynamicPath->nSavedPoints > 0)
    {
        int nDirection = pMov->nDirectionIndex;
        for (long long i = 0; i < 2; ++i)
        {
            nDirection = pMov->pNextDirection[nDirection];
            D2PathPointStrc tPoint;
            tPoint.X = (unsigned short)(gnDirectionsToAdjacentCellOffsets[nDirection].nX + pMov->tCurrentCoord.X);
            tPoint.Y = (unsigned short)(gnDirectionsToAdjacentCellOffsets[nDirection].nY + pMov->tCurrentCoord.Y);
            if (sub_00000001402D59C0(tPoint, pDynamicPath->nSavedTarget, pDynamicPath->aSavedPoints, pDynamicPath->nSavedPoints)
             && !sub_00000001402ABEC0(pRoom, tPoint.X, tPoint.Y, nCollisionPattern, nCollisionMask))
            {
                pMov->nDirectionIndex = nDirection;
                pMov->tTargetCoord.X = tPoint.X;
                pMov->tTargetCoord.Y = tPoint.Y;
                return 1;
            }
            aSkip[i] = true;
        }
    }

    if (!PATH_TestNewTargetPoint(pMov, pRoom, nCollisionPattern, nCollisionMask))
        return 1;

    if (!aSkip[0])
    {
        pMov->nDirectionIndex = pMov->pNextDirection[pMov->nDirectionIndex];
        if (!PATH_TestNewTargetPoint(pMov, pRoom, nCollisionPattern, nCollisionMask))
            return 1;
    }

    if (!aSkip[1])
    {
        pMov->nDirectionIndex = pMov->pNextDirection[pMov->nDirectionIndex];
        if (!PATH_TestNewTargetPoint(pMov, pRoom, nCollisionPattern, nCollisionMask))
            return 1;
    }

    pMov->bReachedDeadEnd = 1;
    pMov->nDirectionIndex = pMov->pNextDirection[pMov->nDirectionIndex];
    return !PATH_TestNewTargetPoint(pMov, pRoom, nCollisionPattern, nCollisionMask);
}
