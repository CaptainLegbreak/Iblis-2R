#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVtbl_1412F60B0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70

struct String_140C2E2D0
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x10];                         // 0x18

    String_1400357E0(const String_140C2E2D0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
};
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

// The value: a sum and how many were added to it.
struct Value_1412F60B0
{
    long long nSum = 0;                         // 0x00
    int nCount = 0;                             // 0x08
};

struct Pair_1412F60B0
{
    String_1400357E0 tKey;
    Value_1412F60B0 tValue;

    __forceinline void CopyFrom(const String_140C2E2D0& t)
    {
        ::new (static_cast<void*>(&tKey)) String_1400357E0(t);
        ::new (static_cast<void*>(&tValue)) Value_1412F60B0();
    }
};
struct Node_1412F60B0
{
    Node_1412F60B0* pNext;                             // 0x00
    Pair_1412F60B0 tPair;                              // 0x08
};

// A chained hash map with a power-of-two bucket count.
struct Map_1412F60B0
{
    unsigned long long nBuckets;                // 0x00
    Node_1412F60B0** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Value_1412F60B0& operator[](const String_140C2E2D0& tKey);
};

__forceinline Value_1412F60B0& Map_1412F60B0::operator[](const String_140C2E2D0& tKey)
{
    Node_1412F60B0** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    unsigned long long nBucket = sub_000000014005F960(tKey.pData, tKey.nSize);
    nBucket &= nBuckets - 1;
    Node_1412F60B0** ppBucket = &ppFirst[nBucket];
    Node_1412F60B0* pFound = *reinterpret_cast<Node_1412F60B0**>(sub_0000000140064A60(nBucket, reinterpret_cast<Node_140C2E2D0**>(ppBucket), &tKey));
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_1412F60B0**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_1412F60B0), 16);
        pFound = static_cast<Node_1412F60B0*>(pMemory);
        pFound->pNext = *ppBucket;
        pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}

struct Owner_1412F60B0
{
    char unk0x00[0x3A0];
    Map_1412F60B0 tTotals;                             // 0x398
};
struct Handle_1412F60B0
{
    void* p00;                                  // 0x00
    Owner_1412F60B0* pOwner;                           // 0x08
};

// Adds an amount to the total kept under a name, and counts it.
// 0x00000001412F60B0
void sub_00000001412F60B0(Handle_1412F60B0* pHandle, const String_140C2E2D0& tName, const unsigned int& nAmount)
{
    const unsigned int nAdd = nAmount;
    Value_1412F60B0& tValue = pHandle->pOwner->tTotals[tName];
    tValue.nSum += nAdd;
    ++tValue.nCount;
}
