struct Allocator_1407E0550;

struct AllocatorVTable_1407E0550
{
    void (*pfUnk00)();
    void* (*pfAlloc)(Allocator_1407E0550* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
};

struct Allocator_1407E0550
{
    const AllocatorVTable_1407E0550* pVTable;
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Span_1407E0550
{
    const unsigned int* pData;              // 0x00
    unsigned long long nCount;              // 0x08
};

// Array of 32-bit values; the capacity's top bit marks storage it does not own.
struct Array_1407E0550
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_1407E0550(const Span_1407E0550& tSource);
};

// Copies the values of a span into newly allocated storage.
// 0x00000001407E0550
Array_1407E0550::Array_1407E0550(const Span_1407E0550& tSource)
    : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0)
{
    const unsigned int* pFirst = tSource.pData;
    const unsigned int* pLast = pFirst + tSource.nCount;
    const unsigned long long nCount = pLast - pFirst;
    Allocator_1407E0550* pAllocator = reinterpret_cast<Allocator_1407E0550*>(sub_0000000140B3AC60());
    void* (*pfAlloc)(Allocator_1407E0550*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    unsigned int* pOut = (unsigned int*)pfAlloc(pAllocator, nCount * sizeof(unsigned int), 16);
    pData = pOut;
    nCapacity = nCount;
    bNotOwned = 0;
    for (; pFirst != pLast; ++pFirst, ++pOut)
        *pOut = *pFirst;
    nSize = nCount;
}
