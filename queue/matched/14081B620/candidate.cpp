struct GlobalAllocator_14081B620
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Values_14081B620
{
    float aValues[4];
};

struct Entry_14081B620
{
    int nKey;                               // 0x00
    Values_14081B620 tValues;               // 0x04
};

struct Array_000000014081B6D0
{
    Entry_14081B620* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage is not ours)
};

void* sub_000000014081B6D0(Array_000000014081B6D0* pThis, unsigned long long nRequired);   // 0x000000014081B6D0

// Makes room for nRequired entries: moves them into new storage, frees the old storage when it was ours, and
// marks the new storage as ours.
// 0x000000014081B620
void sub_000000014081B620(Array_000000014081B6D0* pThis, unsigned long long nRequired)
{
    if (nRequired <= (unsigned long long)(pThis->nCapacity & 0x7FFFFFFFFFFFFFFF))
        return;
    Entry_14081B620* pNew = (Entry_14081B620*)sub_000000014081B6D0(pThis, nRequired);
    Entry_14081B620* pDest = pNew;
    Entry_14081B620* pEnd = pThis->pData + pThis->nSize;
    for (Entry_14081B620* p = pThis->pData; p != pEnd; ++p, ++pDest)
    {
        pDest->nKey = p->nKey;
        pDest->tValues = p->tValues;
    }
    if (pThis->nCapacity >= 0 && pThis->pData)
        reinterpret_cast<GlobalAllocator_14081B620*>(&g_0000000141C1DCD0)->Free(pThis->pData);
    pThis->pData = pNew;
    pThis->nCapacity &= 0x7FFFFFFFFFFFFFFF;
}
