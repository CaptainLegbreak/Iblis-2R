#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVtbl_14129E690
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

// The value: two pointers, null at first.
struct Value_14129E690
{
    void* pObject;                              // 0x00
    void* pCount;                               // 0x08

    Value_14129E690() : pObject(nullptr), pCount(nullptr) {}
};

struct Pair_14129E690
{
    String_1400357E0 tKey;
    Value_14129E690 tValue;

    __forceinline void CopyFrom(const String_140C2E2D0& t)
    {
        ::new (static_cast<void*>(&tKey)) String_1400357E0(t);
        ::new (static_cast<void*>(&tValue)) Value_14129E690();
    }
};
struct Node_14129E690
{
    Node_14129E690* pNext;                             // 0x00
    Pair_14129E690 tPair;                              // 0x08
};

// A chained hash map with a power-of-two bucket count.
struct Map_14129E690
{
    unsigned long long nBuckets;                // 0x00
    Node_14129E690** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Value_14129E690& operator[](const String_140C2E2D0& tKey);
};

// Returns the value kept under a key, made empty when there is none.
// 0x000000014129E690
Value_14129E690& Map_14129E690::operator[](const String_140C2E2D0& tKey)
{
    Node_14129E690** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    unsigned long long nBucket = sub_000000014005F960(tKey.pData, tKey.nSize);
    nBucket &= nBuckets - 1;
    Node_14129E690** ppBucket = &ppFirst[nBucket];
    Node_14129E690* pFound = *reinterpret_cast<Node_14129E690**>(sub_0000000140064A60(nBucket, reinterpret_cast<Node_140C2E2D0**>(ppBucket), &tKey));
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_14129E690**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_14129E690), 16);
        pFound = static_cast<Node_14129E690*>(pMemory);
        pFound->pNext = *ppBucket;
        pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}
