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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1409B9BB0
{
    unsigned long long a[3];
};

struct Array_1409B9BB0
{
    Element_1409B9BB0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x00000001409B9BB0
void sub_00000001409B9BB0(Array_1409B9BB0* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    Element_1409B9BB0* pNew = (Element_1409B9BB0*)sub_0000000140B3AC60()->Allocate(nCapacity * sizeof(Element_1409B9BB0), 16);
    Element_1409B9BB0* pOut = pNew;
    for (Element_1409B9BB0* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        *pOut = *pIt;
    if (!pThis->bNotOwned)
    {
        Element_1409B9BB0* pOld = pThis->pData;
        sub_0000000140B3AC60()->Free(pOld);
    }
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
