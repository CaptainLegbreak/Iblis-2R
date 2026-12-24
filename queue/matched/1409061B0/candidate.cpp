// Grows an array of 44-byte elements to hold at least nRequired (by half again, at least to nRequired): copies
// the elements into a new block from the global allocator, frees the old block when the array owned it and marks
// the new block owned.
struct GlobalAllocator_1409061B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Element_1409061B0
{
    int aValues[11];
};

struct Array_1409061B0
{
    Element_1409061B0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x00000001409061B0
void sub_00000001409061B0(Array_1409061B0* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    const unsigned long long nSize = nCapacity * sizeof(Element_1409061B0);
    Element_1409061B0* pNew;
    if (nSize == 0)
        pNew = nullptr;
    else
        pNew = (Element_1409061B0*)reinterpret_cast<GlobalAllocator_1409061B0*>(&g_0000000141C1DCD0)->Allocate(nSize, 4);
    Element_1409061B0* pOut = pNew;
    for (Element_1409061B0* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        *pOut = *pIt;
    if (!pThis->bNotOwned && pThis->pData)
        reinterpret_cast<GlobalAllocator_1409061B0*>(&g_0000000141C1DCD0)->Free(pThis->pData);
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
