#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_1413848A0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pMap, unsigned long long nRequested);   // 0x0000000140086D30

struct String_140CA9E50
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x10];                         // 0x18

    String_140035890(const String_140CA9E50& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
};
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

// The value: a sum and how many were added to it.
struct Value_1413848A0
{
    long long nSum = 0;                         // 0x00
    int nCount = 0;                             // 0x08
};

struct Pair_1413848A0
{
    String_140035890 tKey;
    Value_1413848A0 tValue;

    __forceinline void CopyFrom(const String_140CA9E50& t)
    {
        ::new (static_cast<void*>(&tKey)) String_140035890(t);
        ::new (static_cast<void*>(&tValue)) Value_1413848A0();
    }
};
struct Node_1413848A0
{
    Node_1413848A0* pNext;                             // 0x00
    Pair_1413848A0 tPair;                              // 0x08
};

// A chained hash map with a power-of-two bucket count.
struct Map_1413848A0
{
    unsigned long long nBuckets;                // 0x00
    Node_1413848A0** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Value_1413848A0& operator[](const String_140CA9E50& tKey);
};

__forceinline Value_1413848A0& Map_1413848A0::operator[](const String_140CA9E50& tKey)
{
    Node_1413848A0** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    unsigned long long nBucket = sub_0000000140064860(tKey.pData, tKey.nSize);
    nBucket &= nBuckets - 1;
    Node_1413848A0** ppBucket = &ppFirst[nBucket];
    Node_1413848A0* pFound = *reinterpret_cast<Node_1413848A0**>(sub_0000000140069FB0(nBucket, reinterpret_cast<Node_140CA9E50**>(ppBucket), &tKey));
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_1413848A0**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_1413848A0), 16);
        pFound = static_cast<Node_1413848A0*>(pMemory);
        pFound->pNext = *ppBucket;
        pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}

struct Owner_1413848A0
{
    char unk0x00[0x398];
    Map_1413848A0 tTotals;                             // 0x398
};
struct Handle_1413848A0
{
    void* p00;                                  // 0x00
    Owner_1413848A0* pOwner;                           // 0x08
};

// Adds an amount to the total kept under a name, and counts it.
// 0x00000001413848A0
void sub_00000001413848A0(Handle_1413848A0* pHandle, const String_140CA9E50& tName, const unsigned int& nAmount)
{
    const unsigned int nAdd = nAmount;
    Value_1413848A0& tValue = pHandle->pOwner->tTotals[tName];
    tValue.nSum += nAdd;
    ++tValue.nCount;
}
