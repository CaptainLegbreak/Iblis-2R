// iblis: std:c++17
#include <string.h>
#include "D2Assert.h"

struct D2PathPointStrc
{
    unsigned short X;               // 0x00
    unsigned short Y;               // 0x02
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct Seed
{
    unsigned low;
    unsigned high;
};

struct Node
{
    short fscore;                   // 0x00
    short heuristic;                // 0x02
    short distance;                 // 0x04
    short step;                     // 0x06
    D2PathPointStrc coord;          // 0x08
    char pad0c[4];
    const int* cursor;              // 0x10
    int direction;                  // 0x18
    char pad1c[4];
    Node* parent;                   // 0x20
    Node* child;                    // 0x28
};

struct Region
{
    Node* first;                    // 0x00
    Node aNodes[900];               // 0x08
    int nNodes;                     // 0xA8C8
    D2PathPointStrc nCoord[3];      // 0xA8CC: min, max, size
    int nStride;                    // 0xA8D8
    int nXOffset;                   // 0xA8DC
    int nYOffset;                   // 0xA8E0
    int aCoordData[0x3B624 - 0xA8E4 >> 2];   // 0xA8E4
    int random;                     // 0x3B624
    Seed* seed;                     // 0x3B628
};

struct D2UnitStrc
{
    char unk0x00[0x28];
    Seed pSeed;                     // 0x28
};

struct D2DynamicPathStrc
{
    char unk0x00[0x40];
    D2UnitStrc* pUnit;              // 0x40
    char unk0x48[0x80];
    D2PathPointStrc PathPoints[78]; // 0xC8
};

struct D2PathInfoStrc
{
    D2PathPointStrc tStartCoord;    // 0x00
    D2PathPointStrc tTargetCoord;   // 0x04
    char unk0x08[0x1C];
    unsigned char nMinimumFScoreToEvaluate;   // 0x24
    char unk0x25[3];
    int nPathType;                  // 0x28
    char unk0x2C[0x0C];
    D2DynamicPathStrc* pDynamicPath;    // 0x38
};

struct Direction_14163D990
{
    int nIndex;
    int n04;
    int n08;
};

extern const int gnIdaStarNeighborSequences[8][8];   // 0x00000001416436F0
extern const Direction_14163D990 gaDirections_14163D990[];   // 0x000000014163D990

int sub_00000001402D5300(D2PathPointStrc pPoint1, D2PathPointStrc pPoint2);   // 0x00000001402D5300
Node* sub_00000001402FDA50(Region* pContext, int nFScoreCutoff, D2PathInfoStrc* pPathInfo);   // 0x00000001402FDA50

inline short PATH_AStar_Heuristic_Inline(D2PathPointStrc tPoint1, D2PathPointStrc tPoint2)
{
    const int nRawX = tPoint1.X - tPoint2.X;
    const int nDiffX = nRawX < 0 ? -nRawX : nRawX;
    const int nRawY = tPoint1.Y - tPoint2.Y;
    const int nDiffY = nRawY < 0 ? -nRawY : nRawY;
    short nMax = (short)(nDiffX > nDiffY ? nDiffX : nDiffY);
    short nMin = (short)(nDiffX < nDiffY ? nDiffX : nDiffY);
    return 2 * nMax + nMin;
}

inline int PATH_IDAStar_FlushNodeToDynamicPath(D2PathInfoStrc* pPathInfo, Node* pNode)
{
    D2PathPointStrc* pPathPoints = pPathInfo->pDynamicPath->PathPoints;
    D2PathPointStrc aTempPathPoints[78];
    int nbPoints = 0;
    int nPrevDeltaX = -2;
    int nPrevDeltaY = -2;

    while (pNode && nbPoints < 78)
    {
        if (pNode->parent)
        {
            const int nDeltaX = pNode->coord.X - pNode->parent->coord.X;
            const int nDeltaY = pNode->coord.Y - pNode->parent->coord.Y;
            if (nDeltaX != nPrevDeltaX || nDeltaY != nPrevDeltaY)
            {
                aTempPathPoints[77 - nbPoints] = pNode->coord;
                ++nbPoints;
                nPrevDeltaX = nDeltaX;
                nPrevDeltaY = nDeltaY;
            }
        }
        pNode = pNode->parent;
    }

    if (nbPoints <= 1 || nbPoints >= 78)
    {
        return 0;
    }

    memcpy(pPathPoints, &aTempPathPoints[78 - nbPoints], sizeof(D2PathPointStrc) * nbPoints);
    return nbPoints;
}

// The room box IDA* searches; its search is a member so the box travels in rcx.
struct D2PathRoomsAABBStrc
{
    int nSubtileX;
    int nSubtileY;
    int nSubtileWidth;
    int nSubtileHeight;

