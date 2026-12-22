#include <atomic>
#include <cstring>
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

struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

struct Shared_14068FDA0
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Shared_14068FDA0(Shared_14068FDA0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};

struct Optional_14068FDA0
{
    union { Shared_14068FDA0 tValue; };             // 0x00
    bool bHasValue;                         // 0x10

    Optional_14068FDA0(Optional_14068FDA0&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (&tValue) Shared_14068FDA0(static_cast<Shared_14068FDA0&&>(tOther.tValue));
    }
};

struct Element_140690660
{
    String_000000014005D060 t00;            // 0x00
    bool b28;                               // 0x28
    bool b29;                               // 0x29
    bool b2A;                               // 0x2A
    String_000000014005D060 t30;            // 0x30
    Optional_14068FDA0 t58;                         // 0x58

    Element_140690660(Element_140690660&&) = default;
};
void sub_0000000140690660(Element_140690660* pFirst, Element_140690660* pLast);   // 0x0000000140690660

struct Vector_000000014068FDA0
{
    Element_140690660* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x000000014068FDA0
void Vector_000000014068FDA0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Element_140690660* pNew = (Element_140690660*)pfnAllocate(pAllocator, nNew * sizeof(Element_140690660), 16);
        Element_140690660* pOut = pNew;
        Element_140690660* pEnd = pData + nSize;
        for (Element_140690660* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Element_140690660(static_cast<Element_140690660&&>(*p));
        sub_0000000140690660(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
