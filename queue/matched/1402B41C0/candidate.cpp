// Iblis-Codex's PATH_AStar_EvaluateNeighbor (1.14d 0x0067B200, Source/D2Common/PATH/AStar.cpp), D2R form.
#include <string.h>

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};

struct D2PathInfoStrc;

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

extern const int gaIdaStar_PointCacheHashMaskY[128];   // 0x0000000141571380
extern const int gaIdaStar_PointCacheHashMaskX[128];   // 0x0000000141571580

void sub_00000001402B3ED0(D2PathFoWallNodeStrc* pNode, D2PathFoWallNodeStrc* pParent, D2PathInfoStrc* pPathInfo, D2PathPointStrc tPoint, short nDistance);   // 0x00000001402B3ED0
struct Table_1402B3E40;
struct Node_1402B3E40;
void sub_00000001402B3E40(Table_1402B3E40* pContext, Node_1402B3E40* pNode);   // 0x00000001402B3E40

inline D2PathFoWallNodeStrc* PATH_AStar_GetNodeFromPendingCache(D2PathFoWallContextStrc* pContext, D2PathPointStrc tPathPoint)
{
    const int nHash = (gaIdaStar_PointCacheHashMaskY[tPathPoint.Y & 0x7F] + gaIdaStar_PointCacheHashMaskX[tPathPoint.X & 0x7F]) & 0x7F;
    for (D2PathFoWallNodeStrc* pNode = pContext->aPendingCache[nHash]; pNode != 0; pNode = pNode->pNextCachePoint)
    {
        if (tPathPoint.X == pNode->tPoint.X && tPathPoint.Y == pNode->tPoint.Y)
        {
            return pNode;
        }
    }
    return 0;
}

inline D2PathFoWallNodeStrc* PATH_AStar_FindPointInVisitedCache(D2PathFoWallContextStrc* pContext, D2PathPointStrc tPathPoint)
{
    const int nHash = (gaIdaStar_PointCacheHashMaskY[tPathPoint.Y & 0x7F] + gaIdaStar_PointCacheHashMaskX[tPathPoint.X & 0x7F]) & 0x7F;
    for (D2PathFoWallNodeStrc* pNode = pContext->aVisitedCache[nHash]; pNode != 0; pNode = pNode->pNextCachePoint)
    {
        if (tPathPoint.X == pNode->tPoint.X && tPathPoint.Y == pNode->tPoint.Y)
        {
            return pNode;
        }
    }
    return 0;
}

__forceinline void PATH_AStar_AddChildToNode(D2PathFoWallNodeStrc* pNode, D2PathFoWallNodeStrc* pChild)
{
    if (!pNode->pChildren[0])
        pNode->pChildren[0] = pChild;
    else if (!pNode->pChildren[1])
        pNode->pChildren[1] = pChild;
    else if (!pNode->pChildren[2])
        pNode->pChildren[2] = pChild;
    else if (!pNode->pChildren[3])
        pNode->pChildren[3] = pChild;
    else if (!pNode->pChildren[4])
        pNode->pChildren[4] = pChild;
    else if (!pNode->pChildren[5])
        pNode->pChildren[5] = pChild;
    else if (!pNode->pChildren[6])
        pNode->pChildren[6] = pChild;
    else if (!pNode->pChildren[7])
        pNode->pChildren[7] = pChild;
}

inline void PATH_AStar_PropagateNewFScoreToChildren(D2PathFoWallContextStrc* pContext, D2PathInfoStrc* pPathInfo, D2PathFoWallNodeStrc* pNewNode)
{
    pContext->aPointsStack[pContext->nStackCount++] = pNewNode;
    while (pContext->nStackCount != 0)
    {
        D2PathFoWallNodeStrc* pCurrent = pContext->aPointsStack[--pContext->nStackCount];
        for (int i = 0; i < 8; ++i)
        {
            D2PathFoWallNodeStrc* pChild = pCurrent->pChildren[i];
            if (!pChild)
            {
                break;
            }

            const short nCost = (pCurrent->tPoint.X == pChild->tPoint.X || pCurrent->tPoint.Y == pChild->tPoint.Y) ? 2 : 3;
            const short nDistance = pCurrent->nBestDistanceFromStart + nCost;
            if (nDistance < pChild->nBestDistanceFromStart)
            {
                sub_00000001402B3ED0(pChild, pCurrent, pPathInfo, pChild->tPoint, nDistance);
                pContext->aPointsStack[pContext->nStackCount++] = pChild;
            }
        }
    }
}

inline D2PathFoWallNodeStrc* PATH_AStar_AllocNewNode(D2PathFoWallContextStrc* pContext)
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

// 0x00000001402B41C0
int sub_00000001402B41C0(D2PathInfoStrc* pPathInfo, D2PathFoWallContextStrc* pContext, D2PathFoWallNodeStrc* pCurrentNode, D2PathPointStrc tNewPointCoord, D2PathPointStrc tTargetCoord)
{
    const short nCost = (pCurrentNode->tPoint.X == tNewPointCoord.X || pCurrentNode->tPoint.Y == tNewPointCoord.Y) ? 2 : 3;
    const short nNewPointDistance = pCurrentNode->nBestDistanceFromStart + nCost;

    D2PathFoWallNodeStrc* pNewNode = PATH_AStar_GetNodeFromPendingCache(pContext, tNewPointCoord);
    if (pNewNode)
    {
        PATH_AStar_AddChildToNode(pCurrentNode, pNewNode);
        if (nNewPointDistance < pNewNode->nBestDistanceFromStart)
        {
            sub_00000001402B3ED0(pNewNode, pCurrentNode, pPathInfo, tNewPointCoord, nNewPointDistance);
        }
        return 1;
    }

    pNewNode = PATH_AStar_FindPointInVisitedCache(pContext, tNewPointCoord);
    if (pNewNode)
    {
        PATH_AStar_AddChildToNode(pCurrentNode, pNewNode);
        if (nNewPointDistance < pNewNode->nBestDistanceFromStart)
        {
            sub_00000001402B3ED0(pNewNode, pCurrentNode, pPathInfo, tNewPointCoord, nNewPointDistance);
            PATH_AStar_PropagateNewFScoreToChildren(pContext, pPathInfo, pNewNode);
        }
        return 1;
    }

    pNewNode = PATH_AStar_AllocNewNode(pContext);
    if (!pNewNode)
    {
        return 0;
    }

    pNewNode->nHeuristicDistanceToTarget = PATH_AStar_HeuristicInline(tNewPointCoord, tTargetCoord);
    pNewNode->tPoint = tNewPointCoord;
    sub_00000001402B3ED0(pNewNode, pCurrentNode, pPathInfo, tNewPointCoord, nNewPointDistance);
    sub_00000001402B3E40((Table_1402B3E40*)pContext, (Node_1402B3E40*)pNewNode);
    PATH_AStar_AddChildToNode(pCurrentNode, pNewNode);
    return 1;
}
