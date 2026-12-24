#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVtbl_140BB24D0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Set_140077F70;
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested);   // 0x0000000140077F70
unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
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
struct Node_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

// The value: a hash table of its own, empty.
struct Table_140BB24D0
{
    unsigned long long nBuckets;                // 0x00
    void** ppBuckets;                           // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Table_140BB24D0() { nBuckets = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Node_140BB24D0;
struct Map_140BB24D0
{
    unsigned long long nBuckets;                // 0x00
    Node_140BB24D0** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Table_140BB24D0& operator[](const String_140C2E2D0& tKey);
};
struct Pair_140BB24D0
{
    String_1400357E0 tKey;                      // 0x00
    Table_140BB24D0 tValue;                     // 0x28

    __forceinline void CopyFrom(const String_140C2E2D0& t)
    {
        ::new (static_cast<void*>(&tKey)) String_1400357E0(t);
        ::new (static_cast<void*>(&tValue)) Table_140BB24D0();
    }
};
struct Node_140BB24D0
{
    Node_140BB24D0* pNext;                             // 0x00
    Pair_140BB24D0 tPair;                       // 0x08

};

// Returns the table kept under a name, made empty when there is none.
// 0x0000000140BB24D0
Table_140BB24D0& Map_140BB24D0::operator[](const String_140C2E2D0& tKey)
{
    Node_140BB24D0** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    unsigned long long nBucket = sub_000000014005F960(tKey.pData, tKey.nSize);
    nBucket &= nBuckets - 1;
    Node_140BB24D0** ppBucket = &ppFirst[nBucket];
    Node_140BB24D0* pFound = *reinterpret_cast<Node_140BB24D0**>(sub_0000000140064A60(nBucket, reinterpret_cast<Node_140C2E2D0**>(ppBucket), &tKey));
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_140BB24D0**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_140BB24D0), 16);
        pFound = static_cast<Node_140BB24D0*>(pMemory);
    pFound->pNext = *ppBucket;
    pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000140077F70(reinterpret_cast<Set_140077F70*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}
