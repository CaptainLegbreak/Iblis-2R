// 0x0000000141460340  string-to-string map lookup by key; a missing key is moved into a new node with an empty value

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

struct StringPairNode_141460340
{
    StringPairNode_141460340* pNext;   // 0x00
    String_000000014005D040 tKey;      // 0x08
    String_000000014005D040 tValue;    // 0x30
};

struct sub_00000001404CB310_Node
{
    sub_00000001404CB310_Node* pNext;   // 0x00
    void* pKey;                         // 0x08
};

struct Hash_14054D2D0
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};

struct StringHashNode_1412B8DF0;

struct StringHashTable_1412B8DF0
{
    unsigned long long nBucketCount;                   // +0x00
    StringHashNode_1412B8DF0** ppBuckets;              // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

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
sub_00000001404CB310_Node* sub_00000001404CB310(void* pThis, sub_00000001404CB310_Node* pHead, void** ppKey);   // 0x00000001404CB310
void sub_00000001412B8DF0(StringHashTable_1412B8DF0* pMap, unsigned long long nRequested);   // 0x00000001412B8DF0
bool sub_00000001412B9220(Hash_14054D2D0* pHash);   // 0x00000001412B9220

static __forceinline unsigned long long Mix(unsigned long long h)
{
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline int ToUpper(int c)
{
    return (unsigned char)(c - 'a') <= 25 ? c - 0x20 : c;
}

static __forceinline unsigned long long HashKey(const char* pKey, unsigned long long nLength)
{
    unsigned long long h = 0;
    for (const char* p = pKey; p != pKey + nLength; ++p)
        h = Mix((unsigned int)ToUpper(*p) ^ h);
    return h;
}

// 0x0000000141460340
String_000000014005D040* sub_0000000141460340(StringHashTable_1412B8DF0* pMap, String_000000014005D040* pKey)
{
    if (!pMap->ppBuckets)
        sub_00000001412B8DF0(pMap, pMap->nBucketCount);
    const unsigned long long nHash = HashKey(pKey->pData, pKey->nSize);
    StringPairNode_141460340** ppBucket = &((StringPairNode_141460340**)pMap->ppBuckets)[nHash & (pMap->nBucketCount - 1)];
    StringPairNode_141460340* pFound = (StringPairNode_141460340*)sub_00000001404CB310(pMap, (sub_00000001404CB310_Node*)ppBucket, (void**)pKey)->pNext;
    if (!pFound)
    {
        DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
        void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
        StringPairNode_141460340* pNode = static_cast<StringPairNode_141460340*>(pfAlloc(pAllocator, sizeof(StringPairNode_141460340), 16));
        pNode->pNext = *ppBucket;
        new (&pNode->tKey) String_000000014005D040((String_000000014005D040&&)*pKey);
        pNode->tValue.nSize = 0;
        pNode->tValue.pData = pNode->tValue.aBuffer;
        pNode->tValue.nCapacity = 15;
        pNode->tValue.bNotOwned = 1;
        pNode->tValue.pData[0] = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        sub_00000001412B9220((Hash_14054D2D0*)pMap);
        return &pNode->tValue;
    }
    return &pFound->tValue;
}
