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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1412AD8B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    char unk0x10[0x18];
};

struct Node_140077F70
{
    Node_140077F70* pNext;                  // 0x00
    String_1412AD8B0 tKey;                  // 0x08
    String_1412AD8B0 tValue;                // 0x30
};

struct Set_140077F70
{
    unsigned long long nBucketCount;        // 0x00
    Node_140077F70** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
void sub_0000000140077F70(Set_140077F70* pHash, unsigned long long nBuckets);   // 0x0000000140077F70

struct Pair_1412AD8B0
{
    String_1412AD8B0 tKey;                  // 0x00
    String_1412AD8B0 tValue;                // 0x28
};
static __forceinline void CopyPair(Pair_1412AD8B0* pTo, const Pair_1412AD8B0& tFrom)
{
    sub_000000014005CDB0((String_1400357E0*)&pTo->tKey, tFrom.tKey.pData, tFrom.tKey.nSize);
    sub_000000014005CDB0((String_1400357E0*)&pTo->tValue, tFrom.tValue.pData, tFrom.tValue.nSize);
}
// Copy constructor of a blz hash map from string to string: same bucket count, load factor and size; each chain copied
// node by node.
// 0x00000001412AD8B0
Set_140077F70* sub_00000001412AD8B0(Set_140077F70* pThis, const Set_140077F70* pOther)
{
    unsigned long long nBuckets = pOther->nBucketCount;
    pThis->nBucketCount = nBuckets;
    pThis->nSize = pOther->nSize;
    pThis->ppBuckets = nullptr;
    pThis->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_0000000140077F70(pThis, nBuckets);
    if (pOther->ppBuckets)
    {
        for (unsigned long long i = 0; i < pThis->nBucketCount; ++i)
        {
            Node_140077F70** ppBuckets = pThis->ppBuckets;
            for (Node_140077F70* pNode = pOther->ppBuckets[i]; pNode; pNode = pNode->pNext)
            {
                DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
                void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
                Node_140077F70* pCopy = static_cast<Node_140077F70*>(pfAlloc(pAllocator, sizeof(Node_140077F70), 16));
                pCopy->pNext = ppBuckets[i];
                CopyPair((Pair_1412AD8B0*)&pCopy->tKey, *(const Pair_1412AD8B0*)&pNode->tKey);
                ppBuckets[i] = pCopy;
            }
        }
    }
    return pThis;
}
