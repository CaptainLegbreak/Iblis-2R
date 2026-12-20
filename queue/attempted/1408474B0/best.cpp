// Moves into an empty array of 0xC0-byte named entries: takes over the other array's storage when it owns it,
// otherwise moves the elements one by one into this array's buffer (allocating when it is too small or owned).
#include <new>

struct IAllocator_415AEB00;
struct IAllocator_415AEB00_VTable
{
    void* pfSlot0;
    void* (*pfAlloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct IAllocator_415AEB00
{
    IAllocator_415AEB00_VTable* pVtbl;          // 0x00
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Element_1408474B0
{
    String_1402A5050 tName;                     // 0x00
    int nValue;                                 // 0xB8
    bool bFlag;                                 // 0xBC

    Element_1408474B0(Element_1408474B0&& other) = default;
};

// The top bit of the capacity word marks storage the array does not own.
struct Array_1408474B0
{
    Element_1408474B0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10

    void MoveFrom(Array_1408474B0& other);
};

// 0x00000001408474B0
void Array_1408474B0::MoveFrom(Array_1408474B0& other)
{
    if (other.nCapacity >= 0)
    {
        pData = other.pData;
        nCapacity &= 0x7FFFFFFFFFFFFFFF;
        nSize = other.nSize;
        nCapacity = other.nCapacity & 0x7FFFFFFFFFFFFFFF;
        other.pData = nullptr;
        other.nSize = 0;
        other.nCapacity &= 0x8000000000000000;
        return;
    }

    nSize = 0;
    Element_1408474B0* pFirst = other.pData;
    Element_1408474B0* pLast = pFirst + other.nSize;
    unsigned long long nCount = pLast - pFirst;
    if (nCount > (unsigned long long)(nCapacity & 0x7FFFFFFFFFFFFFFF) || nCapacity >= 0)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfAlloc = pAllocator->pVtbl->pfAlloc;
        pData = (Element_1408474B0*)pfAlloc(pAllocator, nCount * sizeof(Element_1408474B0), 16);
        nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    Element_1408474B0* pDest = pData;
    for (Element_1408474B0* p = pFirst; p != pLast; ++p, ++pDest)
        new (pDest) Element_1408474B0(static_cast<Element_1408474B0&&>(*p));
    nSize = nCount;
}
