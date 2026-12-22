struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A plain 0x44-byte record.
struct Record_14024D1A0
{
    int aValues[17];                            // 0x00
};

const unsigned long long kCapacityMask_14024D1A0 = 0x7FFFFFFFFFFFFFFF;

struct RecordArray_14024D1A0
{
    Record_14024D1A0* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10, top bit set: storage it does not own

    void MoveFrom(RecordArray_14024D1A0& other);
};

// Takes the other array's contents: owned storage is taken over and the other array left empty (keeping its
// ownership bit); storage it does not own is copied, into new storage unless this array's own unowned storage is
// already big enough.
// 0x000000014024D1A0
void RecordArray_14024D1A0::MoveFrom(RecordArray_14024D1A0& other)
{
    if ((long long)other.nCapacity >= 0)
    {
        Record_14024D1A0* p = other.pData;
        nCapacity &= kCapacityMask_14024D1A0;
        pData = p;
        nSize = other.nSize;
        nCapacity = other.nCapacity & kCapacityMask_14024D1A0;
        other.pData = nullptr;
        other.nSize = 0;
        other.nCapacity &= ~kCapacityMask_14024D1A0;
        return;
    }
    nSize = 0;
    const Record_14024D1A0* pBegin = other.pData;
    const Record_14024D1A0* pEnd = other.pData + other.nSize;
    unsigned long long nCount = pEnd - pBegin;
    if (nCount > (nCapacity & kCapacityMask_14024D1A0) || (long long)nCapacity >= 0)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
        pData = (Record_14024D1A0*)pfnAlloc(pAllocator, nCount * sizeof(Record_14024D1A0), 0x10);
        nCapacity = nCount & kCapacityMask_14024D1A0;
    }
    Record_14024D1A0* pTo = pData;
    for (const Record_14024D1A0* p = pBegin; p != pEnd; ++p, ++pTo)
        *pTo = *p;
    nSize = nCount;
}
