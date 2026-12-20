// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_140183E50
{
    unsigned long long n0;
    unsigned long long n8;
};

// The engine's array of 16-byte elements. Storage it does not own (bNotOwned) is borrowed and never freed.
struct Array_140183E50
{
    Element_140183E50* pData;                  // 0x00
    unsigned long long nCount;                 // 0x08
    unsigned long long nCapacity : 63;         // 0x10
    unsigned long long bNotOwned : 1;

    Array_140183E50(Array_140183E50&& other);
    void Assign(const Element_140183E50* pFirst, const Element_140183E50* pLast);
};

// Fills the empty array with copies of [pFirst, pLast) in storage of its own (LTCG inlined it into the constructor).
__forceinline void Array_140183E50::Assign(const Element_140183E50* pFirst, const Element_140183E50* pLast)
{
    unsigned long long nSize = pLast - pFirst;
    Element_140183E50* pOut = (Element_140183E50*)sub_0000000140BB4BD0()->Allocate(nSize * sizeof(Element_140183E50), 16);
    pData = pOut;
    bNotOwned = 0;
    nCapacity = nSize;
    for (; pFirst != pLast; ++pFirst, ++pOut)
        new (pOut) Element_140183E50(*pFirst);
    nCount = nSize;
}

// Takes the other array's storage when it owns it; borrowed storage is copied into storage of its own instead.
// 0x0000000140183E50
Array_140183E50::Array_140183E50(Array_140183E50&& other)
    : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0)
{
    if (!other.bNotOwned)
    {
        pData = other.pData;
        nCount = other.nCount;
        nCapacity = other.nCapacity;
        other.nCapacity = 0;
        other.pData = nullptr;
        other.nCount = 0;
    }
    else
    {
        Assign(other.pData, other.pData + other.nCount);
    }
}
