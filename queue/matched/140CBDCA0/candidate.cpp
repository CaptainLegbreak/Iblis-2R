struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct AllocatorTable_140CBDCA0
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
};

// A 0x1E8-byte record, copied by its own copy helper.
struct Record_CBDF60
{
    unsigned char aBytes[0x1E8];
};
Record_CBDF60* sub_0000000140CBDF60(Record_CBDF60* pThis, const Record_CBDF60* pSource);   // 0x0000000140CBDF60

struct Span_140CBDCA0
{
    const Record_CBDF60* pData;             // 0x00
    unsigned long long nCount;              // 0x08
};

struct Array_140CBDCA0
{
    Record_CBDF60* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

// Builds a record array holding copies of the records in the span.
// 0x0000000140CBDCA0
Array_140CBDCA0* sub_0000000140CBDCA0(Array_140CBDCA0* pThis, const Span_140CBDCA0* pSpan)
{
    pThis->pData = nullptr;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    const Record_CBDF60* pLast = pSpan->pData + pSpan->nCount;
    const Record_CBDF60* pFirst = pSpan->pData;
    unsigned long long nCount = pLast - pFirst;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocatorTable_140CBDCA0* pTable = *reinterpret_cast<AllocatorTable_140CBDCA0**>(pAllocator);
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = pTable->Allocate;
    Record_CBDF60* pDest = pThis->pData = static_cast<Record_CBDF60*>(Allocate(pAllocator, nCount * sizeof(Record_CBDF60), 16));
    pThis->nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
    for (Record_CBDF60* pOut = pDest; pFirst != pLast; ++pOut, ++pFirst)
        sub_0000000140CBDF60(pOut, pFirst);
    pThis->nSize = nCount;
    return pThis;
}
