// Reserves one more slot in the block pool: counts the request, grows the pool (doubling, at least one) when the
// count passes the capacity, then hands out the current block and the next index in it.
struct Object_14088CC30;

struct Object_14088CC30
{
    void Create(unsigned int nCount);   // 0x000000014088CC30
    void Close();   // 0x000000014088CA80
    char pad00[0x10];
    void* pBlock;                           // 0x10
    char pad18[0x20 - 0x18];
    unsigned int nRequests;                 // 0x20
    unsigned int nCapacity;                 // 0x24
    unsigned int nNext;                     // 0x28
};

// 0x000000014088C9F0
void sub_000000014088C9F0(Object_14088CC30* pThis, void** ppBlock, unsigned int* pIndex)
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
