// Reserves one more slot in the block pool: counts the request, grows the pool (doubling, at least one) when the
// count passes the capacity, then hands out the current block and the next index in it.
struct Object_1408FE1D0;

struct Object_1408FE1D0
{
    void Create(unsigned int nCount);   // 0x00000001408FE1D0
    void Close();   // 0x00000001408FE020
    char pad00[0x10];
    void* pBlock;                           // 0x10
    char pad18[0x20 - 0x18];
    unsigned int nRequests;                 // 0x20
    unsigned int nCapacity;                 // 0x24
    unsigned int nNext;                     // 0x28
};

// 0x00000001408FDF90
void sub_00000001408FDF90(Object_1408FE1D0* pThis, void** ppBlock, unsigned int* pIndex)
{
    ++pThis->nRequests;
    unsigned int nCapacity = pThis->nCapacity;
    if (pThis->nRequests > nCapacity)
    {
        unsigned int nNewCapacity = nCapacity * 2 > 1 ? nCapacity * 2 : 1;
        if (nNewCapacity > nCapacity)
        {
            if (nCapacity)
                pThis->Close();
            pThis->nCapacity = nNewCapacity;
            pThis->Create(nNewCapacity);
            pThis->nNext = 0;
        }
    }
    *ppBlock = pThis->pBlock;
    unsigned int nIndex = pThis->nNext;
    pThis->nNext = nIndex + 1;
    *pIndex = nIndex;
}
