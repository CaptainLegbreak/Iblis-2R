// 0x00000001414E6430  copies a case-insensitive string-to-string hash map: same bucket count, every node and both strings duplicated

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct StringPair_1414E6430
{
    String_140035890 tKey;             // 0x00
    String_140035890 tValue;           // 0x28

    StringPair_1414E6430(const StringPair_1414E6430& tOther)
    {
        Set(tKey, tOther.tKey);
        Set(tValue, tOther.tValue);
    }
    static void Set(String_140035890& tTo, const String_140035890& tFrom)
    {
        sub_000000014005CDA0(&tTo, tFrom.pData, tFrom.nSize);
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept
{
    return pWhere;
}

struct StringPairNode_1414E6430
{
    StringPairNode_1414E6430* pNext;   // 0x00
    StringPair_1414E6430 tPair;        // 0x08

};

struct StringHashNode_14133F8B0;

struct StringHashTable_14133F8B0
{
    unsigned long long nBucketCount;                   // +0x00
    StringHashNode_14133F8B0** ppBuckets;              // +0x08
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

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_000000014133F8B0(StringHashTable_14133F8B0* pMap, unsigned long long nRequested);   // 0x000000014133F8B0

typedef StringPairNode_1414E6430 Node;

inline Node* AllocNode_1414E6430()
{
    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return static_cast<Node*>(pfAlloc(pAllocator, sizeof(Node), 16));
}

// 0x00000001414E6430
StringHashTable_14133F8B0* sub_00000001414E6430(StringHashTable_14133F8B0* pMap, const StringHashTable_14133F8B0* pOther)
{
    const unsigned long long nBucketCount = pOther->nBucketCount;
    pMap->nBucketCount = nBucketCount;
    pMap->nSize = pOther->nSize;
    pMap->ppBuckets = nullptr;
    pMap->fMaxLoadFactor = pOther->fMaxLoadFactor;
    sub_000000014133F8B0(pMap, nBucketCount);
    if (pOther->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node** ppBuckets = (Node**)pMap->ppBuckets;
            const Node* pSource = ((Node**)pOther->ppBuckets)[i];
            for (; pSource; pSource = pSource->pNext)
            {
                Node* pNode = AllocNode_1414E6430();
                pNode->pNext = ppBuckets[i];
                pNode->tPair.StringPair_1414E6430::StringPair_1414E6430(pSource->tPair);
                ppBuckets[i] = pNode;
            }
        }
    }
    return pMap;
}
