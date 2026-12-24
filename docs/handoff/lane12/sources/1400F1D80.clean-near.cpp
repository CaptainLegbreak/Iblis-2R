// iblis: std:c++17
// Blizzard chained hash map with a string key: finds the value for a key, adding a default one when it is missing.
// The map is the global at 0x1418F7778.
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CEA0(String_1400357E0* pString, unsigned long long nLength);   // 0x000000014005CEA0

struct View_1400F2880
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960

struct FixedString_1400F1D80 : String_1400357E0
{
    char aRest[14];                         // 0x28

    __forceinline FixedString_1400F1D80()
    {
        nSize = 0;
        pData = aBuffer;
        *pData = 0;
        nCapacity = 0x800000000000001Dull;
        Assign("", 0);
    }

    __forceinline void Assign(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CEA0(this, nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};

struct Value_1400F1D80
{
    FixedString_1400F1D80 tText;            // 0x00
    float fValue = -1.0f;                   // 0x38
};

struct Key_1400F1D80 : String_1400357E0
{
    char aRest[0x90];                       // 0x28

    __forceinline Key_1400F1D80(const View_1400F2880* pKey) { sub_00000001400F2880(this, pKey); }
};

struct Pair_1400F1D80
{
    Key_1400F1D80 tKey;                     // 0x00
    Value_1400F1D80 tValue;                 // 0xB8

    __forceinline Pair_1400F1D80(const View_1400F2880* pKey) : tKey(pKey), tValue() {}
};

struct BlzHashNode
{
    BlzHashNode* pNext;                     // 0x00
    Pair_1400F1D80 tPair;                   // 0x08
};

struct BlzHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzHashNode** ppBuckets;                // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzHashTable g_00000001418F7778;   // 0x00000001418F7778
void sub_1400F23C0(BlzHashTable* pMap, unsigned long long nRequested);   // 0x00000001400F23C0

inline int Compare_1400F1D80(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCommon = nRight >= nLeft ? nLeft : nRight;
    if (nCommon)
    {
        int nResult = memcmp(pLeft, pRight, nCommon);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}

static __forceinline bool RehashIfFull(BlzHashTable* pMap)
{
    if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
    {
        sub_1400F23C0(nullptr, pMap->nBucketCount * 2);
        return true;
    }
    return false;
}

__forceinline BlzHashNode** FindLink(BlzHashNode** ppLink, BlzHashNode* pNode, const char* pText, unsigned long long nLength)
{
    while (pNode)
    {
        if (Compare_1400F1D80(pText, nLength, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

__forceinline BlzHashNode* GetNode(BlzHashTable* pMap, const View_1400F2880* pKey)
{
    BlzHashNode** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_1400F23C0(nullptr, pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }
    unsigned long long nLength = pKey->nLength;
    const char* pText = pKey->pText;
    unsigned long long nHash = sub_000000014005F960(pText, nLength);
    nHash &= pMap->nBucketCount - 1;
    BlzHashNode** ppBucket = &ppBuckets[nHash];
    BlzHashNode** ppLink = FindLink(ppBucket, ppBuckets[nHash], pText, nLength);
    if (!*ppLink)
    {
        BlzHashNode* pNode = static_cast<BlzHashNode*>(sub_0000000140B3AC60()->Allocate(sizeof(BlzHashNode), 16));
        pNode->pNext = *ppBucket;
        new (&pNode->tPair) Pair_1400F1D80(pKey);
        *ppBucket = pNode;
        ++pMap->nSize;
        RehashIfFull(pMap);
        return pNode;
    }
    return *ppLink;
}

// The one name table, whichever object it is asked for on.
__forceinline Value_1400F1D80* FindOrAdd(BlzHashTable* /*pMap*/, const View_1400F2880* pKey)
{
    return &GetNode(&g_00000001418F7778, pKey)->tPair.tValue;
}

// 0x00000001400F1D80
Value_1400F1D80* sub_00000001400F1D80(BlzHashTable* pMap, const View_1400F2880* pKey)
{
    return FindOrAdd(pMap, pKey);
}
