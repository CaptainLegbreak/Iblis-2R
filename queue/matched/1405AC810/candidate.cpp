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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1405AC810
{
    void* p00;
    unsigned long long n08;

    Element_1405AC810()
    {
    }
    Element_1405AC810(const Element_1405AC810& other)
        : p00(other.p00), n08(other.n08)
    {
    }
};

struct Vector_1405AC810
{
    Element_1405AC810* pData;                                 // 0x00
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
            Element_1405AC810* pNew = (Element_1405AC810*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_1405AC810), 0x10);
            Element_1405AC810* pDest = pNew;
            for (Element_1405AC810* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                new (pDest) Element_1405AC810(*p);
            if (!bNotOwned)
            {
                Element_1405AC810* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    void PushBack(const Element_1405AC810* pValue);
};

// Appends a copy of *pValue, which may point into the vector itself.
// 0x00000001405AC810
void Vector_1405AC810::PushBack(const Element_1405AC810* pValue)
{
    unsigned long long nIndex = pValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_1405AC810* pSlot = pData + nSize;
    if (nIndex < nSize)
        new (pSlot) Element_1405AC810(pData[nIndex]);
    else
        new (pSlot) Element_1405AC810(*pValue);
    ++nSize;
}
