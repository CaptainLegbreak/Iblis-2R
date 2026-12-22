struct Edge_140B743A0
{
    unsigned long long nKey;    // 0x00
    int nDelta;                 // 0x08
};

void sub_0000000140B745C0(Edge_140B743A0* pFirst, Edge_140B743A0* pLast, unsigned int nCount, int nDepth);   // 0x0000000140B745C0

struct Coverage_140B743A0
{
    char aPad000[0x128];
    Edge_140B743A0* pEdges;     // 0x128
    unsigned int nEdges;        // 0x130
};

// Sorts the edges by key, sums the deltas of equal keys into a running total, and keeps only the edges where the
// total crosses zero: +1 where it becomes positive, -1 where it stops being positive.
// 0x0000000140B743A0
void sub_0000000140B743A0(Coverage_140B743A0* pThis)
{
    unsigned int nCount = pThis->nEdges;
    Edge_140B743A0* pEnd = pThis->pEdges + nCount;
    sub_0000000140B745C0(pThis->pEdges, pEnd, nCount, 0);
    Edge_140B743A0* pOut = pThis->pEdges;
    int nPrevious = 0;
    for (Edge_140B743A0* pIt = pThis->pEdges; pIt != pEnd;)
    {
        Edge_140B743A0* pFirst = pIt++;
        int nTotal = pFirst->nDelta + nPrevious;
        while (pIt != pEnd && pIt->nKey == pFirst->nKey)
        {
            nTotal += pIt->nDelta;
            ++pIt;
        }
        if (nPrevious <= 0)
        {
            if (nTotal > 0)
            {
                unsigned long long nKey = pFirst->nKey;
                pOut->nDelta = 1;
                pOut->nKey = nKey;
                ++pOut;
            }
        }
        else if (nTotal <= 0)
        {
            unsigned long long nKey = pFirst->nKey;
            pOut->nDelta = -1;
            pOut->nKey = nKey;
            ++pOut;
        }
        nPrevious = nTotal;
    }
    pThis->nEdges = (unsigned int)(pOut - pThis->pEdges);
}
