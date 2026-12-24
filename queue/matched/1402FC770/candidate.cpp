// Iblis-Codex's PATH_AStar_ComputePath (1.14d 0x0067B850, Source/D2Common/PATH/AStar.cpp), D2R form,
// with its helpers inlined.
#include <string.h>

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};

struct Room_1402AB0A0;

struct D2DynamicPathStrc
{
    char unk0x000[0x70];
    void* pTargetUnit;                  // 0x70
    char unk0x078[0x50];
    D2PathPointStrc PathPoints[78];     // 0xC8
};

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

struct D2PathFoWallNodeStrc
{
    D2PathPointStrc tPoint;                     // 0x00
    short nFScore;                              // 0x04
    short nHeuristicDistanceToTarget;           // 0x06
    short nBestDistanceFromStart;               // 0x08
    unsigned short wPad;                        // 0x0A
    D2PathFoWallNodeStrc* pBestParent;          // 0x10
    D2PathFoWallNodeStrc* pChildren[8];         // 0x18
    D2PathFoWallNodeStrc* pNextCachePoint;      // 0x58
    D2PathFoWallNodeStrc* pNextSortedByFScore;  // 0x60
};

struct D2PathFoWallContextStrc
{
    D2PathFoWallNodeStrc* aPendingCache[128];   // 0x0000
    D2PathFoWallNodeStrc* aVisitedCache[128];   // 0x0400
    D2PathFoWallNodeStrc* pSortedListByFScore;  // 0x0800
    D2PathFoWallNodeStrc aNodesStorage[200];    // 0x0808
    int nNodesCount;                            // 0x5948
    D2PathFoWallNodeStrc* aPointsStack[200];    // 0x5950
    int nStackCount;                            // 0x5F90
};

extern const int gaIdaStar_PointCacheHashMaskY[128];   // 0x00000001416431F0
extern const int gaIdaStar_PointCacheHashMaskX[128];   // 0x00000001416433F0

int sub_00000001402ABEC0(Room_1402AB0A0* pRoom, int nX, int nY, int nMode, int nMask);   // 0x00000001402ABEC0
void sub_00000001402FBD00(D2PathFoWallNodeStrc* pNode, D2PathFoWallNodeStrc* pParent, D2PathInfoStrc* pPathInfo, D2PathPointStrc tPoint, short nDistance);   // 0x00000001402FBD00
int PATH_AStar_ExploreChildren(D2PathInfoStrc* pPathInfo, D2PathFoWallContextStrc* pContext, D2PathFoWallNodeStrc* pNode, D2PathPointStrc tTargetCoord);   // 0x00000001402FC4B0

inline void PATH_AStar_PushToVisitedCache(D2PathFoWallContextStrc* pContext, D2PathFoWallNodeStrc* pNode)
{
    const int nHash = (gaIdaStar_PointCacheHashMaskY[pNode->tPoint.Y & 0x7F] + gaIdaStar_PointCacheHashMaskX[pNode->tPoint.X & 0x7F]) & 0x7F;
    pNode->pNextCachePoint = pContext->aVisitedCache[nHash];
    pContext->aVisitedCache[nHash] = pNode;
}

inline void PATH_AStar_MakeCandidate(D2PathFoWallContextStrc* pContext, D2PathFoWallNodeStrc* pNode)
{
    D2PathFoWallNodeStrc* pCur = pContext->pSortedListByFScore;
    D2PathFoWallNodeStrc* pPrev = 0;
    const int nHash = (gaIdaStar_PointCacheHashMaskY[pNode->tPoint.Y & 0x7F] + gaIdaStar_PointCacheHashMaskX[pNode->tPoint.X & 0x7F]) & 0x7F;
    pNode->pNextCachePoint = pContext->aPendingCache[nHash];
    pContext->aPendingCache[nHash] = pNode;

    const int nFScore = pNode->nFScore;
    for (; pCur; pCur = pCur->pNextSortedByFScore)
    {
        if (pCur->nFScore >= nFScore)
        {
            break;
        }
        pPrev = pCur;
    }

    if (pPrev)
    {
        pPrev->pNextSortedByFScore = pNode;
        pNode->pNextSortedByFScore = pCur;
    }
    else
    {
        pNode->pNextSortedByFScore = pContext->pSortedListByFScore;
        pContext->pSortedListByFScore = pNode;
    }
}

