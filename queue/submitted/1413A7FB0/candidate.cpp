#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_1413A7FB0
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

struct Inner_1413A7FB0
{
    unsigned long long nBuckets;                // 0x00
    void** ppBuckets;                           // 0x08
    unsigned long long nSize;                   // 0x10

    Inner_1413A7FB0() { nBuckets = 8; nSize = 0; ppBuckets = nullptr; }
};
// The value: four pointers and a hash table of its own, all empty at first.
struct Value_1413A7FB0
{
    void* p00 = nullptr;                        // 0x00
    void* p08 = nullptr;                        // 0x08
    void* p10 = nullptr;                        // 0x10
    void* p18 = nullptr;                        // 0x18
    Inner_1413A7FB0 tTable;                            // 0x20
    float fMaxLoadFactor = 1.0f;                // 0x38
};

struct Pair_1413A7FB0
{
    String_140035890 tKey;
    Value_1413A7FB0 tValue;

    Pair_1413A7FB0(const String_140CA9E50& t) : tKey(t), tValue() {}
};
struct Node_1413A7FB0
{
    Node_1413A7FB0* pNext;                             // 0x00
    Pair_1413A7FB0 tPair;                              // 0x08
};

// A chained hash map with a power-of-two bucket count.
struct Map_1413A7FB0
{
    unsigned long long nBuckets;                // 0x00
    Node_1413A7FB0** ppBuckets;                        // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18

    Value_1413A7FB0& operator[](const String_140CA9E50& tKey);
};

// Returns the value kept under a key, made empty when there is none.
// 0x00000001413A7FB0
Value_1413A7FB0& Map_1413A7FB0::operator[](const String_140CA9E50& tKey)
{
    Node_1413A7FB0** ppFirst = ppBuckets;
    if (!ppFirst)
    {
        sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBuckets);
        ppFirst = ppBuckets;
    }
    unsigned long long nBucket = sub_0000000140064860(tKey.pData, tKey.nSize);
    nBucket &= nBuckets - 1;
    Node_1413A7FB0** ppBucket = &ppFirst[nBucket];
    Node_1413A7FB0* pFound = *reinterpret_cast<Node_1413A7FB0**>(sub_0000000140069FB0(nBucket, reinterpret_cast<Node_140CA9E50**>(ppBucket), &tKey));
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*reinterpret_cast<AllocatorVtbl_1413A7FB0**>(pAllocator))->pfnAllocate;
        void* pMemory = pfnAllocate(pAllocator, sizeof(Node_1413A7FB0), 16);
        pFound = static_cast<Node_1413A7FB0*>(pMemory);
        pFound->pNext = *ppBucket;
        ::new (static_cast<void*>(&pFound->tPair)) Pair_1413A7FB0(tKey);
        *ppBucket = pFound;
        ++nSize;
        if ((float)nSize / (float)nBuckets > fMaxLoadFactor)
            sub_0000000140086D30(reinterpret_cast<Set_140086D30*>(this), nBuckets * 2);
    }
    return pFound->tPair.tValue;
}
