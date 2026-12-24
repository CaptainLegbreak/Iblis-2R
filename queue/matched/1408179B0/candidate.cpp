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

// A string with its own 0x9B-byte buffer; 0x14025D300 moves it.
struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

struct RefCount_1408179B0;

// A shared pointer: moving it takes the pointers over and clears the source.
struct Shared_1408179B0
{
    void* pObject;                              // 0x00
    RefCount_1408179B0* pRefCount;              // 0x08

    Shared_1408179B0(Shared_1408179B0&& other) : pObject(other.pObject), pRefCount(other.pRefCount)
    {
        other.pObject = nullptr;
        other.pRefCount = nullptr;
    }
};

// A 0xD0-byte element: a shared pointer, a named buffer and a trailing value.
struct Element_1408179B0
{
    Shared_1408179B0 tShared;                   // 0x00
    String_14025D300 tName;                     // 0x10
    unsigned long long nValue;                  // 0xC8

    Element_1408179B0(Element_1408179B0&& other)
        : tShared(static_cast<Shared_1408179B0&&>(other.tShared)), tName(static_cast<String_14025D300&&>(other.tName)), nValue(other.nValue)
    {
    }
};

struct Element_140843C20;
void sub_0000000140843C20(Element_140843C20* pFirst, Element_140843C20* pLast);   // 0x0000000140843C20

struct Vector_1408179B0
{
    Element_1408179B0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least), moving the elements over.
// 0x00000001408179B0
void Vector_1408179B0::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Element_1408179B0* pNew = (Element_1408179B0*)pfnAlloc(pAllocator, nNew * sizeof(Element_1408179B0), 0x10);
        Element_1408179B0* pDest = pNew;
        for (Element_1408179B0* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) Element_1408179B0(static_cast<Element_1408179B0&&>(*p));
        sub_0000000140843C20((Element_140843C20*)pData, (Element_140843C20*)(pData + nSize));
        if (!bNotOwned)
        {
            Element_1408179B0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
