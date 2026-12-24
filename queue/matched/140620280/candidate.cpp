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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

struct Shared_140620280
{
    void* pObject;                          // 0x00
    void* pRep;                             // 0x08

    Shared_140620280(Shared_140620280&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};

struct Optional_140620280
{
    union { Shared_140620280 tValue; };             // 0x00
    bool bHasValue;                         // 0x10

    Optional_140620280(Optional_140620280&& tOther) : bHasValue(tOther.bHasValue)
    {
        if (bHasValue)
            new (&tValue) Shared_140620280(static_cast<Shared_140620280&&>(tOther.tValue));
    }
};

struct Element_140620B40
{
    String_000000014005D040 t00;            // 0x00
    bool b28;                               // 0x28
    bool b29;                               // 0x29
    bool b2A;                               // 0x2A
    String_000000014005D040 t30;            // 0x30
    Optional_140620280 t58;                         // 0x58

    Element_140620B40(Element_140620B40&&) = default;
};
void sub_0000000140620B40(Element_140620B40* pFirst, Element_140620B40* pLast);   // 0x0000000140620B40

struct Vector_0000000140620280
{
    Element_140620B40* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x0000000140620280
void Vector_0000000140620280::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Element_140620B40* pNew = (Element_140620B40*)pfnAllocate(pAllocator, nNew * sizeof(Element_140620B40), 16);
        Element_140620B40* pOut = pNew;
        Element_140620B40* pEnd = pData + nSize;
        for (Element_140620B40* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Element_140620B40(static_cast<Element_140620B40&&>(*p));
        sub_0000000140620B40(pData, pData + nSize);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
