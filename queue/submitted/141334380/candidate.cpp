using Size = unsigned long long;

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

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_141334380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    char unk0x10[0x18];
};

struct Node_140086D30
{
    Node_140086D30* pNext;                  // 0x00
    String_141334380 tKey;                  // 0x08
    String_141334380 tValue;                // 0x30
};

struct Set_140086D30
{
    unsigned long long nBucketCount;        // 0x00
    Node_140086D30** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct Pair_141334380
{
    String_141334380 tKey;                  // 0x00
    String_141334380 tValue;                // 0x28
};
static __forceinline void CopyPair(Pair_141334380* pTo, const Pair_141334380& tFrom)
{
    sub_000000014005CDA0((String_140035890*)&pTo->tKey, tFrom.tKey.pData, tFrom.tKey.nSize);
    sub_000000014005CDA0((String_140035890*)&pTo->tValue, tFrom.tValue.pData, tFrom.tValue.nSize);
}
// Copy constructor of a blz hash map from string to string: same bucket count, load factor and size; each chain copied
// node by node.
// 0x0000000141334380
Set_140086D30* sub_0000000141334380(Set_140086D30* pThis, const Set_140086D30* pOther)
{
    unsigned long long nBuckets = pOther->nBucketCount;
    pThis->nBucketCount = nBuckets;
    pThis->nSize = pOther->nSize;
    pThis->ppBuckets = nullptr;
    pThis->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_0000000140086D30(pThis, nBuckets);
    if (pOther->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            Node_140086D30** ppBuckets = pThis->ppBuckets;
            for (Node_140086D30* pNode = pOther->ppBuckets[i]; pNode; pNode = pNode->pNext)
            {
                DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
                void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
                Node_140086D30* pCopy = static_cast<Node_140086D30*>(pfAlloc(pAllocator, sizeof(Node_140086D30), 16));
                pCopy->pNext = ppBuckets[i];
                CopyPair((Pair_141334380*)&pCopy->tKey, *(const Pair_141334380*)&pNode->tKey);
                ppBuckets[i] = pCopy;
            }
        }
    }
    return pThis;
}
