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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_140980A30
{
    void* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10

    Inner_140980A30(Inner_140980A30&& tOther)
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

struct Vector2_140980A30
{
    float x;
    float y;
};

struct Element_140980A30
{
    Inner_140980A30 tInner;                     // 0x00
    Vector2_140980A30 tValue;                   // 0x18
    int nValue;                                 // 0x20

    Element_140980A30(Element_140980A30&& tOther)
        : tInner(static_cast<Inner_140980A30&&>(tOther.tInner)), tValue(tOther.tValue), nValue(tOther.nValue)
    {
        tOther.tInner.Clear();
    }
};

struct Vector_140980A30
{
    Element_140980A30* pData;                   // 0x00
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
            Element_140980A30* pNew = (Element_140980A30*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_140980A30), 0x10);
            Element_140980A30* pDest = pNew;
            for (Element_140980A30* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                new (pDest) Element_140980A30(static_cast<Element_140980A30&&>(*p));
            if (!bNotOwned)
            {
                Element_140980A30* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    void PushBack(Element_140980A30* pValue);
};

// Appends *pValue by moving it, which may point into the vector itself.
// 0x0000000140980A30
void Vector_140980A30::PushBack(Element_140980A30* pValue)
{
    long long nIndex = pValue - pData;
    [&]() { if (nSize == nCapacity)
        Reserve(nCapacity + 1); }();
    Element_140980A30* pSlot = pData + nSize;
    if ((unsigned long long)nIndex < nSize)
        new (pSlot) Element_140980A30(static_cast<Element_140980A30&&>(pData[nIndex]));
    else
        new (pSlot) Element_140980A30(static_cast<Element_140980A30&&>(*pValue));
    ++nSize;
}
