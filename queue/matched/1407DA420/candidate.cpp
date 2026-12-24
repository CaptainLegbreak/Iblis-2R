// Records the text under its number: map[text] = number, then texts[number] = text.
#include <cstring>
#include <new>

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
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs FreeType prototype; this unit spells the record types its own way

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs FreeType prototype; this unit spells the record types its own way
struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0

struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pHash, unsigned long long nBuckets);   // 0x0000000140077F70

struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct String_140BB20C0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    String_140BB20C0(const String_140C2E2D0& tText) { sub_000000014005CDB0(this, tText.pData, tText.nSize); }
};

struct Pair_1407DA420
{
    String_140BB20C0 tKey;                  // 0x00
    int nValue;                             // 0x28

    Pair_1407DA420(const String_140C2E2D0& tKeyIn) : tKey(tKeyIn), nValue() {}
};
struct Node_1407DA420
{
    Node_1407DA420* pNext;                  // 0x00
    Pair_1407DA420 tPair;                   // 0x08
};

struct Map_140063F50
{
    unsigned long long nBucketCount;        // 0x00
    Node_1407DA420** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_1407DA420* Insert(Node_1407DA420** ppBucket, const String_140C2E2D0& tKey);
    int& Get(const String_140C2E2D0& tKey);
};
struct Text_1407DA420
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[40];
};
extern Map_140063F50 g_0000000141D5BFD8;   // 0x0000000141D5BFD8
extern Text_1407DA420 g_0000000141D5BFF8[];   // 0x0000000141D5BFF8

inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nRight >= nLeft ? nLeft : nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    DamageAllocator* pAllocator = sub_0000000140B3AC60();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlign);
}

// The link that points at the node with the key, or the chain's last link when it has none.
__forceinline Node_1407DA420** FindLink(Node_1407DA420** ppBucket, const char* pData, unsigned long long nSize)
{
    Node_1407DA420* pNode = *ppBucket;
    while (pNode)
    {
        if (CompareText(pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}

__forceinline Node_1407DA420* Map_140063F50::Insert(Node_1407DA420** ppBucket, const String_140C2E2D0& tKey)
{
    Node_1407DA420* pNode = static_cast<Node_1407DA420*>(Allocate(sizeof(Node_1407DA420), 16));
    pNode->pNext = *ppBucket;
    ::new (&pNode->tPair) Pair_1407DA420(tKey);
    *ppBucket = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount * 2);
    return pNode;
}

__forceinline int& Map_140063F50::Get(const String_140C2E2D0& tKey)
{
    if (!ppBuckets)
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBucketCount);
    Node_1407DA420** pBuckets = ppBuckets;
    struct { unsigned long long nSize; const char* pData; } tText = { tKey.nSize, tKey.pData };
    Node_1407DA420** ppBucket = &pBuckets[sub_000000014005F960(tText.pData, tText.nSize) & (nBucketCount - 1)];
    Node_1407DA420* pFound = *FindLink(ppBucket, tText.pData, tText.nSize);
    if (!pFound)
        pFound = Insert(ppBucket, tKey);
    return pFound->tPair.nValue;
}

// 0x00000001407DA420
void sub_00000001407DA420(void* pThis, int nIndex, const String_140C2E2D0& tText)
{
    g_0000000141D5BFD8.Get(tText) = nIndex;
    sub_00000001400648B0(reinterpret_cast<String_1400357E0*>(&g_0000000141D5BFF8[nIndex]), tText.pData, { tText.nSize });
}