inline D2PathFoWallNodeStrc* PATH_AStar_PopBestScoreForVisit(D2PathFoWallContextStrc* pContext)
{
    D2PathFoWallNodeStrc* pPopped = pContext->pSortedListByFScore;
    if (!pPopped)
    {
        return 0;
    }

    pContext->pSortedListByFScore = pPopped->pNextSortedByFScore;

    const int nCacheIndex = (gaIdaStar_PointCacheHashMaskX[pPopped->tPoint.X & 0x7F] + gaIdaStar_PointCacheHashMaskY[pPopped->tPoint.Y & 0x7F]) & 0x7F;
    D2PathFoWallNodeStrc* pPreviousPoint = 0;
    for (D2PathFoWallNodeStrc* pCacheEntry = pContext->aPendingCache[nCacheIndex]; pCacheEntry != pPopped; pCacheEntry = pCacheEntry->pNextCachePoint)
    {
        pPreviousPoint = pCacheEntry;
    }

    if (!pPreviousPoint)
    {
        pContext->aPendingCache[nCacheIndex] = pPopped->pNextCachePoint;
    }
    else
    {
        pPreviousPoint->pNextCachePoint = pPopped->pNextCachePoint;
    }
    pPopped->pNextCachePoint = 0;

    PATH_AStar_PushToVisitedCache(pContext, pPopped);
    return pPopped;
}

inline int PATH_AStar_FlushNodeToDynamicPath(D2PathInfoStrc* pPathInfo, D2PathFoWallNodeStrc* pNode)
{
    D2PathPointStrc* pPathPoints = pPathInfo->pDynamicPath->PathPoints;
    D2PathPointStrc aTempPathPoints[78];
    int nbPoints = 0;
    int nPrevDeltaX = -2;
    int nPrevDeltaY = -2;

    while (pNode && nbPoints < 78)
    {
        if (pNode->pBestParent)
        {
            const int nDeltaX = pNode->tPoint.X - pNode->pBestParent->tPoint.X;
            const int nDeltaY = pNode->tPoint.Y - pNode->pBestParent->tPoint.Y;
            if (nDeltaX != nPrevDeltaX || nDeltaY != nPrevDeltaY)
            {
                aTempPathPoints[77 - nbPoints] = pNode->tPoint;
                ++nbPoints;
                nPrevDeltaX = nDeltaX;
                nPrevDeltaY = nDeltaY;
            }
        }
        pNode = pNode->pBestParent;
    }

    if (nbPoints <= 0 || nbPoints >= 78)
    {
        nbPoints = 0;
    }
    else
    {
        memcpy(pPathPoints, &aTempPathPoints[78 - nbPoints], sizeof(D2PathPointStrc) * nbPoints);
    }
    return nbPoints;
}

inline int PATH_AStar_TargetLocationHasEnoughRoom(D2PathInfoStrc* pPathInfo)
{
    if (!pPathInfo->pDynamicPath->pTargetUnit)
    {
        return 1;
    }
    Room_1402AB0A0* pStartRoom = pPathInfo->pStartRoom;
    const int nTargetX = pPathInfo->tTargetCoord.X;
    const int nCollisionPattern = pPathInfo->nCollisionPattern;
    const int nCollisionMask = pPathInfo->nCollisionMask;
    const int nTargetY = pPathInfo->tTargetCoord.Y;
    if (!sub_00000001402ABEC0(pStartRoom, nTargetX - 2, nTargetY - 2, nCollisionPattern, nCollisionMask))
        return 1;
    if (!sub_00000001402ABEC0(pStartRoom, nTargetX - 2, nTargetY + 2, nCollisionPattern, nCollisionMask))
        return 1;
    if (!sub_00000001402ABEC0(pStartRoom, nTargetX + 2, nTargetY - 2, nCollisionPattern, nCollisionMask))
        return 1;
    if (!sub_00000001402ABEC0(pStartRoom, nTargetX + 2, nTargetY + 2, nCollisionPattern, nCollisionMask))
        return 1;
    if (!sub_00000001402ABEC0(pStartRoom, nTargetX - 2, nTargetY + 0, nCollisionPattern, nCollisionMask))
        return 1;
    if (!sub_00000001402ABEC0(pStartRoom, nTargetX + 0, nTargetY - 2, nCollisionPattern, nCollisionMask))
        return 1;
    if (!sub_00000001402ABEC0(pStartRoom, nTargetX + 2, nTargetY + 0, nCollisionPattern, nCollisionMask))
        return 1;
    return !sub_00000001402ABEC0(pStartRoom, nTargetX + 0, nTargetY + 2, nCollisionPattern, nCollisionMask);
}

