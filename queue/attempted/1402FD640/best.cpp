// Iblis-Codex's PATH_ComputePathOrSlideAlongObstacles (1.14d 0x0067C2D0, Source/D2Common/PATH/PathWF.cpp), D2R form.
#include "D2Assert.h"

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};

struct PathPoint_1402A8A60
{
    unsigned short nX, nY;
};

struct D2UnitStrc
{
    int dwUnitType;                     // 0x00
};

struct D2DynamicPathStrc
{
    unsigned short wPosXFrac;           // 0x00
    unsigned short wPosX;               // 0x02
    unsigned short wPosYFrac;           // 0x04
    unsigned short wPosY;               // 0x06
    char unk0x008[0x38];
    D2UnitStrc* pUnit;                  // 0x40
    char unk0x048[0x28];
    void* hTarget;                      // 0x70
    char unk0x078[0x45];
    unsigned char bDistMax;             // 0xBD
    char unk0x0BE[0x0A];
    D2PathPointStrc PathPoints[78];     // 0xC8
    char unk0x200[0xB4];
    D2PathPointStrc tSavedTarget;       // 0x2B4
    D2PathPointStrc aSavedPoints[50];   // 0x2B8
    unsigned char nSavedPoints;         // 0x380
    unsigned char bUseSavedPoints;      // 0x381
};

struct Room_1402AB0A0;

struct D2PathInfoStrc
{
    D2PathPointStrc tStartCoord;        // 0x00
    D2PathPointStrc tTargetCoord;       // 0x04
    Room_1402AB0A0* pStartRoom;         // 0x08
    char unk0x10[0x20];
    int nCollisionPattern;              // 0x30
    int nCollisionMask;                 // 0x34
    D2DynamicPathStrc* pDynamicPath;    // 0x38
};

struct Path;

int sub_00000001402ABEC0(Room_1402AB0A0* pRoom, int nX, int nY, int nMode, int nMask);   // 0x00000001402ABEC0
bool sub_00000001402D5510(D2PathPointStrc tOrigin, D2PathPointStrc tFrom, const D2PathPointStrc* pPath, int nCount, D2PathPointStrc* pOut);   // 0x00000001402D5510
int sub_00000001402D5790(Path* path, PathPoint_1402A8A60 from, PathPoint_1402A8A60* out);   // 0x00000001402D5790
int sub_00000001402FCBF0(D2PathPointStrc tStartPoint, D2PathPointStrc tTargetPoint, D2PathPointStrc* pOutPoints, int nDistMax, int* pMajorDirection, int nIndex);   // 0x00000001402FCBF0
int sub_00000001402FD0B0(D2PathInfoStrc* pInfo, D2PathPointStrc tSubPathStart, D2PathPointStrc* pPathPoints, int* pSubPathStartIdx, int* nMaxIndex, int nMaxLength, int nMajorDirection);   // 0x00000001402FD0B0
int sub_00000001402FD520(D2PathPointStrc tStartCoord, D2PathPointStrc* pOutPathPoints, const D2PathPointStrc* pInputPoints, int nbTempPoints, bool bKeepFirst);   // 0x00000001402FD520

inline bool UNITS_IsPlayer(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 0;
}

inline bool UNITS_IsMonster(D2UnitStrc* pUnit)
{
    return pUnit && pUnit->dwUnitType == 1;
}

inline bool UNITS_IsPlayerOrMonster(D2UnitStrc* pUnit)
{
    return UNITS_IsPlayer(pUnit) || UNITS_IsMonster(pUnit);
}

// 0x00000001402FD640
int PATH_ComputePathOrSlideAlongObstacles(D2PathInfoStrc* pPathInfo)
{
    D2DynamicPathStrc* ptPathInfo = pPathInfo->pDynamicPath;
    D2_ASSERT(UNITS_IsPlayerOrMonster(ptPathInfo->pUnit));

    Room_1402AB0A0* pRoom = pPathInfo->pStartRoom;
    const int nCollisionPattern = pPathInfo->nCollisionPattern;
    const int nCollisionMask = pPathInfo->nCollisionMask;
    const unsigned char nDist = ptPathInfo->bDistMax;
    int nIndex = 0;
    const D2PathPointStrc tStart = pPathInfo->tStartCoord;
    const D2PathPointStrc tTarget = pPathInfo->tTargetCoord;
    D2PathPointStrc tPrevious = tStart;
    int nDistMax = nDist;
    if (ptPathInfo->hTarget && nDist < 40)
    {
        nDistMax = 40;
    }

    D2PathPointStrc aPathPoints[78];
    bool bKeepFirst = false;
    if (ptPathInfo->bUseSavedPoints && ptPathInfo->nSavedPoints
        && (tStart.X != ptPathInfo->tSavedTarget.X || tStart.Y != ptPathInfo->tSavedTarget.Y))
    {
        D2PathPointStrc tSaved;
        if (sub_00000001402D5510(tStart, ptPathInfo->tSavedTarget, ptPathInfo->aSavedPoints, ptPathInfo->nSavedPoints, &tSaved))
        {
            D2PathPointStrc tCurrent;
            tCurrent.X = ptPathInfo->wPosX;
            tCurrent.Y = ptPathInfo->wPosY;
            if (sub_00000001402D5790((Path*)ptPathInfo, *(PathPoint_1402A8A60*)&tCurrent, (PathPoint_1402A8A60*)&tSaved)
                || tStart.X != tSaved.X || tStart.Y != tSaved.Y)
            {
                aPathPoints[0] = tSaved;
                nIndex = 1;
                bKeepFirst = true;
                tPrevious = tSaved;
                if (tSaved.X == tTarget.X && tSaved.Y == tTarget.Y)
                {
                    return sub_00000001402FD520(tStart, ptPathInfo->PathPoints, aPathPoints, 1, true);
                }
            }
        }
    }

    int nMajorDirection;
    int nPoints = sub_00000001402FCBF0(tPrevious, tTarget, aPathPoints, nDistMax, &nMajorDirection, nIndex);
    if (nPoints <= 2)
    {
        return 0;
    }

    for (int i = nIndex; i < nPoints; ++i)
    {
        const D2PathPointStrc* pPoint = &aPathPoints[i];
        if (sub_00000001402ABEC0(pRoom, pPoint->X, pPoint->Y, nCollisionPattern, nCollisionMask))
        {
            if (!sub_00000001402FD0B0(pPathInfo, tPrevious, aPathPoints, &i, &nPoints, nDistMax - i, nMajorDirection))
            {
                return sub_00000001402FD520(tStart, ptPathInfo->PathPoints, aPathPoints, i, bKeepFirst);
            }
        }

        tPrevious = aPathPoints[i];
    }

    if (!nPoints)
    {
        return 0;
    }

    return sub_00000001402FD520(tStart, ptPathInfo->PathPoints, aPathPoints, nPoints, bKeepFirst);
}
