struct Edge_140A01810
{
    int nX;                 // 0x00
    int nDelta;             // 0x04
    char aUnknown08[0x18];
};

struct EdgeList_140A01810
{
    int nCount;                         // 0x00
    Edge_140A01810 aEdges[1];           // 0x04
};

struct Owner_140A01810;

// Walks pairs of 16-bit coordinates and adds each as an edge to one of two lists kept sorted by x: the first pair
// (or every pair when bAllToSecond is set) goes to the second list, the rest to the first. An edge whose x is already
// in its list only widens that entry's delta.
// 0x0000000140A01810
void sub_0000000140A01810(Owner_140A01810* pOwner, bool bAllToSecond, unsigned int nCount, const short* pPoints,
    EdgeList_140A01810* pFirst, EdgeList_140A01810* pSecond)
{
    bool bFirstPair = true;
    int nFirstCount = pFirst->nCount;
    int nSecondCount = pSecond->nCount;
    for (unsigned int i = 1; i < nCount; i += 2, pPoints += 2)
    {
        bool bToFirst = false;
        int nX;
        int nDelta;
        unsigned int nLeft;
        EdgeList_140A01810* pList;
        if (bFirstPair || bAllToSecond)
        {
            nX = pPoints[1];
            nLeft = nSecondCount;
            nDelta = pPoints[0] - nX;
            pList = pSecond;
            bFirstPair = false;
        }
        else
        {
            nX = pPoints[0];
            nLeft = nFirstCount;
            nDelta = pPoints[1] - nX;
            bToFirst = true;
            pList = pFirst;
        }
        Edge_140A01810* pEdge = pList->aEdges;
        for (; nLeft; --nLeft, ++pEdge)
        {
            if (nX < pEdge->nX)
            {
                Edge_140A01810* pDest = pEdge + nLeft;
                do
                {
                    --nLeft;
                    *pDest-- = pEdge[nLeft];
                } while (nLeft);
                break;
            }
            if (nX == pEdge->nX)
            {
                if (nDelta < 0)
                {
                    if (nDelta < pEdge->nDelta)
                        pEdge->nDelta = nDelta;
                }
                else if (nDelta > pEdge->nDelta)
                    pEdge->nDelta = nDelta;
                goto Next;
            }
        }
        pEdge->nX = nX;
        pEdge->nDelta = nDelta;
        if (bToFirst)
            ++nFirstCount;
        else
            ++nSecondCount;
    Next:;
    }
    pFirst->nCount = nFirstCount;
    pSecond->nCount = nSecondCount;
}
