// Reserves one more slot in the block pool: counts the request, grows the pool (doubling, at least one) when the
// count passes the capacity, then hands out the current block and the next index in it.
struct Pool_1408FDF90;
void sub_00000001408FE020(Pool_1408FDF90* pPool);   // 0x00000001408FE020
void sub_00000001408FE1D0(Pool_1408FDF90* pPool, unsigned int nCapacity);   // 0x00000001408FE1D0

struct Pool_1408FDF90
{
    char pad00[0x10];
    void* pBlock;                           // 0x10
    char pad18[0x20 - 0x18];
    unsigned int nRequests;                 // 0x20
    unsigned int nCapacity;                 // 0x24
    unsigned int nNext;                     // 0x28
};

// 0x00000001408FDF90
void sub_00000001408FDF90(Pool_1408FDF90* pThis, void** ppBlock, unsigned int* pIndex)
{
    ++pThis->nRequests;
    unsigned int nCapacity = pThis->nCapacity;
    if (pThis->nRequests > nCapacity)
    {
        unsigned int nNewCapacity = nCapacity * 2 > 1 ? nCapacity * 2 : 1;
        if (nNewCapacity > nCapacity)
        {
            if (nCapacity)
                sub_00000001408FE020(pThis);
            pThis->nCapacity = nNewCapacity;
            sub_00000001408FE1D0(pThis, nNewCapacity);
            pThis->nNext = 0;
        }
    }
    *ppBlock = pThis->pBlock;
    unsigned int nIndex = pThis->nNext;
    pThis->nNext = nIndex + 1;
    *pIndex = nIndex;
}
