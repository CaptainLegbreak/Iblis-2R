// iblis: std:c++17
// Grows the array of 16-byte elements to hold at least nRequired (by half again, at least to nRequired): copies the
// elements into the new block, frees the old one when the array owned it, and marks the new block owned.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140140750
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    bool b08;                               // 0x08
    int n0C;                                // 0x0C

    Element_140140750(const Element_140140750& tOther)
    {
        n0C = tOther.n0C;
        b08 = tOther.b08;
        n04 = tOther.n04;
        n00 = tOther.n00;
    }
};

struct Array_140140750
{
    Element_140140750* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x0000000140140750
void sub_0000000140140750(Array_140140750* pThis, unsigned long long nRequired)
{
    if (nRequired > pThis->nCapacity)
    {
        unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pThis->nCapacity = nCapacity;
        Element_140140750* pNew = (Element_140140750*)sub_0000000140B3AC60()->Allocate(nCapacity * sizeof(Element_140140750), 16);
        Element_140140750* pOut = pNew;
        for (Element_140140750* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        {
            new (pOut) Element_140140750(*pIt);
        }
        if (!pThis->bNotOwned)
        {
            void* pOld = pThis->pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pThis->pData = pNew;
        pThis->bNotOwned = 0;
    }
}