    int PATH_IdaStar_ComputePathWithRooms(D2PathInfoStrc* pPathInfo);
};

// 0x00000001402FDDF0
int D2PathRoomsAABBStrc::PATH_IdaStar_ComputePathWithRooms(D2PathInfoStrc* pPathInfo)
{
    D2_ASSERT(nSubtileWidth * nSubtileHeight <= 50000);
    Region tContext;
    memset(tContext.aCoordData, 0, sizeof(int) * (nSubtileWidth + 6) * (nSubtileHeight + 6));
    tContext.nCoord[0].X = nSubtileX;
    tContext.nCoord[0].Y = nSubtileY;
    tContext.nCoord[2].X = nSubtileWidth;
    tContext.nCoord[1].X = tContext.nCoord[0].X + tContext.nCoord[2].X;
    tContext.nCoord[2].Y = nSubtileHeight;
    tContext.nCoord[1].Y = tContext.nCoord[0].Y + tContext.nCoord[2].Y;
    tContext.nStride = tContext.nCoord[2].X + 6;
    tContext.nXOffset = 3 - tContext.nCoord[0].X;
    tContext.nYOffset = 3 - tContext.nCoord[0].Y;
    tContext.random = 0;
    if (pPathInfo->nPathType == 16)
    {
        tContext.random = 1;
        D2UnitStrc* pUnit = pPathInfo->pDynamicPath->pUnit;
        D2_ASSERT(pUnit);
        tContext.seed = &pUnit->pSeed;
    }

    const D2PathPointStrc tStartCoord = pPathInfo->tStartCoord;
    const D2PathPointStrc tTargetCoord = pPathInfo->tTargetCoord;
    Node tStartNode;
    tStartNode.distance = 0;
    tStartNode.heuristic = PATH_AStar_Heuristic_Inline(tTargetCoord, tStartCoord);
    tStartNode.fscore = tStartNode.heuristic;
    tStartNode.coord = tStartCoord;
    tStartNode.step = -3;
    tStartNode.direction = gaDirections_14163D990[sub_00000001402D5300(tStartCoord, tTargetCoord)].nIndex & 7;
    tStartNode.child = nullptr;
    memset(&tContext.aNodes[0], 0, sizeof(tContext.aNodes[0]));
    tStartNode.parent = nullptr;
    tContext.first = &tContext.aNodes[0];
    tStartNode.cursor = gnIdaStarNeighborSequences[0];
    tContext.nNodes = 1;

    struct W_nFScoreCutoff_13 { int v; }; W_nFScoreCutoff_13 w_nFScoreCutoff; w_nFScoreCutoff.v = tStartNode.heuristic; int& nFScoreCutoff = w_nFScoreCutoff.v;
    int nMaxFScore = nFScoreCutoff;
    switch (pPathInfo->nPathType)
    {
    case 0:
        nMaxFScore = (short)(nFScoreCutoff > (int)pPathInfo->nMinimumFScoreToEvaluate ? nFScoreCutoff : (int)pPathInfo->nMinimumFScoreToEvaluate);
        break;
    case 16:
        nFScoreCutoff = (short)(nFScoreCutoff / 2 + tStartNode.heuristic);
        nMaxFScore = (short)(nFScoreCutoff > (int)pPathInfo->nMinimumFScoreToEvaluate ? nFScoreCutoff : (int)pPathInfo->nMinimumFScoreToEvaluate);
        break;
    }

    struct W_nPathPoints_15 { int v; }; W_nPathPoints_15 w_nPathPoints; w_nPathPoints.v = 0; int& nPathPoints = w_nPathPoints.v;
    Node* pValidPathNode;
    do
    {
        *tContext.first = tStartNode;
        pValidPathNode = sub_00000001402FDA50(&tContext, nFScoreCutoff, pPathInfo);
        nFScoreCutoff += 5;
        if (!pValidPathNode && tContext.nNodes == 900)
        {
            break;
        }
        tContext.nNodes = 1;
        if (pValidPathNode)
        {
            break;
        }
    }
    while (nFScoreCutoff < nMaxFScore);

    if (pValidPathNode)
    {
        nPathPoints = PATH_IDAStar_FlushNodeToDynamicPath(pPathInfo, pValidPathNode);
        if (nPathPoints >= 78)
        {
            nPathPoints = 0;
        }
    }
    return nPathPoints;
}
