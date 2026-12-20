struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct View_140111C30
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                          // +0x00
    int nKey;                                        // +0x08
    int nValue;                                        // +0x0C
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;                   // +0x00
    BlzIntHashNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18
};

void sub_0000000140097090_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140097090

struct Record_1405C5C40
{
    String_140035890 tName;                 // 0x00
    char unk28[0xB8 - 0x28];
    BlzIntHashTable tSet;                   // 0xB8
};

// Copies a record: its name, then its blz hash set of ints (same bucket count, each chain copied node by node).
// 0x00000001405C5C40
Record_1405C5C40* sub_00000001405C5C40(Record_1405C5C40* pThis, const Record_1405C5C40* pOther)
{
    sub_0000000140111C30(&pThis->tName, reinterpret_cast<const View_140111C30*>(&pOther->tName));
    BlzIntHashTable* pSet = &pThis->tSet;
    unsigned long long nBuckets = pOther->tSet.nBucketCount;
    pSet->nBucketCount = nBuckets;
    pSet->nSize = pOther->tSet.nSize;
    pSet->ppBuckets = nullptr;
    pSet->fMaxLoadFactor = pOther->tSet.fMaxLoadFactor;
    sub_0000000140097090_Rehash(pSet, nBuckets);
    if (pOther->tSet.ppBuckets)
    {
        for (unsigned long long i = 0; i < pSet->nBucketCount; ++i)
        {
            BlzIntHashNode** ppBuckets = pSet->ppBuckets;
            for (BlzIntHashNode* pNode = pOther->tSet.ppBuckets[i]; pNode; pNode = pNode->pNext)
            {
                DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
                void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
                BlzIntHashNode* pCopy = static_cast<BlzIntHashNode*>(pfAlloc(pAllocator, sizeof(BlzIntHashNode), 16));
                pCopy->pNext = ppBuckets[i];
                pCopy->nKey = pNode->nKey;
                ppBuckets[i] = pCopy;
            }
        }
    }
    return pThis;
}
