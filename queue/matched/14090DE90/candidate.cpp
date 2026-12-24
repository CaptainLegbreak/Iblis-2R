// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Inner_14090DE90
{
    void* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10

    Inner_14090DE90(Inner_14090DE90&& tOther)
        : pData(nullptr), nSize(0), nCapacity(0)
    {
        pData = tOther.pData;
        nSize = tOther.nSize;
        nCapacity = tOther.nCapacity;
    }

    void Clear()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};

struct Vector2_14090DE90
{
    float x;
    float y;
};

struct Element_14090DE90
{
    Inner_14090DE90 tInner;                     // 0x00
    Vector2_14090DE90 tValue;                   // 0x18
    int nValue;                                 // 0x20

    Element_14090DE90(Element_14090DE90&& tOther)
        : tInner(static_cast<Inner_14090DE90&&>(tOther.tInner)), tValue(tOther.tValue), nValue(tOther.nValue)
    {
        tOther.tInner.Clear();
    }
};

struct Vector_14090DE90
{
    Element_14090DE90* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Element_14090DE90* pNew = (Element_14090DE90*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_14090DE90), 0x10);
            Element_14090DE90* pDest = pNew;
            for (Element_14090DE90* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                new (pDest) Element_14090DE90(static_cast<Element_14090DE90&&>(*p));
            if (!bNotOwned)
            {
                Element_14090DE90* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    void PushBack(Element_14090DE90* pValue);
};

// Appends *pValue by moving it, which may point into the vector itself.
// 0x000000014090DE90
void Vector_14090DE90::PushBack(Element_14090DE90* pValue)
{
    long long nIndex = pValue - pData;
    [&]() { if (nSize == nCapacity)
        Reserve(nCapacity + 1); }();
    Element_14090DE90* pSlot = pData + nSize;
    if ((unsigned long long)nIndex < nSize)
        new (pSlot) Element_14090DE90(static_cast<Element_14090DE90&&>(pData[nIndex]));
    else
        new (pSlot) Element_14090DE90(static_cast<Element_14090DE90&&>(*pValue));
    ++nSize;
}
