// Moves into an empty array of 0xB8-byte strings: takes over the other array's storage when it owns it,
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

// The top bit of the capacity word marks storage the array does not own.
struct Array_14070EED0
{
    String_1402A5050* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10

    void MoveFrom(Array_14070EED0& other);
};

// 0x000000014070EED0
void Array_14070EED0::MoveFrom(Array_14070EED0& other)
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
    String_1402A5050* pFirst = other.pData;
    String_1402A5050* pLast = pFirst + other.nSize;
    unsigned long long nCount = pLast - pFirst;
    if (nCount > (unsigned long long)(nCapacity & 0x7FFFFFFFFFFFFFFF) || nCapacity >= 0)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfAlloc = pAllocator->pVtbl->pfAlloc;
        pData = (String_1402A5050*)pfAlloc(pAllocator, nCount * sizeof(String_1402A5050), 16);
        nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    String_1402A5050* pDest = pData;
    for (String_1402A5050* p = pFirst; p != pLast; ++p, ++pDest)
        new (pDest) String_1402A5050(static_cast<String_1402A5050&&>(*p));
    nSize = nCount;
}
