struct GlobalAllocator_140865E70
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Array_140865E70
{
    unsigned int* pData;                        // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the capacity by half (at least to nRequired) and allocates the new storage.
inline unsigned int* ARRAY_Grow_140865E70(Array_140865E70* pThis, unsigned long long nRequired)
{
    unsigned long long nCapacity = pThis->nCapacity + (pThis->nCapacity >> 1);
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    unsigned long long nBytes = nCapacity * sizeof(unsigned int);
    if (!nBytes)
        return nullptr;
    return (unsigned int*)reinterpret_cast<GlobalAllocator_140865E70*>(&g_0000000141C1DCD0)->Alloc(nBytes, 4);
}

// Makes room for nRequired values: moves them into new storage, frees the old storage when it was ours, and
// marks the new storage as ours.
// 0x0000000140865E70
void sub_0000000140865E70(Array_140865E70* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned int* pNew = ARRAY_Grow_140865E70(pThis, nRequired);
    unsigned int* pDest = pNew;
    unsigned int* pEnd = pThis->pData + pThis->nSize;
    for (unsigned int* p = pThis->pData; p != pEnd; ++p, ++pDest)
        *pDest = *p;
    if (!pThis->bNotOwned && pThis->pData)
        reinterpret_cast<GlobalAllocator_140865E70*>(&g_0000000141C1DCD0)->Free(pThis->pData);
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
