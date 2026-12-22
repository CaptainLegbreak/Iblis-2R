#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_141324C40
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

// The value: two pointers, null at first.
struct Value_141324C40
{
    void* pObject;                              // 0x00
    void* pCount;                               // 0x08

    Value_141324C40() : pObject(nullptr), pCount(nullptr) {}
};

struct Pair_141324C40
{
    String_140035890 tKey;
    Value_141324C40 tValue;

    __forceinline void CopyFrom(const String_140CA9E50& t)
    {
        ::new (static_cast<void*>(&tKey)) String_140035890(t);
        ::new (static_cast<void*>(&tValue)) Value_141324C40();
    }
};
struct Node_141324C40
{
    Node_141324C40* pNext;                             // 0x00
    Pair_141324C40 tPair;                              // 0x08
};

// A chained hash map with a power-of-two bucket count.
struct Map_141324C40
{
    unsigned long long nBuckets;                // 0x00
    Node_141324C40** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Value_141324C40& operator[](const String_140CA9E50& tKey);
};

// Returns the value kept under a key, made empty when there is none.
// 0x0000000141324C40
Value_141324C40& Map_141324C40::operator[](const String_140CA9E50& tKey)
{
    Node_141324C40** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    unsigned long long nBucket = sub_0000000140064860(tKey.pData, tKey.nSize);
    nBucket &= nBuckets - 1;
    Node_141324C40** ppBucket = &ppFirst[nBucket];
    Node_141324C40* pFound = *reinterpret_cast<Node_141324C40**>(sub_0000000140069FB0(nBucket, reinterpret_cast<Node_140CA9E50**>(ppBucket), &tKey));
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_141324C40**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_141324C40), 16);
        pFound = static_cast<Node_141324C40*>(pMemory);
        pFound->pNext = *ppBucket;
        pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}
