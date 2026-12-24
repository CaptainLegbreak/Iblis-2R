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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0

// Blizzard's string, empty in its inline buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
};

struct StringView_141455D80
{
    const char* pData;                      // 0x00
    unsigned long long nLength;             // 0x08
};

struct Node_141455D80
{
    Node_141455D80* pNext;                  // 0x00
    String_1400357E0 tKey;                  // 0x08
    String_1400357E0 tValue;                // 0x30
};

struct sub_00000001404CB310_Node;
sub_00000001404CB310_Node* sub_00000001404CB310(void* pThis, sub_00000001404CB310_Node* pHead, void** ppKey);   // 0x00000001404CB310

struct Map_141455D80;
void sub_00000001412B8DF0(Map_141455D80* pMap, unsigned long long nRequested);   // 0x00000001412B8DF0
bool sub_00000001412B9220(Map_141455D80* pMap);   // 0x00000001412B9220

static __forceinline unsigned long long Mix_141455D80(unsigned long long h)
{
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline int ToUpper_141455D80(int c)
{
    return (unsigned char)(c - 'a') <= 25 ? c - 0x20 : c;
}

// Case-insensitive hash of a key: each upper-cased character is folded in and mixed.
static __forceinline unsigned long long HashKey_141455D80(const char* pKey, unsigned long long nLength)
{
    unsigned long long h = 0;
    for (const char* p = pKey; p != pKey + nLength; ++p)
        h = Mix_141455D80((unsigned int)ToUpper_141455D80(*p) ^ h);
    return h;
}

// blz chained hash map from string to string, keyed case-insensitively.
struct Map_141455D80
{
    unsigned long long nBucketCount;        // 0x00
    Node_141455D80** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    String_1400357E0& operator[](const StringView_141455D80& tKey);
};

// operator[]: finds the key's value, inserting an empty one (with a copy of the key) when it is missing.
// 0x0000000141455D80
String_1400357E0& Map_141455D80::operator[](const StringView_141455D80& tKey)
{
    if (!ppBuckets)
        sub_00000001412B8DF0(this, nBucketCount);
    unsigned long long nHash = HashKey_141455D80(tKey.pData, tKey.nLength);
    Node_141455D80** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    Node_141455D80* pPrev = (Node_141455D80*)sub_00000001404CB310(this, (sub_00000001404CB310_Node*)ppBucket, (void**)&tKey);
    if (Node_141455D80* pNode = pPrev->pNext)
        return pNode->tValue;

    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator->pVtbl->pSlots[1];
    Node_141455D80* pNode = (Node_141455D80*)pfnAlloc(pAllocator, sizeof(Node_141455D80), 0x10);
    pNode->pNext = *ppBucket;
    new (&pNode->tKey) String_1400357E0(tKey.pData, tKey.nLength);
    new (&pNode->tValue) String_1400357E0();
    *ppBucket = pNode;
    ++nSize;
    sub_00000001412B9220(this);
    return pNode->tValue;
}
