// Grows an array of 24-byte plain elements to hold at least nRequired (by half again, at least to nRequired):
// copies the elements into the new block, frees the old block when the array owned it and marks the new block
// owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140A2C7C0
{
    unsigned long long a[3];
};

struct Array_140A2C7C0
{
    Element_140A2C7C0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x0000000140A2C7C0
void sub_0000000140A2C7C0(Array_140A2C7C0* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    Element_140A2C7C0* pNew = (Element_140A2C7C0*)sub_0000000140BB4BD0()->Allocate(nCapacity * sizeof(Element_140A2C7C0), 16);
    Element_140A2C7C0* pOut = pNew;
    for (Element_140A2C7C0* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        *pOut = *pIt;
    if (!pThis->bNotOwned)
    {
        Element_140A2C7C0* pOld = pThis->pData;
        sub_0000000140BB4BD0()->Free(pOld);
    }
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
