// iblis: std:c++17
// Blizzard chained hash map with a string key: finds the value for a key, adding a default one when it is missing.
// The map is the global at 0x1419E6788.
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0

struct View_140111C30
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860

struct FixedString_140111130 : String_140035890
{
    char aRest[14];                         // 0x28

    __forceinline FixedString_140111130()
    {
        nSize = 0;
        pData = aBuffer;
        *pData = 0;
        nCapacity = 0x800000000000001Dull;
        Assign("", 0);
    }

    __forceinline void Assign(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CEC0(this, nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};

struct Value_140111130
{
    FixedString_140111130 tText;            // 0x00
    float fValue = -1.0f;                   // 0x38
};

struct Key_140111130 : String_140035890
{
    char aRest[0x90];                       // 0x28

    __forceinline Key_140111130(const View_140111C30* pKey) { sub_0000000140111C30(this, pKey); }
};

struct Pair_140111130
{
    Key_140111130 tKey;                     // 0x00
    Value_140111130 tValue;                 // 0xB8

    __forceinline Pair_140111130(const View_140111C30* pKey) : tKey(pKey), tValue() {}
};

struct BlzHashNode
{
    BlzHashNode* pNext;                     // 0x00
    Pair_140111130 tPair;                   // 0x08
};

struct BlzHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzHashNode** ppBuckets;                // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzHashTable g_00000001419E6788;   // 0x00000001419E6788
void sub_140111770(BlzHashTable* pMap, unsigned long long nRequested);   // 0x0000000140111770

inline int Compare_140111130(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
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
        sub_140111770(nullptr, pMap->nBucketCount * 2);
        return true;
    }
    return false;
}

__forceinline BlzHashNode** FindLink(BlzHashNode** ppLink, BlzHashNode* pNode, const char* pText, unsigned long long nLength)
{
    while (pNode)
    {
        if (Compare_140111130(pText, nLength, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

__forceinline BlzHashNode* GetNode(BlzHashTable* pMap, const View_140111C30* pKey)
{
    BlzHashNode** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_140111770(nullptr, pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }
    unsigned long long nLength = pKey->nLength;
    const char* pText = pKey->pText;
    unsigned long long nHash = sub_0000000140064860(pText, nLength);
    nHash &= pMap->nBucketCount - 1;
    BlzHashNode** ppBucket = &ppBuckets[nHash];
    BlzHashNode** ppLink = FindLink(ppBucket, ppBuckets[nHash], pText, nLength);
    if (!*ppLink)
    {
        BlzHashNode* pNode = static_cast<BlzHashNode*>(sub_0000000140BB4BD0()->Allocate(sizeof(BlzHashNode), 16));
        pNode->pNext = *ppBucket;
        new (&pNode->tPair) Pair_140111130(pKey);
        *ppBucket = pNode;
        ++pMap->nSize;
        RehashIfFull(pMap);
        return pNode;
    }
    return *ppLink;
}

// The one name table, whichever object it is asked for on.
__forceinline Value_140111130* FindOrAdd(BlzHashTable* /*pMap*/, const View_140111C30* pKey)
{
    return &GetNode(&g_00000001419E6788, pKey)->tPair.tValue;
}

// 0x0000000140111130
Value_140111130* sub_0000000140111130(BlzHashTable* pMap, const View_140111C30* pKey)
{
    return FindOrAdd(pMap, pKey);
}
