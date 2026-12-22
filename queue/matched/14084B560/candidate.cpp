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
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs FreeType prototype; this unit spells the record types its own way

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs FreeType prototype; this unit spells the record types its own way
struct String_140035890;
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pHash, unsigned long long nBuckets);   // 0x0000000140086D30

struct String_140CA9E50
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct String_140C2CFB0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    String_140C2CFB0(const String_140CA9E50& tText) { sub_000000014005CDA0(this, tText.pData, tText.nSize); }
};

struct Pair_14084B560
{
    String_140C2CFB0 tKey;                  // 0x00
    int nValue;                             // 0x28

    Pair_14084B560(const String_140CA9E50& tKeyIn) : tKey(tKeyIn), nValue() {}
};
struct Node_14084B560
{
    Node_14084B560* pNext;                  // 0x00
    Pair_14084B560 tPair;                   // 0x08
};

struct Map_140069240
{
    unsigned long long nBucketCount;        // 0x00
    Node_14084B560** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Node_14084B560* Insert(Node_14084B560** ppBucket, const String_140CA9E50& tKey);
    int& Get(const String_140CA9E50& tKey);
};
struct Text_14084B560
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[40];
};
extern Map_140069240 g_0000000141E4B288;   // 0x0000000141E4B288
extern Text_14084B560 g_0000000141E4B2A8[];   // 0x0000000141E4B2A8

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
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    return pfAlloc(pAllocator, nSize, nAlign);
}

// The link that points at the node with the key, or the chain's last link when it has none.
__forceinline Node_14084B560** FindLink(Node_14084B560** ppBucket, const char* pData, unsigned long long nSize)
{
    Node_14084B560* pNode = *ppBucket;
    while (pNode)
    {
        if (CompareText(pData, nSize, pNode->tPair.tKey.pData, pNode->tPair.tKey.nSize) == 0)
            break;
        ppBucket = &pNode->pNext;
        pNode = pNode->pNext;
    }
    return ppBucket;
}

__forceinline Node_14084B560* Map_140069240::Insert(Node_14084B560** ppBucket, const String_140CA9E50& tKey)
{
    Node_14084B560* pNode = static_cast<Node_14084B560*>(Allocate(sizeof(Node_14084B560), 16));
    pNode->pNext = *ppBucket;
    ::new (&pNode->tPair) Pair_14084B560(tKey);
    *ppBucket = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount * 2);
    return pNode;
}

__forceinline int& Map_140069240::Get(const String_140CA9E50& tKey)
{
    if (!ppBuckets)
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBucketCount);
    Node_14084B560** pBuckets = ppBuckets;
    struct { unsigned long long nSize; const char* pData; } tText = { tKey.nSize, tKey.pData };
    Node_14084B560** ppBucket = &pBuckets[sub_0000000140064860(tText.pData, tText.nSize) & (nBucketCount - 1)];
    Node_14084B560* pFound = *FindLink(ppBucket, tText.pData, tText.nSize);
    if (!pFound)
        pFound = Insert(ppBucket, tKey);
    return pFound->tPair.nValue;
}

// 0x000000014084B560
void sub_000000014084B560(void* pThis, int nIndex, const String_140CA9E50& tText)
{
    g_0000000141E4B288.Get(tText) = nIndex;
    sub_0000000140069E00(reinterpret_cast<String_140035890*>(&g_0000000141E4B2A8[nIndex]), tText.pData, { tText.nSize });
}