inline D2PathFoWallNodeStrc* PATH_AStar_GetNewNode(D2PathFoWallContextStrc* pContext)
{
    if (pContext->nNodesCount == 200)
    {
        return 0;
    }

    D2PathFoWallNodeStrc* pNode = &pContext->aNodesStorage[pContext->nNodesCount++];
    memset(pNode, 0, sizeof(D2PathFoWallNodeStrc));
    return pNode;
}

inline unsigned short PATH_AStar_HeuristicInline(D2PathPointStrc tPoint1, D2PathPointStrc tPoint2)
{
    int nDiffX = tPoint1.X - tPoint2.X;
    if (nDiffX < 0)
    {
        nDiffX = -nDiffX;
    }

    int nDiffY = tPoint1.Y - tPoint2.Y;
    if (nDiffY < 0)
    {
        nDiffY = -nDiffY;
    }

    if (nDiffX >= nDiffY)
    {
        return nDiffY + 2 * nDiffX;
    }
    return nDiffX + 2 * nDiffY;
}

// 0x00000001402FC770
int PATH_AStar_ComputePath(D2PathInfoStrc* pPathInfo)
{
    if (!PATH_AStar_TargetLocationHasEnoughRoom(pPathInfo))
    {
        return 0;
    }

    int nResult = 0;
    D2PathFoWallContextStrc tContext;
    tContext.nNodesCount = 0;
    tContext.pSortedListByFScore = 0;
    tContext.nStackCount = 0;
    memset(tContext.aPendingCache, 0, sizeof(tContext.aPendingCache));
    memset(tContext.aVisitedCache, 0, sizeof(tContext.aVisitedCache));

    const D2PathPointStrc tStartCoord = pPathInfo->tStartCoord;
    const D2PathPointStrc tTargetCoord = pPathInfo->tTargetCoord;
    D2PathFoWallNodeStrc* pStartNode = PATH_AStar_GetNewNode(&tContext);
    pStartNode->nHeuristicDistanceToTarget = PATH_AStar_HeuristicInline(tStartCoord, tTargetCoord);
    pStartNode->tPoint = tStartCoord;
    sub_00000001402FBD00(pStartNode, 0, pPathInfo, tStartCoord, 0);
    PATH_AStar_MakeCandidate(&tContext, pStartNode);

    D2PathFoWallNodeStrc* pBestNode = 0;
    D2PathFoWallNodeStrc* pCur;
    while ((pCur = PATH_AStar_PopBestScoreForVisit(&tContext)) != 0)
    {
        if (!pBestNode)
            pBestNode = pCur;
        else if (pCur->nHeuristicDistanceToTarget < pBestNode->nHeuristicDistanceToTarget)
            pBestNode = pCur;
        else if (pCur->nHeuristicDistanceToTarget == pBestNode->nHeuristicDistanceToTarget && pCur->nBestDistanceFromStart > pBestNode->nBestDistanceFromStart + 5)
            pBestNode = pCur;

        if (pCur->nHeuristicDistanceToTarget == 0 || !PATH_AStar_ExploreChildren(pPathInfo, &tContext, pCur, tTargetCoord))
        {
            break;
        }
    }

    if (pBestNode)
    {
        nResult = PATH_AStar_FlushNodeToDynamicPath(pPathInfo, pBestNode);
    }
    return nResult;
}
