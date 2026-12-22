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

// A string with its own 0x9B-byte buffer; 0x1402A5050 moves it.
struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct RefCount_140888D50;

// A shared pointer: moving it takes the pointers over and clears the source.
struct Shared_140888D50
{
    void* pObject;                              // 0x00
    RefCount_140888D50* pRefCount;              // 0x08

    Shared_140888D50(Shared_140888D50&& other) : pObject(other.pObject), pRefCount(other.pRefCount)
    {
        other.pObject = nullptr;
        other.pRefCount = nullptr;
    }
};

// A 0xD0-byte element: a shared pointer, a named buffer and a trailing value.
struct Element_140888D50
{
    Shared_140888D50 tShared;                   // 0x00
    String_1402A5050 tName;                     // 0x10
    unsigned long long nValue;                  // 0xC8

    Element_140888D50(Element_140888D50&& other)
        : tShared(static_cast<Shared_140888D50&&>(other.tShared)), tName(static_cast<String_1402A5050&&>(other.tName)), nValue(other.nValue)
    {
    }
};

struct Element_1408B5020;
void sub_00000001408B5020(Element_1408B5020* pFirst, Element_1408B5020* pLast);   // 0x00000001408B5020

struct Vector_140888D50
{
    Element_140888D50* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the storage to hold at least nRequired elements (by half again at least), moving the elements over.
// 0x0000000140888D50
void Vector_140888D50::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = (nCapacity >> 1) + nCapacity;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Element_140888D50* pNew = (Element_140888D50*)pfnAlloc(pAllocator, nNew * sizeof(Element_140888D50), 0x10);
        Element_140888D50* pDest = pNew;
        for (Element_140888D50* p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
            new (pDest) Element_140888D50(static_cast<Element_140888D50&&>(*p));
        sub_00000001408B5020((Element_1408B5020*)pData, (Element_1408B5020*)(pData + nSize));
        if (!bNotOwned)
        {
            Element_140888D50* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
