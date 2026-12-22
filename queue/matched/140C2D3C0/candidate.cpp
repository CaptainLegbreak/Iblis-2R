#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_140C2D3C0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Set_140086D30;
void sub_0000000140086D30(Set_140086D30* pMap, unsigned long long nRequested);   // 0x0000000140086D30
unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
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
struct Node_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

// The value: a hash table of its own, empty.
struct Table_140C2D3C0
{
    unsigned long long nBuckets;                // 0x00
    void** ppBuckets;                           // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Table_140C2D3C0() { nBuckets = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }
};
struct Node_140C2D3C0;
struct Map_140C2D3C0
{
    unsigned long long nBuckets;                // 0x00
    Node_140C2D3C0** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Table_140C2D3C0& operator[](const String_140CA9E50& tKey);
};
struct Pair_140C2D3C0
{
    String_140035890 tKey;                      // 0x00
    Table_140C2D3C0 tValue;                     // 0x28

    __forceinline void CopyFrom(const String_140CA9E50& t)
    {
        ::new (static_cast<void*>(&tKey)) String_140035890(t);
        ::new (static_cast<void*>(&tValue)) Table_140C2D3C0();
    }
};
struct Node_140C2D3C0
{
    Node_140C2D3C0* pNext;                             // 0x00
    Pair_140C2D3C0 tPair;                       // 0x08

};

// Returns the table kept under a name, made empty when there is none.
// 0x0000000140C2D3C0
Table_140C2D3C0& Map_140C2D3C0::operator[](const String_140CA9E50& tKey)
{
    Node_140C2D3C0** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    unsigned long long nBucket = sub_0000000140064860(tKey.pData, tKey.nSize);
    nBucket &= nBuckets - 1;
    Node_140C2D3C0** ppBucket = &ppFirst[nBucket];
    Node_140C2D3C0* pFound = *reinterpret_cast<Node_140C2D3C0**>(sub_0000000140069FB0(nBucket, reinterpret_cast<Node_140CA9E50**>(ppBucket), &tKey));
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_140C2D3C0**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_140C2D3C0), 16);
        pFound = static_cast<Node_140C2D3C0*>(pMemory);
    pFound->pNext = *ppBucket;
    pFound->tPair.CopyFrom(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}
