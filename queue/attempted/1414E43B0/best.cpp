#include <new>
struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

// Blizzard's string, empty in its inline buffer.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
    __forceinline String_140035890(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
};

struct StringView_1414E43B0
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};

struct Node_1414E43B0
{
    Node_1414E43B0* pNext;                  // 0x00
    String_140035890 tKey;                  // 0x08
    String_140035890 tValue;                // 0x30
};

struct sub_0000000140539BB0_Node;
sub_0000000140539BB0_Node* sub_0000000140539BB0(void* pThis, sub_0000000140539BB0_Node* pHead, void** ppKey);   // 0x0000000140539BB0

struct Map_1414E43B0;
void sub_000000014133F8B0(Map_1414E43B0* pMap, unsigned long long nRequested);   // 0x000000014133F8B0
bool sub_000000014133FCE0(Map_1414E43B0* pMap);   // 0x000000014133FCE0

static __forceinline unsigned long long Mix_1414E43B0(unsigned long long h)
{
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline int ToUpper_1414E43B0(int c)
{
    return (unsigned char)(c - 'a') <= 25 ? c - 0x20 : c;
}

// Case-insensitive hash of a key: each upper-cased character is folded in and mixed.
static __forceinline unsigned long long HashKey_1414E43B0(const char* pKey, unsigned long long nLength)
{
    unsigned long long h = 0;
    for (const char* p = pKey; p != pKey + nLength; ++p)
        h = Mix_1414E43B0((unsigned int)ToUpper_1414E43B0(*p) ^ h);
    return h;
}

// blz chained hash map from string to string, keyed case-insensitively.
struct Map_1414E43B0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1414E43B0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    String_140035890& operator[](const StringView_1414E43B0& tKey);
};

// operator[]: finds the key's value, inserting an empty one (with a copy of the key) when it is missing.
// 0x00000001414E43B0
String_140035890& Map_1414E43B0::operator[](const StringView_1414E43B0& tKey)
{
    if (!ppBuckets)
        sub_000000014133F8B0(this, nBucketCount);
    unsigned long long nHash = HashKey_1414E43B0(tKey.pData, tKey.nLength);
    Node_1414E43B0** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    Node_1414E43B0* pPrev = (Node_1414E43B0*)sub_0000000140539BB0(this, (sub_0000000140539BB0_Node*)ppBucket, (void**)&tKey);
    if (Node_1414E43B0* pNode = pPrev->pNext)
        return pNode->tValue;

    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    Node_1414E43B0* pNode = (Node_1414E43B0*)pfnAlloc(pAllocator, sizeof(Node_1414E43B0), 0x10);
    pNode->pNext = *ppBucket;
    new (&pNode->tKey) String_140035890(tKey.pData, tKey.nLength);
    new (&pNode->tValue) String_140035890();
    *ppBucket = pNode;
    ++nSize;
    sub_000000014133FCE0(this);
    return pNode->tValue;
}
