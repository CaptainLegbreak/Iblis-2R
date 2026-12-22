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

struct Element_140687C20
{
    unsigned long long a[4];
};

struct Vector_140687C20
{
    Element_140687C20* pData;                                 // 0x00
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
            Element_140687C20* pNew = (Element_140687C20*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Element_140687C20), 0x10);
            Element_140687C20* pDest = pNew;
            for (Element_140687C20* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                *pDest = *p;
            if (!bNotOwned)
            {
                Element_140687C20* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    void PushBack(const Element_140687C20* pValue);
};

// Appends a copy of *pValue, which may point into the vector itself.
// 0x0000000140687C20
void Vector_140687C20::PushBack(const Element_140687C20* pValue)
{
    unsigned long long nIndex = pValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Element_140687C20* pSlot = pData + nSize;
    if (nIndex < nSize)
        *pSlot = pData[nIndex];
    else
        *pSlot = *pValue;
    ++nSize;
}
