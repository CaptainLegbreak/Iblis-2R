struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct AllocatorTable_1402C4750
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};

// A 0x3E0-byte record, copied by its own copy helper.
struct Record_2C6DE0
{
    unsigned char aBytes[0x3E0];
};
Record_2C6DE0* sub_00000001402C6DE0(Record_2C6DE0* pThis, const Record_2C6DE0* pSource);   // 0x00000001402C6DE0

struct Span_1402C4750
{
    const Record_2C6DE0* pData;             // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_1402C4750
{
    Record_2C6DE0* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

// Builds a record array holding copies of the records in the span.
// 0x00000001402C4750
Array_1402C4750* sub_00000001402C4750(Array_1402C4750* pThis, const Span_1402C4750* pSpan)
{
    pThis->pData = nullptr;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    const Record_2C6DE0* pLast = pSpan->pData + pSpan->nCount;
    const Record_2C6DE0* pFirst = pSpan->pData;
    unsigned long long nCount = pLast - pFirst;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocatorTable_1402C4750* pTable = *reinterpret_cast<AllocatorTable_1402C4750**>(pAllocator);
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pTable->Allocate;
    Record_2C6DE0* pDest = pThis->pData = static_cast<Record_2C6DE0*>(Allocate(pAllocator, nCount * sizeof(Record_2C6DE0), 16));
    pThis->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
    for (Record_2C6DE0* pOut = pDest; pFirst != pLast; ++pOut, ++pFirst)
        sub_00000001402C6DE0(pOut, pFirst);
    pThis->nSize = nCount;
    return pThis;
}
