struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

#include <new>

// A 12-byte element.
#pragma pack(push, 4)
struct Element_140533D80
{
    unsigned long long nValue0;         // 0x00
    int nValue8;                        // 0x08

    Element_140533D80(const Element_140533D80& tOther) : nValue0(tOther.nValue0), nValue8(tOther.nValue8) {}
};
#pragma pack(pop)

// A vector; the top bit of the capacity word says the vector does not own its storage.
struct Vector_140533D80
{
    Element_140533D80* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

inline void Move_140533D80(Element_140533D80* pFirst, Element_140533D80* pLast, Element_140533D80* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Element_140533D80(*pFirst);
}

// Grows the storage to hold at least nRequired elements (by half again at least).
// 0x0000000140533D80
void sub_0000000140533D80(Vector_140533D80* pVector, unsigned long long nRequired)
{
    if (nRequired > pVector->nCapacity)
    {
        unsigned long long nCapacity = (pVector->nCapacity >> 1) + pVector->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pVector->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Element_140533D80* pData = static_cast<Element_140533D80*>(pfnAllocate(pAllocator, nCapacity * sizeof(Element_140533D80), 16));
        Move_140533D80(pVector->pData, pVector->pData + pVector->nSize, pData);
        if (!pVector->bNotOwned)
        {
            Element_140533D80* pOld = pVector->pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pVector->pData = pData;
        pVector->bNotOwned = 0;
    }
}
