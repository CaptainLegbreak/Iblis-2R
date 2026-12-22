// iblis: std:c++17
// Inserts a key/value pair into a case-insensitive string-to-string hash map unless the key is there already; hands
// back the node, its bucket, the bucket end and whether it was inserted.
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
__forceinline char ToLower(int c)
{
    return c >= 'A' && c - 'A' <= 'Z' - 'A' ? static_cast<char>(c + 32) : static_cast<char>(c);
}
// 0x0000000140BC5FB0
static __declspec(noinline) int sub_0000000140BC5FB0(const char* szFirst, const char* szSecond)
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

struct StringPair_14133FD60
{
    String_140035890 tKey;             // 0x00
    String_140035890 tValue;           // 0x28
};

struct StringHashNode_14133F8B0
{
    StringHashNode_14133F8B0* pNext;   // 0x00
    StringPair_14133FD60 tPair;        // 0x08
};

struct StringHashNode_14133F8B0;
struct InsertResult_14133FD60
{
    StringHashNode_14133F8B0* pNode;        // 0x00
    StringHashNode_14133F8B0** ppBucket;    // 0x08
    StringHashNode_14133F8B0** ppEnd;       // 0x10
    bool bInserted;                         // 0x18
};

struct StringHashTable_14133F8B0
{
    unsigned long long nBucketCount;                   // +0x00
    StringHashNode_14133F8B0** ppBuckets;              // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    InsertResult_14133FD60 Insert(const StringPair_14133FD60& tPair);
};
void sub_000000014133F8B0(StringHashTable_14133F8B0* pMap, unsigned long long nRequested);   // 0x000000014133F8B0

struct Hash_1405BBDA0;
bool sub_000000014133FCE0(Hash_1405BBDA0* pHash);   // 0x000000014133FCE0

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


namespace
{
inline unsigned long long Mix_14133FD60(unsigned long long nValue)
{
    nValue = (nValue ^ (nValue >> 33)) * 0xFF51AFD7ED558CCDull;
    nValue = (nValue ^ (nValue >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return nValue ^ (nValue >> 33);
}

inline unsigned long long HashNoCase_14133FD60(const char* pText, unsigned long long nLength)
{
    unsigned long long nHash = 0;
    for (const char* p = pText; p != pText + nLength; ++p)
    {
        int c = *p;
        if ((unsigned char)(c - 'a') <= 25)
            c -= 0x20;
        nHash = Mix_14133FD60(nHash ^ (unsigned int)c);
    }
    return nHash;
}
}

// 0x000000014133FD60
InsertResult_14133FD60 StringHashTable_14133F8B0::Insert(const StringPair_14133FD60& tPair)
{
    StringHashTable_14133F8B0* pMap = this;
    InsertResult_14133FD60 tResult;
    InsertResult_14133FD60* pResult = &tResult;
    unsigned long long nHash = HashNoCase_14133FD60(tPair.tKey.pData, tPair.tKey.nSize);
    StringHashNode_14133F8B0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_000000014133F8B0(pMap, pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }

    StringHashNode_14133F8B0** ppBucket = &ppBuckets[nHash & (pMap->nBucketCount - 1)];
    StringHashNode_14133F8B0** ppLink = ppBucket;
    for (StringHashNode_14133F8B0* pNode = *ppBucket; pNode; pNode = pNode->pNext)
    {
        if (!sub_0000000140BC5FB0(tPair.tKey.pData, pNode->tPair.tKey.pData))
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

    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    StringHashNode_14133F8B0* pNew = static_cast<StringHashNode_14133F8B0*>(pAllocator->pVTable->pfAlloc(pAllocator, sizeof(StringHashNode_14133F8B0), 16));
    pNew->pNext = nullptr;
    sub_000000014005CDA0(&pNew->tPair.tKey, tPair.tKey.pData, tPair.tKey.nSize);
    sub_000000014005CDA0(&pNew->tPair.tValue, tPair.tValue.pData, tPair.tValue.nSize);
    *ppLink = pNew;
    ++pMap->nSize;
    if (sub_000000014133FCE0(reinterpret_cast<Hash_1405BBDA0*>(pMap)))
        ppBucket = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    pResult->pNode = pNew;
    pResult->ppBucket = ppBucket;
    pResult->ppEnd = pMap->ppBuckets + pMap->nBucketCount;
    pResult->bInserted = true;
    return tResult;
}
