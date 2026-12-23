// Iblis-Codex's PATH_IDAStar_VisitNodes (1.14d 0x0067A740, Source/D2Common/PATH/IDAStar.cpp), D2R form.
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
    D2PathPointStrc tMin;           // 0xA8CC
    D2PathPointStrc tMax;           // 0xA8D0
    char padA8D4[4];
    int nStride;                    // 0xA8D8
    int nXOffset;                   // 0xA8DC
    int nYOffset;                   // 0xA8E0
    int aCoordData[0x3B624 - 0xA8E4 >> 2];   // 0xA8E4
    int random;                     // 0x3B624
    Seed* seed;                     // 0x3B628
};

struct Room_1402AB0A0;

struct D2PathInfoStrc
{
    char _unk0x00[0x04];
    D2PathPointStrc tTargetCoord;   // 0x04
    Room_1402AB0A0* pStartRoom;     // 0x08
    char _unk0x10[0x1C - 0x10];
    unsigned char nMinDistance;     // 0x1C
    char _unk0x1D[0x30 - 0x1D];
    int nCollisionPattern;          // 0x30
    int nCollisionMask;             // 0x34
};

struct Direction_14163D990
{
    int nIndex;
    int n04;
    int n08;
};

extern const D2CoordStrc aCoordOffsets[8];   // 0x0000000141730BA0
extern const int g_0000000141643670[];   // 0x0000000141643670
extern const int gnIdaStarNeighborSequences[8][8];   // 0x00000001416436F0
extern const Direction_14163D990 gaDirections_14163D990[];   // 0x000000014163D990

int sub_00000001402ABEC0(Room_1402AB0A0* pRoom, int nX, int nY, int nMode, int nMask);   // 0x00000001402ABEC0
__declspec(noalias) int sub_00000001402D5300(D2PathPointStrc pPoint1, D2PathPointStrc pPoint2);   // 0x00000001402D5300
Node* sub_00000001402FD950(Node* node, Region* region);   // 0x00000001402FD950

inline unsigned long long Roll(Seed* s)
{
    unsigned long long value = s->high + 0x6ac690c5ull * s->low;
    s->high = unsigned(value >> 32);
    s->low = unsigned(value);
    return value;
}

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

inline int PATH_IDAStar_IsOutOfBounds_Inline(const Region* pContext, D2PathPointStrc tCoord)
{
    return tCoord.X < pContext->tMin.X || tCoord.X > pContext->tMax.X || tCoord.Y < pContext->tMin.Y || tCoord.Y > pContext->tMax.Y;
}

inline Node* PATH_IDAStar_GetNewNode(Region* pContext)
{
    if (pContext->nNodes == 900)
    {
        return nullptr;
    }
    Node* pNewNode = &pContext->aNodes[pContext->nNodes++];
    *pNewNode = {};
    return pNewNode;
}

inline const int* PATH_GetNeighborsSequence(int nBase, int nDirection)
{
    return &gnIdaStarNeighborSequences[0][(unsigned int)(8 * (gaDirections_14163D990[nDirection].nIndex - nBase)) & 0x38];
}

// 0x00000001402FDA50
Node* PATH_IDAStar_VisitNodes(Region* pContext, int nFScoreCutoff, D2PathInfoStrc* pPathInfo)
{
    Node* pCurrentNode = pContext->first;
    int nIterations = 0;
    const D2PathPointStrc tTargetCoord = pPathInfo->tTargetCoord;
    while (pCurrentNode->coord.X != tTargetCoord.X || pCurrentNode->coord.Y != tTargetCoord.Y)
    {
        if (++nIterations > 10000)
        {
            return nullptr;
        }

        if (PATH_IDAStar_IsOutOfBounds_Inline(pContext, pCurrentNode->coord))
        {
            break;
        }

        D2PathPointStrc tNeighborCoords;
        tNeighborCoords.X = pCurrentNode->coord.X + aCoordOffsets[pCurrentNode->direction].nX;
        tNeighborCoords.Y = pCurrentNode->coord.Y + aCoordOffsets[pCurrentNode->direction].nY;

        int* pNeighborBestDistanceToStart = pContext->aCoordData + pContext->nStride * (tNeighborCoords.Y + pContext->nYOffset) + (pContext->nXOffset + tNeighborCoords.X);
        if (*pNeighborBestDistanceToStart == 0
         && sub_00000001402ABEC0(pPathInfo->pStartRoom, tNeighborCoords.X, tNeighborCoords.Y, pPathInfo->nCollisionPattern, pPathInfo->nCollisionMask))
        {
            *pNeighborBestDistanceToStart = 1;
            pCurrentNode = sub_00000001402FD950(pCurrentNode, pContext);
            if (!pCurrentNode)
            {
                return nullptr;
            }
            continue;
        }

        {
            const short nDistanceBetweenPoints = (pCurrentNode->coord.X == tNeighborCoords.X || pCurrentNode->coord.Y == tNeighborCoords.Y) ? 2 : 3;
            const short nNewDistanceFromStart = nDistanceBetweenPoints + pCurrentNode->distance;
            const unsigned int nNewDistance = nNewDistanceFromStart;
            if (*pNeighborBestDistanceToStart == 0 || (unsigned int)*pNeighborBestDistanceToStart >= nNewDistance)
            {
                *pNeighborBestDistanceToStart = nNewDistance;

                const short nHeuristicDistanceToTarget = PATH_AStar_Heuristic_Inline(tTargetCoord, tNeighborCoords);
                const short nNewNodeFScore = nHeuristicDistanceToTarget + nNewDistanceFromStart;
                if (nNewNodeFScore <= nFScoreCutoff)
                {
                if (!pCurrentNode->child)
                {
                    Node* pNewNode = PATH_IDAStar_GetNewNode(pContext);
                    pCurrentNode->child = pNewNode;
                    if (!pNewNode)
                    {
                        return nullptr;
                    }
                    pNewNode->parent = pCurrentNode;
                }
                pCurrentNode = pCurrentNode->child;
                pCurrentNode->step = 0;
                pCurrentNode->distance = nNewDistanceFromStart;
                pCurrentNode->heuristic = nHeuristicDistanceToTarget;
                pCurrentNode->fscore = nNewNodeFScore;
                pCurrentNode->cursor = PATH_GetNeighborsSequence(pCurrentNode->parent->direction, sub_00000001402D5300(tNeighborCoords, tTargetCoord));
                if (pContext->random)
                {
                    const unsigned int nRand = (unsigned int)Roll(pContext->seed);
                    pCurrentNode->direction = (g_0000000141643670[nRand & 0x1F] + pCurrentNode->parent->direction + *pCurrentNode->cursor) & 7;
                }
                else
                {
                    pCurrentNode->direction = (pCurrentNode->parent->direction + *pCurrentNode->cursor) & 7;
                }
                pCurrentNode->coord = tNeighborCoords;

                if (pCurrentNode->heuristic < pPathInfo->nMinDistance)
                {
                    return pCurrentNode;
                }
                    continue;
                }
            }
        }

        pCurrentNode = sub_00000001402FD950(pCurrentNode, pContext);
        if (!pCurrentNode)
        {
            return nullptr;
        }
    }
    return pCurrentNode;
}
