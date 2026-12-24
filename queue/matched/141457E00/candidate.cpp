// 0x0000000141457E00  copies a case-insensitive string-to-string hash map: same bucket count, every node and both strings duplicated

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct StringPair_141457E00
{
    String_1400357E0 tKey;             // 0x00
    String_1400357E0 tValue;           // 0x28

    StringPair_141457E00(const StringPair_141457E00& tOther)
    {
        Set(tKey, tOther.tKey);
        Set(tValue, tOther.tValue);
    }
    static void Set(String_1400357E0& tTo, const String_1400357E0& tFrom)
    {
        sub_000000014005CDB0(&tTo, tFrom.pData, tFrom.nSize);
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept
{
    return pWhere;
}

struct StringPairNode_141457E00
{
    StringPairNode_141457E00* pNext;   // 0x00
    StringPair_141457E00 tPair;        // 0x08

};

struct StringHashNode_1412B8DF0;

struct StringHashTable_1412B8DF0
{
    unsigned long long nBucketCount;                   // +0x00
    StringHashNode_1412B8DF0** ppBuckets;              // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18
};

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
void sub_00000001412B8DF0(StringHashTable_1412B8DF0* pMap, unsigned long long nRequested);   // 0x00000001412B8DF0

typedef StringPairNode_141457E00 Node;

inline Node* AllocNode_141457E00()
{
    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return static_cast<Node*>(pfAlloc(pAllocator, sizeof(Node), 16));
}

// 0x0000000141457E00
StringHashTable_1412B8DF0* sub_0000000141457E00(StringHashTable_1412B8DF0* pMap, const StringHashTable_1412B8DF0* pOther)
{
    const unsigned long long nBucketCount = pOther->nBucketCount;
    pMap->nBucketCount = nBucketCount;
    pMap->nSize = pOther->nSize;
    pMap->ppBuckets = nullptr;
    pMap->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_00000001412B8DF0(pMap, nBucketCount);
    if (pOther->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node** ppBuckets = (Node**)pMap->ppBuckets;
            const Node* pSource = ((Node**)pOther->ppBuckets)[i];
            for (; pSource; pSource = pSource->pNext)
            {
                Node* pNode = AllocNode_141457E00();
                pNode->pNext = ppBuckets[i];
                pNode->tPair.StringPair_141457E00::StringPair_141457E00(pSource->tPair);
                ppBuckets[i] = pNode;
            }
        }
    }
    return pMap;
}
