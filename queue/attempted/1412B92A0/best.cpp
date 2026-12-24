// iblis: std:c++17
// Inserts a key/value pair into a case-insensitive string-to-string hash map unless the key is there already; hands
// back the node, its bucket, the bucket end and whether it was inserted.
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
__forceinline char ToLower(int c)
{
    return c >= 'A' && c - 'A' <= 'Z' - 'A' ? static_cast<char>(c + 32) : static_cast<char>(c);
}
// 0x0000000140B4BC10
static __declspec(noinline) int sub_0000000140B4BC10(const char* szFirst, const char* szSecond)
{
    int nFirst;
    int nSecond;
    do
    {
        nFirst = static_cast<unsigned char>(ToLower(*szFirst));
        szFirst++;
        nSecond = static_cast<unsigned char>(ToLower(*szSecond));
        szSecond++;
    } while (nFirst && nFirst == nSecond);
    return nFirst - nSecond;
}

struct StringPair_1412B92A0
{
    String_1400357E0 tKey;             // 0x00
    String_1400357E0 tValue;           // 0x28
};

struct StringHashNode_1412B8DF0
{
    StringHashNode_1412B8DF0* pNext;   // 0x00
    StringPair_1412B92A0 tPair;        // 0x08
};

struct StringHashNode_1412B8DF0;
struct InsertResult_1412B92A0
{
    StringHashNode_1412B8DF0* pNode;        // 0x00
    StringHashNode_1412B8DF0** ppBucket;    // 0x08
    StringHashNode_1412B8DF0** ppEnd;       // 0x10
    bool bInserted;                         // 0x18
};

struct StringHashTable_1412B8DF0
{
    unsigned long long nBucketCount;                   // +0x00
    StringHashNode_1412B8DF0** ppBuckets;              // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    InsertResult_1412B92A0 Insert(const StringPair_1412B92A0& tPair);
};
void sub_00000001412B8DF0(StringHashTable_1412B8DF0* pMap, unsigned long long nRequested);   // 0x00000001412B8DF0

struct Hash_14054D2D0;
bool sub_00000001412B9220(Hash_14054D2D0* pHash);   // 0x00000001412B9220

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


namespace
{
inline unsigned long long Mix_1412B92A0(unsigned long long nValue)
{
    nValue = (nValue ^ (nValue >> 33)) * 0xFF51AFD7ED558CCDull;
    nValue = (nValue ^ (nValue >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return nValue ^ (nValue >> 33);
}

inline unsigned long long HashNoCase_1412B92A0(const char* pText, unsigned long long nLength)
{
    unsigned long long nHash = 0;
    for (const char* p = pText; p != pText + nLength; ++p)
    {
        int c = *p;
        if ((unsigned char)(c - 'a') <= 25)
            c -= 0x20;
        nHash = Mix_1412B92A0(nHash ^ (unsigned int)c);
    }
    return nHash;
}
}

// 0x00000001412B92A0
InsertResult_1412B92A0 StringHashTable_1412B8DF0::Insert(const StringPair_1412B92A0& tPair)
{
    StringHashTable_1412B8DF0* pMap = this;
    InsertResult_1412B92A0 tResult;
    InsertResult_1412B92A0* pResult = &tResult;
    unsigned long long nHash = HashNoCase_1412B92A0(tPair.tKey.pData, tPair.tKey.nSize);
    StringHashNode_1412B8DF0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_00000001412B8DF0(pMap, pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }

    StringHashNode_1412B8DF0** ppBucket = &ppBuckets[nHash & (pMap->nBucketCount - 1)];
    StringHashNode_1412B8DF0** ppLink = ppBucket;
    for (StringHashNode_1412B8DF0* pNode = *ppBucket; pNode; pNode = pNode->pNext)
    {
        if (!sub_0000000140B4BC10(tPair.tKey.pData, pNode->tPair.tKey.pData))
            break;
        ppLink = &pNode->pNext;
    }

    if (*ppLink)
    {
        pResult->pNode = *ppLink;
        pResult->ppBucket = ppBucket;
        pResult->ppEnd = ppBuckets + pMap->nBucketCount;
        pResult->bInserted = false;
        return tResult;
    }

    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
    StringHashNode_1412B8DF0* pNew = static_cast<StringHashNode_1412B8DF0*>(pAllocator->pVTable->pfAlloc(pAllocator, sizeof(StringHashNode_1412B8DF0), 16));
    pNew->pNext = nullptr;
    sub_000000014005CDB0(&pNew->tPair.tKey, tPair.tKey.pData, tPair.tKey.nSize);
    sub_000000014005CDB0(&pNew->tPair.tValue, tPair.tValue.pData, tPair.tValue.nSize);
    *ppLink = pNew;
    ++pMap->nSize;
    if (sub_00000001412B9220(reinterpret_cast<Hash_14054D2D0*>(pMap)))
        ppBucket = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    pResult->pNode = pNew;
    pResult->ppBucket = ppBucket;
    pResult->ppEnd = pMap->ppBuckets + pMap->nBucketCount;
    pResult->bInserted = true;
    return tResult;
}
