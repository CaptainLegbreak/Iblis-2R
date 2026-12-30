// The adjacency lists of a small graph: each node's first edge and edge count, and the edge targets.
struct Graph_14072BE80
{
    void* p0;                               // 0x00
    short* pEdges;                          // 0x08
    short* pFirstEdge;                      // 0x10, by node
    short* pEdgeCount;                      // 0x18, by node
    int nNodes;                             // 0x20
};

// Depth-first walk from nNode: appends each node reached for the first time to pOrder (marking it in the visited
// bit set) and returns the new count.
// 0x000000014072BE80
int sub_000000014072BE80(void* pContext, unsigned char* pVisited, short* pOrder, int nCount, short nNode,
                         Graph_14072BE80* pGraph, void* pUnused, int nUnused)
{
    int nResult = nCount;
    int nNodes = pGraph->nNodes;
    short* pEdges = &pGraph->pEdges[pGraph->pFirstEdge[nNode]];
    int nEdges = pGraph->pEdgeCount[nNode];
    for (int i = 0; i < nEdges; ++i)
    {
        short nNext = pEdges[i];
        if (nNext < nNodes && !(pVisited[nNext >> 3] & (1 << (nNext & 7))))
        {
            pOrder[nResult] = (short)nNext;
            pVisited[nNext >> 3] |= (unsigned char)(1 << (nNext & 7));
            nResult = sub_000000014072BE80(pContext, pVisited, pOrder, nResult + 1, (short)nNext, pGraph, 0, 0);
        }
    }
    return nResult;
}
