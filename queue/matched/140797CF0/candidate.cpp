// A heap entry: its slot in the heap and its key.
struct HeapNode_140797CF0
{
    int nIndex;                         // 0x00
    float fKey;                         // 0x04
};

// A binary min-heap of node pointers.
struct Heap_140797CF0
{
    HeapNode_140797CF0** pData;         // 0x00
    int nCapacity;                      // 0x08
    int nSize;                          // 0x0C
};

// Sifts the node at nIndex down until neither child has a smaller key.
// 0x0000000140797CF0
void sub_0000000140797CF0(Heap_140797CF0* pHeap, int nIndex)
{
    int nLeft = 2 * nIndex + 1;
    int nRight = 2 * nIndex + 2;
    int nSmallest = nIndex;
    if (nLeft < pHeap->nSize && pHeap->pData[nIndex]->fKey > pHeap->pData[nLeft]->fKey)
        nSmallest = nLeft;
    if (nRight < pHeap->nSize && pHeap->pData[nSmallest]->fKey > pHeap->pData[nRight]->fKey)
        nSmallest = nRight;
    if (nSmallest != nIndex)
    {
        HeapNode_140797CF0* pNode = pHeap->pData[nIndex];
        pHeap->pData[nIndex] = pHeap->pData[nSmallest];
        pHeap->pData[nSmallest] = pNode;
        pHeap->pData[nIndex]->nIndex = nIndex;
        pHeap->pData[nSmallest]->nIndex = nSmallest;
        sub_0000000140797CF0(pHeap, nSmallest);
    }
}
