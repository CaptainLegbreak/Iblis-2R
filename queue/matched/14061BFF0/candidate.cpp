#include <new>
// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14061BFF0
{
    void* p00;
    unsigned long long n08;

    Element_14061BFF0()
    {
    }
    Element_14061BFF0(const Element_14061BFF0& other)
        : p00(other.p00), n08(other.n08)
    {
    }
};

struct Vector_14061BFF0
{
    Element_14061BFF0* pData;                                 // 0x00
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
            Element_14061BFF0* pNew = (Element_14061BFF0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_14061BFF0), 0x10);
            Element_14061BFF0* pDest = pNew;
            for (Element_14061BFF0* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                new (pDest) Element_14061BFF0(*p);
            if (!bNotOwned)
            {
                Element_14061BFF0* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    void PushBack(const Element_14061BFF0* pValue);
};

// Appends a copy of *pValue, which may point into the vector itself.
// 0x000000014061BFF0
void Vector_14061BFF0::PushBack(const Element_14061BFF0* pValue)
{
    unsigned long long nIndex = pValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_14061BFF0* pSlot = pData + nSize;
    if (nIndex < nSize)
        new (pSlot) Element_14061BFF0(pData[nIndex]);
    else
        new (pSlot) Element_14061BFF0(*pValue);
    ++nSize;
}
