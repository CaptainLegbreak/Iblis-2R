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

struct Element_140618230
{
    unsigned long long a[4];
};

struct Vector_140618230
{
    Element_140618230* pData;                                 // 0x00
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
            Element_140618230* pNew = (Element_140618230*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Element_140618230), 0x10);
            Element_140618230* pDest = pNew;
            for (Element_140618230* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                *pDest = *p;
            if (!bNotOwned)
            {
                Element_140618230* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    void PushBack(const Element_140618230* pValue);
};

// Appends a copy of *pValue, which may point into the vector itself.
// 0x0000000140618230
void Vector_140618230::PushBack(const Element_140618230* pValue)
{
    unsigned long long nIndex = pValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_140618230* pSlot = pData + nSize;
    if (nIndex < nSize)
        *pSlot = pData[nIndex];
    else
        *pSlot = *pValue;
    ++nSize;
}
