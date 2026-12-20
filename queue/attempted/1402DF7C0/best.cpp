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

// A 12-byte element.
struct Element_1402DF7C0
{
    int n00;                                    // 0x00
    unsigned char n04;                          // 0x04
    unsigned short n06;                         // 0x06
    int n08;                                    // 0x08

    Element_1402DF7C0(const Element_1402DF7C0& other)
        : n00(other.n00), n04(other.n04), n06(other.n06), n08(other.n08)
    {
    }
};

// A vector whose storage is not its own while bit 63 of the capacity is set.
struct Vector_1402DF7C0
{
    Element_1402DF7C0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

};

// Move constructor: takes over owned storage, or copies the elements into new storage when the other vector does
// not own its storage.
// 0x00000001402DF7C0
Vector_1402DF7C0* sub_00000001402DF7C0(Vector_1402DF7C0* pThis, Vector_1402DF7C0& other)
{
    pThis->pData = 0;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    pThis->bNotOwned = 0;
    Element_1402DF7C0* pOther = other.pData;
    if (!other.bNotOwned)
    {
        pThis->pData = pOther;
        pThis->nSize = other.nSize;
        pThis->nCapacity = other.nCapacity;
        other.nCapacity = 0;
        other.pData = 0;
        other.nSize = 0;
    }
    else
    {
        Element_1402DF7C0* pEnd = pOther + other.nSize;
        unsigned long long nCount = pEnd - pOther;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Element_1402DF7C0* pDest = (Element_1402DF7C0*)pfnAllocate(pAllocator, nCount * sizeof(Element_1402DF7C0), 16);
        pThis->pData = pDest;
        pThis->nCapacity = nCount;
        pThis->bNotOwned = 0;
        for (; pOther != pEnd; ++pOther, ++pDest)
            new (pDest) Element_1402DF7C0(*pOther);
        pThis->nSize = nCount;
    }
    return pThis;
}
