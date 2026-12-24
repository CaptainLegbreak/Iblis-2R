// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
    void* pSlot2;
    void* pSlot3;
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

inline void Release(void* pMemory)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->Free(pAllocator, pMemory);
}

struct Element_14046C780
{
    long long nKey;                         // 0x00
    int nValue;                             // 0x08

    Element_14046C780(const Element_14046C780& tOther) : nKey(tOther.nKey), nValue(tOther.nValue) {}
};

struct MoveIterator_14046C780
{
    Element_14046C780* p;
    MoveIterator_14046C780(Element_14046C780* pItem) : p(pItem) {}
    Element_14046C780&& operator*() const { return (Element_14046C780&&)*p; }
    MoveIterator_14046C780& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_14046C780& t) const { return p != t.p; }
    long long operator-(const MoveIterator_14046C780& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_14046C780 tBegin, MoveIterator_14046C780 tEnd, Element_14046C780* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_14046C780(*tBegin);
}

struct Array_14046C780
{
    Element_14046C780* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Assign(MoveIterator_14046C780 tBegin, MoveIterator_14046C780 tEnd)
    {
        const unsigned long long nCount = tEnd - tBegin;
        if (nCount > nCapacity || !bNotOwned)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            auto pfnAlloc = pAllocator->pVtbl->Alloc;
            pData = static_cast<Element_14046C780*>(pfnAlloc(pAllocator, nCount * sizeof(Element_14046C780), 16));
            bNotOwned = 0;
            nCapacity = nCount;
        }
        CopyRange(tBegin, tEnd, pData);
        nSize = nCount;
    }

    __forceinline Array_14046C780& operator=(Array_14046C780&& tOther)
    {
        if (this != &tOther)
        {
            if (!bNotOwned)
            {
                void* pMemory = pData;
                Release(pMemory);
                pData = nullptr;
            }
            if (!tOther.bNotOwned)
            {
                pData = tOther.pData;
                bNotOwned = 0;
                nSize = tOther.nSize;
                nCapacity = tOther.nCapacity;
                tOther.pData = nullptr;
                tOther.nSize = 0;
                tOther.nCapacity = 0;
            }
            else
            {
                nSize = 0;
                Assign(MoveIterator_14046C780(tOther.pData), MoveIterator_14046C780(tOther.pData + tOther.nSize));
            }
        }
        return *this;
    }
};

struct AiPetParams
{
    int n00;                             // 0x00
    int n04;                             // 0x04
    int n08;                             // 0x08
    int n0C;                             // 0x0C
    int n10;                             // 0x10
    short n14;                           // 0x14
    int n18;                             // 0x18
    unsigned char n1C;                   // 0x1C
    int n20;                             // 0x20
    int n24;                             // 0x24
    unsigned char n28;                   // 0x28
    int n2C;                             // 0x2C
    int n30;                             // 0x30
    int n34;                             // 0x34
    int n38;                             // 0x38
    int n3C;                             // 0x3C
    int n40;                             // 0x40
    int n44;                             // 0x44
    int n48;                             // 0x48
    int n4C;                             // 0x4C
    long long n50;                       // 0x50
    int n58;                             // 0x58
    int n5C;                             // 0x5C
    int n60;                             // 0x60
    int n64;                             // 0x64
    int n68;                             // 0x68
    int n6C;                             // 0x6C
    int n70;                             // 0x70
    Array_14046C780 tPets;                  // 0x78
};

// Takes the parameters over, and the list of pets with its storage when that isn't in place.
// 0x000000014046C780
AiPetParams* sub_000000014046C780(AiPetParams* pThis, AiPetParams* pOther)
{
    pThis->n00 = pOther->n00;
    pThis->n04 = pOther->n04;
    pThis->n08 = pOther->n08;
    pThis->n0C = pOther->n0C;
    pThis->n10 = pOther->n10;
    pThis->n14 = pOther->n14;
    pThis->n18 = pOther->n18;
    pThis->n1C = pOther->n1C;
    pThis->n20 = pOther->n20;
    pThis->n24 = pOther->n24;
    pThis->n28 = pOther->n28;
    pThis->n2C = pOther->n2C;
    pThis->n30 = pOther->n30;
    pThis->n34 = pOther->n34;
    pThis->n38 = pOther->n38;
    pThis->n3C = pOther->n3C;
    pThis->n40 = pOther->n40;
    pThis->n44 = pOther->n44;
    pThis->n48 = pOther->n48;
    pThis->n4C = pOther->n4C;
    pThis->n50 = pOther->n50;
    pThis->n58 = pOther->n58;
    pThis->n5C = pOther->n5C;
    pThis->n60 = pOther->n60;
    pThis->n64 = pOther->n64;
    pThis->n68 = pOther->n68;
    pThis->n6C = pOther->n6C;
    pThis->n70 = pOther->n70;
    pThis->tPets = static_cast<Array_14046C780&&>(pOther->tPets);
    return pThis;
}
